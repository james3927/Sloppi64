/**
 * rmgk_lobby_proto.h - message shapes of the RMG-K rollback lobby (mupen-rollback-lobby), written by us from its
 * observed behaviour and field names. No code from that repo (it has no licence) or from RMG-K (GPL-3) is copied.
 * Pure functions: no sockets, no threads, so test_rmgk_lobby_proto.cpp can check them against
 * fixtures/lobby-messages.jsonl.
 *
 * Envelope: one WebSocket text frame per message, {"type": "...", "id": "..." (optional), "data": {...}}.
 */
#ifndef PORT_NETPLAY_RMGK_LOBBY_PROTO_H
#define PORT_NETPLAY_RMGK_LOBBY_PROTO_H

#include <cstdint>
#include <string>
#include <vector>

namespace rmgk {

struct RomInfo {
    std::string name;
    std::string md5;
    std::string region;
};

struct HelloParams {
    std::string username;
    std::string client_version;
    std::string rom_md5;
    std::string local_ip;
};

struct RoomCreateParams {
    std::string name;
    RomInfo rom;
    int max_players = 2;
    int delay = 2;
    int prediction = 7;
    std::string password;              /* empty: open room */
    std::string visibility = "public"; /* or "invite_only": unlisted, joined only by invite */
};

/* Client to server. Each returns one JSON text frame. */
std::string EncodeHello(const HelloParams &p, const std::string &id);
std::string EncodeHeartbeat(int ping_to_server_ms);
std::string EncodeRoomCreate(const RoomCreateParams &p, const std::string &id);
std::string EncodeRoomJoin(uint64_t room_id, int ping_ms, const std::string &id, const std::string &password = "");
std::string EncodeRoomLeave();
std::string EncodeRoomStart();
std::string EncodeMatchConnected();
std::string EncodeMatchFinished();

/* Invites and host controls. CHALLENGE_SEND from inside a room is an invite to it (the lobby ignores rom). */
std::string EncodeChallengeSend(uint64_t to_user_id, const RomInfo &rom, const std::string &note, const std::string &id);
std::string EncodeChallengeRespond(uint64_t challenge_id, bool accept);
std::string EncodeChallengeCancel(uint64_t challenge_id);
std::string EncodeRoomKick(uint64_t user_id);
std::string EncodeRoomSwapSlots(int slot_a, int slot_b);
std::string EncodeRoomUpdateMaxPlayers(int max_players);
std::string EncodeRoomUpdateLateJoin(bool enabled);

/* UDP anchor (the lobby's address-reflection port, HELLO_OK.udpAnchor). Big-endian, from observed behaviour:
 * register  = "RMGK", 0x01, u64 user id            -> reply "RMGK", 0x01, u8 ip length, ip text, u16 port
 * keepalive = "RMGK", 0x02, u64 user id            -> reply "RMGK", 0x02
 * The reply names the endpoint the lobby saw, which it later hands to peers as publicIp:publicPort. */
std::vector<uint8_t> AnchorPacket(uint8_t op, uint64_t user_id);
bool ParseAnchorReply(const uint8_t *data, size_t len, std::string &ip, int &port);
/* "host:port" -> parts; false when malformed. */
bool SplitHostPort(const std::string &text, std::string &host, int &port);

struct Envelope {
    std::string type;
    std::string id;
    std::string data_json; /* "{}" when absent */
};

/* Server to client. Each returns false (and leaves *err set) when a required field is missing or has the wrong type. */
bool ParseEnvelope(const std::string &frame, Envelope &out, std::string *err);

struct HelloOk {
    uint64_t user_id = 0;
    std::string username;
    std::string observed_ip;
    std::string udp_anchor; /* "host:port", may be empty */
};
bool ParseHelloOk(const std::string &data_json, HelloOk &out, std::string *err);

/* HELLO_FAIL, ROOM_JOIN_FAIL, ROOM_CREATE_FAIL, ROOM_LEFT: {"reason": "..."}; message is optional. */
bool ParseReason(const std::string &data_json, std::string &reason, std::string *message, std::string *err);

struct RoomSummary {
    uint64_t id = 0;
    std::string name;
    std::string host_name;
    std::string rom_md5;
    std::string rom_name;
    int players = 0;
    int max_players = 0;
    std::string state;
    bool has_password = false;
    bool is_private = false; /* made for a challenge; refuses ROOM_JOIN */
    bool late_join = false;  /* in game with a free seat a late joiner may take */
    uint64_t match_id = 0;   /* set while in game */
};
bool ParseRoomList(const std::string &data_json, std::vector<RoomSummary> &out, std::string *err);
bool ParseRoomCreated(const std::string &data_json, uint64_t &room_id, std::string *err);

struct Seat {
    uint64_t user_id = 0;
    std::string username;
    int slot = 0;
};

struct RoomState {
    uint64_t id = 0;
    std::string name;
    uint64_t host_id = 0;
    int max_players = 0;
    std::string state;
    std::vector<Seat> players;
};
bool ParseRoomState(const std::string &data_json, RoomState &out, std::string *err);

struct MatchPeer {
    uint64_t user_id = 0;
    std::string username;
    std::string public_ip;
    int public_port = 0;
    std::string local_ip;
    int slot = 0;
};

struct MatchBegin {
    uint64_t match_id = 0;
    std::vector<MatchPeer> peers;
};
bool ParseMatchBegin(const std::string &data_json, MatchBegin &out, std::string *err);

/* The online list. state is one of idle, browsing, hosting, in_room, searching, playing, spectating, away. */
struct PresenceUser {
    uint64_t id = 0;
    std::string username;
    std::string state;
    std::string region;
    std::string room_name;      /* currentRoomName, when in a listed room */
    std::string client_version; /* "sloppi64-*" for Sloppi64; RMG-K releases otherwise */
};
bool ParsePresenceFull(const std::string &data_json, std::vector<PresenceUser> &users, std::string *err);
/* added and updated replace by id; removed are ids. Each part is optional. */
bool ParsePresenceDelta(const std::string &data_json, std::vector<PresenceUser> &added, std::vector<uint64_t> &removed,
                        std::vector<PresenceUser> &updated, std::string *err);
/* Applies PRESENCE_DELTA to a list kept from PRESENCE_FULL. */
void ApplyPresenceDelta(std::vector<PresenceUser> &list, const std::vector<PresenceUser> &added,
                        const std::vector<uint64_t> &removed, const std::vector<PresenceUser> &updated);

/* Invites. CHALLENGE_SENT (to the sender) and CHALLENGE_INCOMING (to the one asked) share this shape. */
struct Challenge {
    uint64_t challenge_id = 0;
    uint64_t from_user_id = 0; /* INCOMING only */
    std::string from_username; /* INCOMING only */
    uint64_t to_user_id = 0;
    std::string to_username;
    RomInfo rom;
    std::string note;
    int expires_in_ms = 0;
    bool invite = false;       /* into the sender's room, named here */
    std::string room_name;
};
bool ParseChallenge(const std::string &data_json, bool incoming, Challenge &out, std::string *err);
/* CHALLENGE_RESULT: accepted, declined, timeout, cancelled, busy, unavailable, no_game, cooldown, pending, ... */
bool ParseChallengeResult(const std::string &data_json, uint64_t &challenge_id, std::string &result, std::string *err);

/* MATCH_PEER_LEFT: a player dropped out; their slot goes idle for the rest of the match. */
struct PeerLeft {
    uint64_t match_id = 0;
    uint64_t user_id = 0;
    std::string username;
    std::string reason;
    int slot = 0; /* 1-based; 0 when unknown */
};
bool ParsePeerLeft(const std::string &data_json, PeerLeft &out, std::string *err);

} // namespace rmgk

#endif /* PORT_NETPLAY_RMGK_LOBBY_PROTO_H */
