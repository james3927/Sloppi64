/**
 * test_rmgk_lobby_proto.cpp - conformance of rmgk_lobby_proto against the lobby fixtures.
 * Usage: test_rmgk_lobby_proto <fixtures/lobby-messages.jsonl>
 *
 * Server messages (s2c): every one we understand must parse, and the parsed values must match the fixture.
 * Client messages (c2s): every one we send must encode to a frame whose keys appear in the fixture with the same
 * JSON type, so the real lobby sees the shapes it expects. Run it with ctest (client/CMakeLists.txt).
 */
#include "rmgk_lobby_proto.h"

#include <nlohmann/json.hpp>

#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <fstream>
#include <set>
#include <string>

using json = nlohmann::json;

static int gFailures = 0;
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #expr); gFailures++; } } while (0)

/* Every key in ours must exist in theirs with the same JSON type; objects recurse, arrays compare first elements. */
static bool SameShape(const json &ours, const json &theirs, const std::string &path) {
    if (ours.type() != theirs.type()) {
        bool both_numbers = ours.is_number() && theirs.is_number();
        if (!both_numbers) {
            std::fprintf(stderr, "  shape: %s is %s, fixture has %s\n", path.c_str(), ours.type_name(), theirs.type_name());
            return false;
        }
    }
    if (ours.is_object()) {
        bool ok = true;
        for (auto it = ours.begin(); it != ours.end(); ++it) {
            if (!theirs.contains(it.key())) {
                std::fprintf(stderr, "  shape: %s.%s not in fixture\n", path.c_str(), it.key().c_str());
                ok = false;
                continue;
            }
            ok &= SameShape(it.value(), theirs[it.key()], path + "." + it.key());
        }
        return ok;
    }
    if (ours.is_array() && !ours.empty() && !theirs.empty()) return SameShape(ours[0], theirs[0], path + "[0]");
    return true;
}

static void CheckClient(const json &msg, std::set<std::string> &seen) {
    const std::string type = msg["type"].get<std::string>();
    const std::string id = msg.value("id", "");
    const json &d = msg["data"];
    std::string frame;
    if (type == "HELLO") {
        rmgk::HelloParams p;
        p.username = d["username"];
        p.client_version = d["clientVersion"];
        p.rom_md5 = d["romHashes"][0];
        p.local_ip = d["localIp"];
        frame = rmgk::EncodeHello(p, id);
    } else if (type == "HEARTBEAT") {
        frame = rmgk::EncodeHeartbeat(d["pingToServer"]);
    } else if (type == "ROOM_CREATE") {
        rmgk::RoomCreateParams p;
        p.name = d["name"];
        p.rom = { d["rom"]["name"], d["rom"]["md5"], d["rom"]["region"] };
        p.max_players = d["maxPlayers"];
        p.delay = d["delay"];
        p.prediction = d["prediction"];
        p.password = d.value("password", "");
        p.visibility = d.value("visibility", "public");
        frame = rmgk::EncodeRoomCreate(p, id);
        json ours = json::parse(frame);
        CHECK(ours["data"]["rom"] == d["rom"]);
        CHECK(ours["data"]["maxPlayers"] == d["maxPlayers"]);
    } else if (type == "ROOM_JOIN") {
        frame = rmgk::EncodeRoomJoin(d["roomId"], d["pingMs"], id, d.value("password", ""));
        CHECK(json::parse(frame)["data"]["roomId"] == d["roomId"]);
    } else if (type == "ROOM_LEAVE") {
        frame = rmgk::EncodeRoomLeave();
    } else if (type == "ROOM_START") {
        frame = rmgk::EncodeRoomStart();
    } else if (type == "MATCH_CONNECTED") {
        frame = rmgk::EncodeMatchConnected();
    } else if (type == "MATCH_FINISHED") {
        frame = rmgk::EncodeMatchFinished();
    } else if (type == "CHALLENGE_SEND") {
        rmgk::RomInfo rom = { d["rom"]["name"], d["rom"]["md5"], d["rom"]["region"] };
        frame = rmgk::EncodeChallengeSend(d["toUserId"], rom, d.value("note", ""), id);
    } else if (type == "CHALLENGE_RESPOND") {
        frame = rmgk::EncodeChallengeRespond(d["challengeId"], d["accept"]);
    } else if (type == "CHALLENGE_CANCEL") {
        frame = rmgk::EncodeChallengeCancel(d["challengeId"]);
    } else if (type == "ROOM_KICK") {
        frame = rmgk::EncodeRoomKick(d["userId"]);
    } else if (type == "ROOM_SWAP_SLOTS") {
        frame = rmgk::EncodeRoomSwapSlots(d["slotA"], d["slotB"]);
    } else if (type == "ROOM_UPDATE_MAX_PLAYERS") {
        frame = rmgk::EncodeRoomUpdateMaxPlayers(d["maxPlayers"]);
    } else if (type == "ROOM_UPDATE_LATE_JOIN") {
        frame = rmgk::EncodeRoomUpdateLateJoin(d["enabled"]);
    } else {
        return; /* a message we do not send yet */
    }
    seen.insert(type);
    json ours = json::parse(frame);
    CHECK(ours["type"] == type);
    CHECK(ours.value("id", "") == id);
    bool shape = SameShape(ours, msg, type);
    if (!shape) std::fprintf(stderr, "  in %s\n", type.c_str());
    CHECK(shape);
}

