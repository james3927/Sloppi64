/**
 * rmgk_lobby_proto.cpp - encode/parse RMG-K lobby messages (see rmgk_lobby_proto.h). Written from behaviour only.
 */
#include "rmgk_lobby_proto.h"

#include <cstdio>

#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace rmgk {
namespace {

std::string Frame(const char *type, const std::string &id, json data) {
    json j;
    j["type"] = type;
    if (!id.empty()) j["id"] = id;
    j["data"] = std::move(data);
    return j.dump();
}

bool Fail(std::string *err, const std::string &why) {
    if (err) *err = why;
    return false;
}

bool Load(const std::string &text, json &out, std::string *err) {
    out = json::parse(text, nullptr, false);
    if (out.is_discarded()) return Fail(err, "not JSON");
    if (!out.is_object()) return Fail(err, "data is not an object");
    return true;
}

bool GetU64(const json &j, const char *key, uint64_t &out, std::string *err) {
    if (!j.contains(key) || !j[key].is_number_unsigned()) {
        if (j.contains(key) && j[key].is_number_integer() && j[key].get<int64_t>() >= 0) {
            out = (uint64_t)j[key].get<int64_t>();
            return true;
        }
        return Fail(err, std::string("missing unsigned ") + key);
    }
    out = j[key].get<uint64_t>();
    return true;
}

bool GetInt(const json &j, const char *key, int &out, std::string *err) {
    if (!j.contains(key) || !j[key].is_number_integer()) return Fail(err, std::string("missing integer ") + key);
    out = j[key].get<int>();
    return true;
}

bool GetStr(const json &j, const char *key, std::string &out, std::string *err) {
    if (!j.contains(key) || !j[key].is_string()) return Fail(err, std::string("missing string ") + key);
    out = j[key].get<std::string>();
    return true;
}

/* Optional fields: absent is fine, a wrong type is not. */
bool OptStr(const json &j, const char *key, std::string &out, std::string *err) {
    if (!j.contains(key)) return true;
    return GetStr(j, key, out, err);
}

bool OptInt(const json &j, const char *key, int &out, std::string *err) {
    if (!j.contains(key)) return true;
    return GetInt(j, key, out, err);
}

bool OptBool(const json &j, const char *key, bool &out, std::string *err) {
    if (!j.contains(key)) return true;
    if (!j[key].is_boolean()) return Fail(err, std::string("not a bool: ") + key);
    out = j[key].get<bool>();
    return true;
}

} // namespace

std::string EncodeHello(const HelloParams &p, const std::string &id) {
    json d;
    d["username"] = p.username;
    d["clientVersion"] = p.client_version;
    d["romHashes"] = json::array();
    if (!p.rom_md5.empty()) d["romHashes"].push_back(p.rom_md5);
    if (!p.local_ip.empty()) d["localIp"] = p.local_ip;
    /* We have no ICE, late join, save data or game options yet: say so rather than leave the server to guess. */
    d["iceSupported"] = false;
    d["lateJoin"] = false;
    d["saveData"] = false;
    d["gameOptions"] = false;
    /* We show invites (CHALLENGE_*). The server only routes challenges to clients that say so. */
    d["social"] = true;
    return Frame("HELLO", id, std::move(d));
}

std::string EncodeHeartbeat(int ping_to_server_ms) {
    json d;
    d["pingToServer"] = ping_to_server_ms;
    return Frame("HEARTBEAT", "", std::move(d));
}

std::string EncodeRoomCreate(const RoomCreateParams &p, const std::string &id) {
    json d;
    d["name"] = p.name;
    d["rom"] = { { "name", p.rom.name }, { "md5", p.rom.md5 }, { "region", p.rom.region } };
    d["maxPlayers"] = p.max_players;
    d["delay"] = p.delay;
    d["prediction"] = p.prediction;
    d["visibility"] = p.visibility.empty() ? "public" : p.visibility;
    if (!p.password.empty()) d["password"] = p.password;
    return Frame("ROOM_CREATE", id, std::move(d));
}

std::string EncodeRoomJoin(uint64_t room_id, int ping_ms, const std::string &id, const std::string &password) {
    json d;
    d["roomId"] = room_id;
    d["pingMs"] = ping_ms;
    d["pingMeasured"] = false;
    if (!password.empty()) d["password"] = password;
    return Frame("ROOM_JOIN", id, std::move(d));
}

