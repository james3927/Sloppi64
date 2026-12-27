#pragma once

#include <stdint.h>

#define NETPLAY_MAX_PLAYERS 4

#ifdef __cplusplus
extern "C" {
#endif

struct NetplayPick {
    uint8_t fkind, costume, tap_jump_disabled, ready;
};

enum NetplayLobbyState {
    NP_LOBBY_IDLE,
    NP_LOBBY_HOSTING,
    NP_LOBBY_JOINING,
    NP_LOBBY_CONNECTED,
    NP_LOBBY_STARTING,
    NP_LOBBY_IN_MATCH,
    NP_LOBBY_POST_MATCH,
    NP_LOBBY_ERROR
};

void port_netplay_lobby_poll(void);
void port_netplay_lobby_draw(void);
void port_netplay_lobby_on_match_end(int reason);
int port_netplay_lobby_state(void);
const char *port_netplay_lobby_status_text(void);
int port_netplay_lobby_in_match(void);

/* Provided by the port. */
uint32_t port_netplay_build_id(void);
int port_netplay_fighter_count(void);
const char *port_netplay_fighter_name(int i);
int port_netplay_fighter_kind(int i);
int port_netplay_costume_count(int fkind);
int port_netplay_stage_count(void);
const char *port_netplay_stage_name(int i);
int port_netplay_stage_kind(int i);
uint32_t port_netplay_build_config(const struct NetplayPick *picks, int player_count,
                                   int stage_kind, int delay, int rollback_frames, int stocks, int minutes, uint32_t seed,
                                   uint8_t *out, uint32_t cap);
/* The same with the standard rules instead of this player's own: a match with no host (friend code, a set). */
uint32_t port_netplay_build_standard_config(const struct NetplayPick *picks, int player_count, int stage_kind,
                                            int delay, int rollback_frames, uint32_t seed, uint8_t *out, uint32_t cap);
int port_netplay_apply_config(const uint8_t *cfg, uint32_t len, int player_count);
void port_netplay_cancel_config(void);
void port_netplay_begin_match(int local_player, const char *const *addresses, int player_count, uint16_t local_port);
/* The other player's tag for this online session (shown on the online character select): set by whoever starts the session, "" when
 * unknown or after it ends. */
void port_netplay_set_online_opponent(const char *tag);
const char *port_netplay_online_opponent_tag(void);
/* The same, into the online lockstep CSS when the RMG-K core can carry it (else the direct battle); 1 = CSS. */
int port_netplay_begin_online(int local_player, const char *const *addresses, int player_count, uint16_t local_port,
                              int ranked);
int port_netplay_tap_jump_disabled_local(void);

#ifdef __cplusplus
} // extern "C"

#include <memory>
#include <string>
#include <vector>

// Keep the online client's two-player calls independent of the LAN roster.
inline uint32_t port_netplay_build_config(const NetplayPick *p1, const NetplayPick *p2, int stage, int delay,
                                          int rollback, uint32_t seed, uint8_t *out, uint32_t cap) {
    const NetplayPick picks[] = {*p1, *p2};
    return port_netplay_build_standard_config(picks, 2, stage, delay, rollback, seed, out, cap);
}
inline int port_netplay_apply_config(const uint8_t *cfg, uint32_t len) {
    return port_netplay_apply_config(cfg, len, 2);
}
inline void port_netplay_begin_match(int local_player, const char *peer_addr, uint16_t local_port) {
    const char *addresses[] = {peer_addr, peer_addr};
    port_netplay_begin_match(local_player, addresses, 2, local_port);
}

namespace netplay {

// Resolve duplicate colours for the match without changing anyone's lobby selection.
bool match_costumes(const NetplayPick *picks, int player_count, uint8_t *costumes);

struct LobbyView {
    NetplayLobbyState state = NP_LOBBY_IDLE;
    const char *status = "Host a game or join another player.";
    const char *last_result = nullptr;
    const char *failure = nullptr; // why this session can't work out, null while nothing is wrong
    uint16_t local_port = 0;
    std::string addresses[NETPLAY_MAX_PLAYERS];
    std::string tags[NETPLAY_MAX_PLAYERS];
    int player_count = 0;
    int max_players = NETPLAY_MAX_PLAYERS;
    int local_player = 0;
    int ping_ms = -1;
    NetplayPick picks[NETPLAY_MAX_PLAYERS] = {};
    int stage_kind = 0;
    int delay = 1;
    int rollback_frames = 7;
    int stocks = 4;
    int minutes = 8;

    bool can_start() const {
        if (state != NP_LOBBY_CONNECTED || local_player != 0 || player_count < 2) return false;
        for (int i = 0; i < player_count; ++i)
            if (!picks[i].ready) return false;
        return true;
    }
};

// Rooms receive metadata fields from Sloppi and the same CONFIG suffix as a LAN guest.
std::vector<uint8_t> shared_settings();
std::vector<uint8_t> standard_settings();
bool valid_room_picks(const LobbyView &room);
bool apply_room_config(const LobbyView &room, uint32_t seed, const std::vector<uint8_t> &settings);

class Lobby {
public:
    using Clock = uint64_t (*)(); // Monotonic milliseconds.
    explicit Lobby(Clock clock = nullptr);
    ~Lobby();

    const LobbyView &view() const;
    void host(int port = 7000, int max_players = NETPLAY_MAX_PLAYERS);
    void join(const char *address, int port = 7001);
    void leave();
    void set_pick(int fkind, int costume, bool ready);
    void set_settings(int stage_kind, int delay, int rollback_frames);
    void set_rules(int stocks, int minutes);
    void start();
    void poll();
    void on_match_end(int reason);
    /* Hosted rooms (RMG-K-protocol lobby): a 2-player match goes into the online lockstep CSS (port_netplay_begin_online)
     * instead of straight into the battle, and the lobby leaves when that session ends. */
    void set_online_css(bool on);

private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};

// Shared only by the C entry points and the menu.
Lobby &menu_lobby();

} // namespace netplay
#endif