static void CheckServer(const json &msg, std::set<std::string> &seen) {
    rmgk::Envelope env;
    std::string err;
    CHECK(rmgk::ParseEnvelope(msg.dump(), env, &err));
    const std::string &type = env.type;
    const json d = msg.value("data", json::object());
    if (type == "HELLO_OK") {
        rmgk::HelloOk h;
        CHECK(rmgk::ParseHelloOk(env.data_json, h, &err));
        CHECK(h.user_id == d["userId"].get<uint64_t>());
        CHECK(h.username == d["username"]);
        CHECK(h.udp_anchor == d.value("udpAnchor", ""));
    } else if (type == "HELLO_FAIL" || type == "ROOM_JOIN_FAIL" || type == "ROOM_CREATE_FAIL" || type == "ROOM_LEFT") {
        std::string reason, message;
        CHECK(rmgk::ParseReason(env.data_json, reason, &message, &err));
        CHECK(reason == d["reason"]);
    } else if (type == "ROOM_LIST") {
        std::vector<rmgk::RoomSummary> rooms;
        CHECK(rmgk::ParseRoomList(env.data_json, rooms, &err));
        size_t n = d["rooms"].is_array() ? d["rooms"].size() : 0;
        CHECK(rooms.size() == n);
        if (n) {
            CHECK(rooms[0].id == d["rooms"][0]["id"].get<uint64_t>());
            CHECK(rooms[0].players == d["rooms"][0]["players"].get<int>());
            CHECK(rooms[0].rom_md5 == d["rooms"][0]["rom"]["md5"]);
            CHECK(rooms[0].rom_name == d["rooms"][0]["rom"]["name"]);
        }
    } else if (type == "ROOM_CREATED") {
        uint64_t room = 0;
        CHECK(rmgk::ParseRoomCreated(env.data_json, room, &err));
        CHECK(room == d["roomId"].get<uint64_t>());
    } else if (type == "PRESENCE_FULL") {
        std::vector<rmgk::PresenceUser> users;
        CHECK(rmgk::ParsePresenceFull(env.data_json, users, &err));
        CHECK(users.size() == d["users"].size());
        CHECK(users.size() < 2 || (users[1].id == d["users"][1]["id"].get<uint64_t>() &&
                                   users[1].state == d["users"][1]["state"] &&
                                   users[1].room_name == d["users"][1].value("currentRoomName", "")));
    } else if (type == "PRESENCE_DELTA") {
        std::vector<rmgk::PresenceUser> added, updated;
        std::vector<uint64_t> removed;
        CHECK(rmgk::ParsePresenceDelta(env.data_json, added, removed, updated, &err));
        CHECK(added.size() == d.value("added", json::array()).size());
        CHECK(removed.size() == d.value("removed", json::array()).size());
        CHECK(updated.size() == d.value("updated", json::array()).size());
        std::vector<rmgk::PresenceUser> list = { { 4, "dave", "idle", "x", "" }, { 9, "bob", "in_room", "x", "r" } };
        rmgk::ApplyPresenceDelta(list, added, removed, updated);
        CHECK(list.size() == 2 && list[0].username == "bob" && list[0].state == updated[0].state &&
              list[1].username == added[0].username);
    } else if (type == "CHALLENGE_SENT" || type == "CHALLENGE_INCOMING") {
        rmgk::Challenge c;
        CHECK(rmgk::ParseChallenge(env.data_json, type == "CHALLENGE_INCOMING", c, &err));
        CHECK(c.challenge_id == d["challengeId"].get<uint64_t>());
        CHECK(c.expires_in_ms == d["expiresInMs"].get<int>());
        CHECK(c.invite == d.value("invite", false) && c.room_name == d.value("roomName", ""));
        CHECK(type != "CHALLENGE_INCOMING" || c.from_username == d["fromUsername"]);
    } else if (type == "CHALLENGE_RESULT") {
        uint64_t cid = 0;
        std::string result;
        CHECK(rmgk::ParseChallengeResult(env.data_json, cid, result, &err));
        CHECK(result == d["result"] && cid == d.value("challengeId", (uint64_t)0));
    } else if (type == "MATCH_PEER_LEFT") {
        rmgk::PeerLeft l;
        CHECK(rmgk::ParsePeerLeft(env.data_json, l, &err));
        CHECK(l.user_id == d["userId"].get<uint64_t>() && l.slot == d.value("slot", 0) && l.reason == d["reason"]);
    } else if (type == "ROOM_STATE" || type == "ROOM_JOIN_OK") {
        rmgk::RoomState st;
        CHECK(rmgk::ParseRoomState(env.data_json, st, &err));
        CHECK(st.host_id == d["hostId"].get<uint64_t>());
        CHECK(st.players.size() == d["players"].size());
        CHECK(st.players.size() < 2 || st.players[1].slot == d["players"][1]["slot"].get<int>());
    } else if (type == "MATCH_BEGIN") {
        rmgk::MatchBegin mb;
        CHECK(rmgk::ParseMatchBegin(env.data_json, mb, &err));
        CHECK(mb.match_id == d["matchId"].get<uint64_t>());
        CHECK(mb.peers.size() == d["peers"].size());
        CHECK(mb.peers[0].public_port == d["peers"][0]["publicPort"].get<int>());
    } else {
        return;
    }
    if (!err.empty()) std::fprintf(stderr, "  %s: %s\n", type.c_str(), err.c_str());
    seen.insert(type);
}