std::string EncodeRoomLeave() { return Frame("ROOM_LEAVE", "", json::object()); }
std::string EncodeRoomStart() { return Frame("ROOM_START", "", json::object()); }
std::string EncodeMatchConnected() { return Frame("MATCH_CONNECTED", "", json::object()); }
std::string EncodeMatchFinished() { return Frame("MATCH_FINISHED", "", json::object()); }

std::string EncodeChallengeSend(uint64_t to_user_id, const RomInfo &rom, const std::string &note, const std::string &id) {
    json d;
    d["toUserId"] = to_user_id;
    d["rom"] = { { "name", rom.name }, { "md5", rom.md5 }, { "region", rom.region } };
    if (!note.empty()) d["note"] = note;
    return Frame("CHALLENGE_SEND", id, std::move(d));
}

std::string EncodeChallengeRespond(uint64_t challenge_id, bool accept) {
    return Frame("CHALLENGE_RESPOND", "", { { "challengeId", challenge_id }, { "accept", accept } });
}

std::string EncodeChallengeCancel(uint64_t challenge_id) {
    return Frame("CHALLENGE_CANCEL", "", { { "challengeId", challenge_id } });
}

std::string EncodeRoomKick(uint64_t user_id) { return Frame("ROOM_KICK", "", { { "userId", user_id } }); }

std::string EncodeRoomSwapSlots(int slot_a, int slot_b) {
    return Frame("ROOM_SWAP_SLOTS", "", { { "slotA", slot_a }, { "slotB", slot_b } });
}

std::string EncodeRoomUpdateMaxPlayers(int max_players) {
    return Frame("ROOM_UPDATE_MAX_PLAYERS", "", { { "maxPlayers", max_players } });
}

std::string EncodeRoomUpdateLateJoin(bool enabled) {
    return Frame("ROOM_UPDATE_LATE_JOIN", "", { { "enabled", enabled } });
}

std::vector<uint8_t> AnchorPacket(uint8_t op, uint64_t user_id) {
    std::vector<uint8_t> out = { 'R', 'M', 'G', 'K', op };
    for (int shift = 56; shift >= 0; shift -= 8) out.push_back((uint8_t)(user_id >> shift));
    return out;
}

bool ParseAnchorReply(const uint8_t *data, size_t len, std::string &ip, int &port) {
    if (len < 6 || data[0] != 'R' || data[1] != 'M' || data[2] != 'G' || data[3] != 'K' || data[4] != 0x01) return false;
    size_t n = data[5];
    if (n == 0 || len < 6 + n + 2) return false;
    if (n == 4) { /* the server sends the address as raw bytes: 4 for IPv4 */
        char buf[16];
        std::snprintf(buf, sizeof(buf), "%u.%u.%u.%u", data[6], data[7], data[8], data[9]);
        ip = buf;
    } else if (n == 16) { /* 16 for IPv6 */
        static const char hex[] = "0123456789abcdef";
        ip.clear();
        for (int i = 0; i < 16; i += 2) {
            if (i) ip += ':';
            unsigned v = (data[6 + i] << 8) | data[7 + i];
            bool lead = true;
            for (int sh = 12; sh >= 0; sh -= 4) {
                unsigned d = (v >> sh) & 15;
                if (d || !lead || sh == 0) { ip += hex[d]; lead = false; }
            }
        }
    } else {
        ip.assign((const char *)data + 6, n);
    }
    port = (data[6 + n] << 8) | data[7 + n];
    return port > 0;
}

bool SplitHostPort(const std::string &text, std::string &host, int &port) {
    size_t colon = text.rfind(':');
    if (colon == std::string::npos || colon == 0 || colon + 1 >= text.size()) return false;
    host = text.substr(0, colon);
    port = 0;
    for (size_t i = colon + 1; i < text.size(); i++) {
        if (text[i] < '0' || text[i] > '9') return false;
        port = port * 10 + (text[i] - '0');
        if (port > 65535) return false;
    }
    return port > 0;
}

bool ParseEnvelope(const std::string &frame, Envelope &out, std::string *err) {
    json j;
    if (!Load(frame, j, err)) return false;
    if (!GetStr(j, "type", out.type, err)) return false;
    out.id.clear();
    if (!OptStr(j, "id", out.id, err)) return false;
    if (j.contains("data") && !j["data"].is_null()) {
        if (!j["data"].is_object()) return Fail(err, "data is not an object");
        out.data_json = j["data"].dump();
    } else {
        out.data_json = "{}";
    }
    return true;
}

