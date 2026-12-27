/**
 * netplay_lobby_auto.cpp - test driver for the netplay lobby: with SSB64_NETPLAY_LOBBY_AUTO=host|join the game drives
 * its own lobby like a player would (host or join, pick, ready, start, rematch), so 2-4 instances can play matches
 * from the menu with nobody clicking. Off (no effect) unless the env var is set.
 *   SSB64_NETPLAY_LOBBY_PEER=ip:port (join), SSB64_NETPLAY_PORT, SSB64_NETPLAY_FIGHTER,
 *   SSB64_LOBBY_AUTO_PLAYERS=2..4 (host waits for this many players, default 2).
 *   SSB64_NETPLAY_LOBBY_MATCHES=N (host starts N matches; default 1), SSB64_NETPLAY_TEST_MINUTES=M (match time limit).
 */
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "netplay_lobby.h"

extern "C" {
#include "port_log.h"
}

namespace {
int EnvInt(const char *name, int fallback) {
    const char *v = std::getenv(name);
    return (v != nullptr && *v != '\0') ? std::atoi(v) : fallback;
}
int sFrame = 0;
int sStarted = 0;
bool sConnectedOnce = false;
bool sInMatch = false;
int sWaitAfterMatch = 0;
} // namespace

extern "C" void port_netplay_lobby_autotest(void) {
    const char *mode = std::getenv("SSB64_NETPLAY_LOBBY_AUTO");
    if (mode == nullptr || *mode == '\0' || std::getenv("SSB64_NETPLAY_GEKKO") != nullptr) return;
    const bool host = (std::strcmp(mode, "host") == 0);
    const int players = EnvInt("SSB64_LOBBY_AUTO_PLAYERS", 2);
    netplay::Lobby &lobby = netplay::menu_lobby();
    const netplay::LobbyView &v = lobby.view();
    sFrame++;
    if (sFrame == 240) { /* let the title screen come up first: the match starts from a menu scene */
        if (host) {
            lobby.host(EnvInt("SSB64_NETPLAY_PORT", 7000), players);
            lobby.set_rules(4, EnvInt("SSB64_NETPLAY_TEST_MINUTES", 8));
        } else {
            const char *peer = std::getenv("SSB64_NETPLAY_LOBBY_PEER");
            lobby.join(peer ? peer : "127.0.0.1:7000", EnvInt("SSB64_NETPLAY_PORT", 7001));
        }
        port_log("SSB64 LobbyAuto: %s\n", host ? "hosting" : "joining");
        return;
    }
    if (host && v.state == NP_LOBBY_IDLE && sFrame > 240 && sStarted > 0 && sStarted < EnvInt("SSB64_NETPLAY_LOBBY_MATCHES", 1)) {
        /* the guest was gone after a match and the lobby has closed: press HOST again */
        sInMatch = false;
        lobby.host(EnvInt("SSB64_NETPLAY_PORT", 7000), players);
        lobby.set_rules(4, EnvInt("SSB64_NETPLAY_TEST_MINUTES", 8));
        port_log("SSB64 LobbyAuto: hosting again\n");
        return;
    }
    if (v.state == NP_LOBBY_IN_MATCH && !sInMatch) {
        sInMatch = true;
        ++sStarted;
    }
    if (sFrame < 240 || v.state != NP_LOBBY_CONNECTED) {
        if (v.state != NP_LOBBY_CONNECTED) sWaitAfterMatch = 0;
        return;
    }
    if (sInMatch) {
        sInMatch = false;
        port_log("SSB64 LobbyAuto: returned with %d players after match %d\n", v.player_count, sStarted);
    }
    if (!sConnectedOnce) {
        sConnectedOnce = true;
        if (host) lobby.set_settings(v.stage_kind, EnvInt("SSB64_NETPLAY_DELAY", v.delay),
                                     EnvInt("SSB64_NETPLAY_ROLLBACK", v.rollback_frames));
        port_log("SSB64 LobbyAuto: connected (ping %d ms)\n", v.ping_ms);
    }
    const int me = v.local_player;
    if (!v.picks[me].ready) {
        lobby.set_pick(EnvInt("SSB64_NETPLAY_FIGHTER", me), EnvInt("SSB64_NETPLAY_COSTUME", 0), true);
        return;
    }
    if (host && v.player_count == players && v.can_start() && sStarted < EnvInt("SSB64_NETPLAY_LOBBY_MATCHES", 1)) {
        if (++sWaitAfterMatch < 120) return; /* a couple of seconds in the menu between matches */
        sWaitAfterMatch = 0;
        lobby.start();
        if (v.state == NP_LOBBY_STARTING)
            port_log("SSB64 LobbyAuto: starting match %d (%d players)\n", sStarted + 1, players);
    }
}