static void CheckAnchor() {
    std::vector<uint8_t> reg = rmgk::AnchorPacket(0x01, 0x0102030405060708ULL);
    const uint8_t want[] = { 'R', 'M', 'G', 'K', 1, 1, 2, 3, 4, 5, 6, 7, 8 };
    CHECK(reg.size() == sizeof(want) && std::equal(reg.begin(), reg.end(), want));
    std::string text = "203.0.113.5";
    std::vector<uint8_t> r = { 'R', 'M', 'G', 'K', 1, (uint8_t)text.size() };
    r.insert(r.end(), text.begin(), text.end());
    r.push_back(0xC7);
    r.push_back(0x38); /* 51000 */
    std::string ip;
    int port = 0;
    CHECK(rmgk::ParseAnchorReply(r.data(), r.size(), ip, port) && ip == text && port == 51000);
    CHECK(!rmgk::ParseAnchorReply(r.data(), r.size() - 1, ip, port));
    r[4] = 2;
    CHECK(!rmgk::ParseAnchorReply(r.data(), r.size(), ip, port));
    /* The real server sends raw address bytes: 4 for IPv4, 16 for IPv6. */
    const std::vector<uint8_t> v4 = { 'R', 'M', 'G', 'K', 1, 4, 203, 0, 113, 138, 0xDB, 0x15 };
    CHECK(rmgk::ParseAnchorReply(v4.data(), v4.size(), ip, port) && ip == "203.0.113.138" && port == 56085);
    std::vector<uint8_t> v6 = { 'R', 'M', 'G', 'K', 1, 16, 0x20, 0x01, 0x0d, 0xb8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 };
    v6.push_back(0x18);
    v6.push_back(0xDC); /* 6364 */
    CHECK(rmgk::ParseAnchorReply(v6.data(), v6.size(), ip, port) && ip == "2001:db8:0:0:0:0:0:1" && port == 6364);
    std::string host;
    CHECK(rmgk::SplitHostPort("198.51.100.1:6364", host, port) && host == "198.51.100.1" && port == 6364);
    CHECK(!rmgk::SplitHostPort("198.51.100.1", host, port));
    CHECK(!rmgk::SplitHostPort("h:99999", host, port));
    CHECK(!rmgk::SplitHostPort(":5", host, port));
}