bool ParseHelloOk(const std::string &data_json, HelloOk &out, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    out = HelloOk{};
    return GetU64(j, "userId", out.user_id, err) && GetStr(j, "username", out.username, err) &&
           OptStr(j, "observedIp", out.observed_ip, err) && OptStr(j, "udpAnchor", out.udp_anchor, err);
}

bool ParseReason(const std::string &data_json, std::string &reason, std::string *message, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    reason.clear();
    if (!OptStr(j, "reason", reason, err)) return false;
    if (message) {
        message->clear();
        if (!OptStr(j, "message", *message, err)) return false;
    }
    return true;
}

bool ParseRoomList(const std::string &data_json, std::vector<RoomSummary> &out, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    out.clear();
    if (!j.contains("rooms") || !(j["rooms"].is_array() || j["rooms"].is_null())) return Fail(err, "missing rooms");
    if (j["rooms"].is_null()) return true; /* an empty Go slice marshals as null */
    for (const json &r : j["rooms"]) {
        if (!r.is_object()) return Fail(err, "room is not an object");
        RoomSummary s;
        if (!GetU64(r, "id", s.id, err) || !GetStr(r, "name", s.name, err) || !GetInt(r, "players", s.players, err) ||
            !GetInt(r, "maxPlayers", s.max_players, err) || !GetStr(r, "state", s.state, err) ||
            !OptStr(r, "hostName", s.host_name, err) || !OptBool(r, "hasPassword", s.has_password, err) ||
            !OptBool(r, "private", s.is_private, err) || !OptBool(r, "lateJoin", s.late_join, err)) {
            return false;
        }
        if (r.contains("matchId") && !GetU64(r, "matchId", s.match_id, err)) return false;
        if (r.contains("rom")) {
            if (!r["rom"].is_object()) return Fail(err, "rom is not an object");
            if (!OptStr(r["rom"], "md5", s.rom_md5, err) || !OptStr(r["rom"], "name", s.rom_name, err)) return false;
        }
        out.push_back(std::move(s));
    }
    return true;
}

bool ParseRoomCreated(const std::string &data_json, uint64_t &room_id, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    return GetU64(j, "roomId", room_id, err);
}

bool ParseRoomState(const std::string &data_json, RoomState &out, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    out = RoomState{};
    if (!GetU64(j, "id", out.id, err) || !GetStr(j, "name", out.name, err) || !GetU64(j, "hostId", out.host_id, err) ||
        !GetInt(j, "maxPlayers", out.max_players, err) || !GetStr(j, "state", out.state, err)) {
        return false;
    }
    if (!j.contains("players") || !(j["players"].is_array() || j["players"].is_null())) return Fail(err, "missing players");
    if (j["players"].is_null()) return true;
    for (const json &p : j["players"]) {
        if (!p.is_object()) return Fail(err, "player is not an object");
        Seat s;
        if (!GetU64(p, "userId", s.user_id, err) || !GetStr(p, "username", s.username, err) ||
            !GetInt(p, "slot", s.slot, err)) {
            return false;
        }
        out.players.push_back(std::move(s));
    }
    return true;
}

bool ParseMatchBegin(const std::string &data_json, MatchBegin &out, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    out = MatchBegin{};
    if (!GetU64(j, "matchId", out.match_id, err)) return false;
    if (!j.contains("peers") || !j["peers"].is_array()) return Fail(err, "missing peers");
    for (const json &p : j["peers"]) {
        if (!p.is_object()) return Fail(err, "peer is not an object");
        MatchPeer m;
        if (!GetU64(p, "userId", m.user_id, err) || !GetStr(p, "username", m.username, err) ||
            !GetInt(p, "slot", m.slot, err) || !OptStr(p, "publicIp", m.public_ip, err) ||
            !OptInt(p, "publicPort", m.public_port, err) || !OptStr(p, "localIp", m.local_ip, err)) {
            return false;
        }
        out.peers.push_back(std::move(m));
    }
    return true;
}

namespace {

bool ParsePresenceUser(const json &u, PresenceUser &out, std::string *err) {
    if (!u.is_object()) return Fail(err, "user is not an object");
    out = PresenceUser{};
    return GetU64(u, "id", out.id, err) && GetStr(u, "username", out.username, err) &&
           GetStr(u, "state", out.state, err) && GetStr(u, "region", out.region, err) &&
           OptStr(u, "currentRoomName", out.room_name, err) && OptStr(u, "clientVersion", out.client_version, err);
}

bool ParseUsers(const json &j, const char *key, bool required, std::vector<PresenceUser> &out, std::string *err) {
    out.clear();
    if (!j.contains(key) || j[key].is_null()) return required ? (j.contains(key) || Fail(err, std::string("missing ") + key)) : true;
    if (!j[key].is_array()) return Fail(err, std::string(key) + " is not an array");
    for (const json &u : j[key]) {
        PresenceUser p;
        if (!ParsePresenceUser(u, p, err)) return false;
        out.push_back(std::move(p));
    }
    return true;
}

} // namespace

bool ParsePresenceFull(const std::string &data_json, std::vector<PresenceUser> &users, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    return ParseUsers(j, "users", true, users, err);
}

bool ParsePresenceDelta(const std::string &data_json, std::vector<PresenceUser> &added, std::vector<uint64_t> &removed,
                        std::vector<PresenceUser> &updated, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    if (!ParseUsers(j, "added", false, added, err) || !ParseUsers(j, "updated", false, updated, err)) return false;
    removed.clear();
    if (j.contains("removed") && !j["removed"].is_null()) {
        if (!j["removed"].is_array()) return Fail(err, "removed is not an array");
        for (const json &r : j["removed"]) {
            if (!r.is_number_integer() || r.get<int64_t>() < 0) return Fail(err, "removed id is not unsigned");
            removed.push_back(r.get<uint64_t>());
        }
    }
    return true;
}

void ApplyPresenceDelta(std::vector<PresenceUser> &list, const std::vector<PresenceUser> &added,
                        const std::vector<uint64_t> &removed, const std::vector<PresenceUser> &updated) {
    for (uint64_t id : removed) {
        for (size_t i = 0; i < list.size(); i++) {
            if (list[i].id == id) {
                list.erase(list.begin() + (long)i);
                break;
            }
        }
    }
    for (const std::vector<PresenceUser> *part : { &added, &updated }) {
        for (const PresenceUser &u : *part) {
            bool found = false;
            for (PresenceUser &have : list) {
                if (have.id == u.id) {
                    have = u;
                    found = true;
                    break;
                }
            }
            if (!found) list.push_back(u);
        }
    }
}

bool ParseChallenge(const std::string &data_json, bool incoming, Challenge &out, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    out = Challenge{};
    if (!GetU64(j, "challengeId", out.challenge_id, err) || !GetU64(j, "toUserId", out.to_user_id, err) ||
        !GetStr(j, "toUsername", out.to_username, err) || !GetInt(j, "expiresInMs", out.expires_in_ms, err) ||
        !OptStr(j, "note", out.note, err) || !OptBool(j, "invite", out.invite, err) ||
        !OptStr(j, "roomName", out.room_name, err)) {
        return false;
    }
    if (incoming && (!GetU64(j, "fromUserId", out.from_user_id, err) || !GetStr(j, "fromUsername", out.from_username, err))) {
        return false;
    }
    if (!j.contains("rom") || !j["rom"].is_object()) return Fail(err, "missing rom");
    return OptStr(j["rom"], "name", out.rom.name, err) && OptStr(j["rom"], "md5", out.rom.md5, err) &&
           OptStr(j["rom"], "region", out.rom.region, err);
}

bool ParseChallengeResult(const std::string &data_json, uint64_t &challenge_id, std::string &result, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    challenge_id = 0;
    if (j.contains("challengeId") && !GetU64(j, "challengeId", challenge_id, err)) return false;
    return GetStr(j, "result", result, err);
}

bool ParsePeerLeft(const std::string &data_json, PeerLeft &out, std::string *err) {
    json j;
    if (!Load(data_json, j, err)) return false;
    out = PeerLeft{};
    return GetU64(j, "matchId", out.match_id, err) && GetU64(j, "userId", out.user_id, err) &&
           GetStr(j, "username", out.username, err) && GetStr(j, "reason", out.reason, err) &&
           OptInt(j, "slot", out.slot, err);
}

} // namespace rmgk