static void CheckRejects() {
    rmgk::Envelope env;
    rmgk::RoomState st;
    rmgk::MatchBegin mb;
    std::vector<rmgk::RoomSummary> rooms;
    std::string err;
    CHECK(!rmgk::ParseEnvelope("not json", env, &err));
    CHECK(!rmgk::ParseEnvelope("{\"id\":\"x\"}", env, &err));
    CHECK(!rmgk::ParseEnvelope("{\"type\":\"X\",\"data\":3}", env, &err));
    CHECK(rmgk::ParseEnvelope("{\"type\":\"ROOM_START\"}", env, &err) && env.data_json == "{}");
    CHECK(!rmgk::ParseRoomState("{\"id\":1,\"name\":\"a\",\"hostId\":1,\"maxPlayers\":2,\"state\":\"waiting\"}", st, &err));
    CHECK(!rmgk::ParseRoomList("{\"rooms\":[{\"id\":\"3\"}]}", rooms, &err));
    CHECK(!rmgk::ParseMatchBegin("{\"matchId\":1,\"peers\":[{\"userId\":1,\"username\":\"a\"}]}", mb, &err));
    CHECK(!rmgk::ParseRoomList("{\"rooms\":[{\"id\":-1,\"name\":\"a\",\"players\":1,\"maxPlayers\":2,\"state\":\"w\"}]}",
                               rooms, &err));
}

int main(int argc, char **argv) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: %s messages.jsonl\n", argv[0]);
        return 2;
    }
    std::ifstream in(argv[1]);
    if (!in) {
        std::fprintf(stderr, "cannot open %s\n", argv[1]);
        return 2;
    }
    std::set<std::string> seen;
    std::string line;
    int lines = 0;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        json row = json::parse(line);
        lines++;
        if (row["dir"] == "c2s") CheckClient(row["msg"], seen);
        else CheckServer(row["msg"], seen);
    }
    CheckRejects();
    CheckAnchor();
    const char *need[] = { "HELLO", "HELLO_OK", "HELLO_FAIL", "HEARTBEAT", "ROOM_CREATE", "ROOM_CREATED",
                           "ROOM_CREATE_FAIL", "ROOM_JOIN", "ROOM_JOIN_FAIL", "ROOM_LIST", "ROOM_STATE", "ROOM_LEAVE",
                           "ROOM_LEFT", "ROOM_START", "MATCH_BEGIN", "MATCH_CONNECTED", "MATCH_FINISHED",
                          
                           "PRESENCE_FULL", "PRESENCE_DELTA", "ROOM_JOIN_OK", "CHALLENGE_SEND", "CHALLENGE_SENT",
                           "CHALLENGE_INCOMING", "CHALLENGE_RESPOND", "CHALLENGE_CANCEL", "CHALLENGE_RESULT",
                           "ROOM_KICK", "ROOM_SWAP_SLOTS", "ROOM_UPDATE_MAX_PLAYERS", "ROOM_UPDATE_LATE_JOIN",
                           "MATCH_PEER_LEFT" };
    for (const char *t : need) {
        if (!seen.count(t)) {
            std::fprintf(stderr, "no fixture covered %s\n", t);
            gFailures++;
        }
    }
    std::printf("rmgk lobby proto: %d fixture lines, %d message types checked, %d failures\n", lines, (int)seen.size(),
                gFailures);
    return gFailures ? 1 : 0;
}
