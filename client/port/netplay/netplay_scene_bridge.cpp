/**
 * netplay_scene_bridge.cpp - C bridge between decomp's mnnetplay.c and port/netplay/netplay_lobby.cpp.
 */
#include "netplay_scene_bridge.h"
#include "netplay_lobby.h"
#include "sloppi_client.h"

#include <libultraship/bridge/consolevariablebridge.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

extern "C" {
/* decomp/src/sys/netgekko.c */
int32_t syNetGekkoOnlineActive(void);
int32_t syNetGekkoOnlineRanked(void);
void syNetGekkoLeaveOnlineSession(void);
#ifdef SRD_RMGK_CORE
int port_netplay_core_is_rmgk(void); /* rmgk_core_shim.cpp */
#endif
}

extern "C" {
#include "port_log.h"
}

namespace {

constexpr const char *kRecentHostsCVar = "gNetplay.RecentHosts";

std::vector<std::string> sRecentCache;
bool sRecentLoaded = false;
bool sEnteredNetplayScene = false;

// Freeze one WebSocket snapshot per menu frame, including tags and local slot after compaction.
netplay::LobbyView sRoom;
char sRoomCode[16] = {};
const netplay::LobbyView &SceneView() {
    return sRoomCode[0] ? sRoom : netplay::menu_lobby().view();
}

void LoadRecent() {
    if (sRecentLoaded) return;
    sRecentLoaded = true;
    sRecentCache.clear();
    const char *raw = CVarGetString(kRecentHostsCVar, "");
    if (raw == nullptr || *raw == '\0') return;

    const char *p = raw;
    while (*p != '\0' && (int)sRecentCache.size() < PORT_NETPLAY_RECENT_MAX) {
        const char *sep = std::strchr(p, '|');
        std::string item = sep ? std::string(p, (size_t)(sep - p)) : std::string(p);
        if (!item.empty()) {
            if (std::find(sRecentCache.begin(), sRecentCache.end(), item) == sRecentCache.end()) {
                sRecentCache.push_back(std::move(item));
            }
        }
        if (!sep) break;
        p = sep + 1;
    }
}

void SaveRecent() {
    std::string joined;
    for (size_t i = 0; i < sRecentCache.size(); ++i) {
        if (i > 0) joined.push_back('|');
        joined += sRecentCache[i];
    }
    CVarSetString(kRecentHostsCVar, joined.c_str());
    CVarSave();
}

int EnvInt(const char *name, int fallback) {
    const char *v = std::getenv(name);
    return (v != nullptr && *v != '\0') ? std::atoi(v) : fallback;
}

} // namespace

extern "C" {

int port_netplay_scene_get_state(void) {
    if (!sloppi_client_room_view(sRoom, sRoomCode, sizeof(sRoomCode))) sRoomCode[0] = 0;
    return (int)SceneView().state;
}

const char *port_netplay_scene_room_code(void) {
    return sRoomCode;
}

const char *port_netplay_scene_get_status(void) {
    const char *s = netplay::menu_lobby().view().status;
    return s ? s : "";
}

const char *port_netplay_scene_get_failure(void) {
    const char *s = netplay::menu_lobby().view().failure;
    return s ? s : "";
}

const char *port_netplay_scene_get_last_result(void) {
    const char *s = netplay::menu_lobby().view().last_result;
    return s ? s : "";
}

int port_netplay_scene_get_local_player(void) {
    return SceneView().local_player;
}

int port_netplay_scene_get_local_port(void) {
    return (int)netplay::menu_lobby().view().local_port;
}

int port_netplay_scene_get_ping_ms(void) {
    return netplay::menu_lobby().view().ping_ms;
}

int port_netplay_scene_player_count(void) {
    return SceneView().player_count;
}

int port_netplay_scene_max_players(void) {
    return SceneView().max_players;
}

const char *port_netplay_scene_player_tag(int player) {
    const auto &v = SceneView();
    return (player >= 0 && player < v.player_count) ? v.tags[player].c_str() : "";
}

void port_netplay_scene_get_rules(int *stocks, int *minutes) {
    const auto &v = SceneView();
    *stocks = v.stocks;
    *minutes = v.minutes;
}

void port_netplay_scene_get_pick(int player, int *out_fkind, int *out_costume, int *out_ready) {
    const auto &v = SceneView();
    if (player < 0 || player >= v.player_count) player = 0;
    if (out_fkind) *out_fkind = (int)v.picks[player].fkind;
    if (out_costume) *out_costume = (int)v.picks[player].costume;
    if (out_ready) *out_ready = (int)v.picks[player].ready;
}

void port_netplay_scene_get_settings(int *out_stage_kind, int *out_delay, int *out_rollback_frames) {
    const auto &v = SceneView();
    if (out_stage_kind) *out_stage_kind = v.stage_kind;
    if (out_delay) *out_delay = v.delay;
    if (out_rollback_frames) *out_rollback_frames = v.rollback_frames;
}

int port_netplay_scene_can_start(void) {
    return SceneView().can_start() ? 1 : 0;
}

void port_netplay_scene_host(int port, int max_players) {
    auto &lobby = netplay::menu_lobby();
    lobby.host(port, max_players);
    if (port_netplay_menu_auto_mode() == 1 || port_netplay_menu_auto_mode() == 4) lobby.set_rules(4, EnvInt("SSB64_NETPLAY_TEST_MINUTES", 8));
}

void port_netplay_scene_join(const char *addr, int local_port) {
    if (addr == nullptr || *addr == '\0') return;
    netplay::menu_lobby().join(addr, local_port);
}

void port_netplay_scene_leave(void) {
    if (sRoomCode[0]) return sloppi_client_room_leave();
    netplay::menu_lobby().leave();
}

void port_netplay_scene_set_pick(int fkind, int costume, int ready) {
    if (sRoomCode[0]) return sloppi_client_room_pick(fkind, costume, ready);
    netplay::menu_lobby().set_pick(fkind, costume, ready != 0);
}

void port_netplay_scene_set_settings(int stage_kind, int delay, int rollback_frames) {
    if (sRoomCode[0]) return sloppi_client_room_rules(stage_kind, sRoom.stocks, sRoom.minutes);
    netplay::menu_lobby().set_settings(stage_kind, delay, rollback_frames);
}

void port_netplay_scene_set_rules(int stocks, int minutes) {
    if (sRoomCode[0]) return sloppi_client_room_rules(sRoom.stage_kind, stocks, minutes);
    netplay::menu_lobby().set_rules(stocks, minutes);
}

void port_netplay_scene_start(void) {
    if (sRoomCode[0]) return sloppi_client_room_start();
    netplay::menu_lobby().start();
}

void port_netplay_scene_set_online_css(int on) { netplay::menu_lobby().set_online_css(on != 0); }

void port_netplay_scene_get_lan_ips(char *out, int cap) {
    if (out == nullptr || cap <= 0) return;
    out[0] = '\0';

#ifdef _WIN32
    static bool sWsaInit = false;
    if (!sWsaInit) {
        WSADATA wsa = {};
        if (WSAStartup(MAKEWORD(2, 2), &wsa) == 0) sWsaInit = true;
    }
#endif

    std::vector<std::string> ips;
    char host[256] = {};
    if (gethostname(host, sizeof(host) - 1) == 0) {
        addrinfo hints = {};
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_DGRAM;
        addrinfo *res = nullptr;
        if (getaddrinfo(host, nullptr, &hints, &res) == 0 && res != nullptr) {
            for (addrinfo *p = res; p != nullptr && ips.size() < 3; p = p->ai_next) {
                const auto *sin = reinterpret_cast<const sockaddr_in *>(p->ai_addr);
                char ip[INET_ADDRSTRLEN] = {};
                if (inet_ntop(AF_INET, &sin->sin_addr, ip, sizeof(ip)) != nullptr) {
                    std::string s(ip);
                    if (s.rfind("127.", 0) == 0 || s.rfind("169.254.", 0) == 0) continue;
                    if (std::find(ips.begin(), ips.end(), s) == ips.end()) {
                        ips.push_back(std::move(s));
                    }
                }
            }
            freeaddrinfo(res);
        }
    }

    if (ips.empty()) {
        std::snprintf(out, (size_t)cap, "127.0.0.1");
        return;
    }
    std::string joined;
    for (size_t i = 0; i < ips.size(); ++i) {
        if (i > 0) joined += ", ";
        joined += ips[i];
    }
    std::snprintf(out, (size_t)cap, "%s", joined.c_str());
}

int port_netplay_scene_recent_count(void) {
    LoadRecent();
    return (int)sRecentCache.size();
}

const char *port_netplay_scene_recent_get(int index) {
    LoadRecent();
    if (index < 0 || index >= (int)sRecentCache.size()) return "";
    return sRecentCache[(size_t)index].c_str();
}

void port_netplay_scene_recent_add(const char *addr) {
    if (addr == nullptr || *addr == '\0') return;
    LoadRecent();
    std::string s(addr);
    auto it = std::find(sRecentCache.begin(), sRecentCache.end(), s);
    if (it != sRecentCache.end()) sRecentCache.erase(it);
    sRecentCache.insert(sRecentCache.begin(), std::move(s));
    if ((int)sRecentCache.size() > PORT_NETPLAY_RECENT_MAX) {
        sRecentCache.resize(PORT_NETPLAY_RECENT_MAX);
    }
    SaveRecent();
}

void port_netplay_scene_mark_entered(void) {
    sEnteredNetplayScene = true;
}

int port_netplay_scene_should_return_here(void) {
    return sEnteredNetplayScene ? 1 : 0;
}

int port_netplay_menu_auto_mode(void) {
    const char *m = std::getenv("SSB64_NETPLAY_MENU_AUTO");
    if (m == nullptr || *m == '\0') return 0;
    if (std::strcmp(m, "host") == 0) return 1;
    if (std::strcmp(m, "join") == 0) return 2;
    if (std::strcmp(m, "shots") == 0) return 3;
    if (std::strcmp(m, "rmgk-host") == 0) return 4; /* RMG-K lobby page against a loopback lobby */
    if (std::strcmp(m, "rmgk-join") == 0) return 5;
    return 0;
}

int port_netplay_menu_auto_port(int fallback) {
    return EnvInt("SSB64_NETPLAY_PORT", fallback);
}

const char *port_netplay_menu_auto_peer(void) {
    const char *p = std::getenv("SSB64_NETPLAY_LOBBY_PEER");
    return (p != nullptr && *p != '\0') ? p : "127.0.0.1:7000";
}

int port_netplay_menu_auto_fighter(int fallback) {
    return EnvInt("SSB64_NETPLAY_FIGHTER", fallback);
}

int port_netplay_menu_auto_matches(void) {
    return EnvInt("SSB64_NETPLAY_LOBBY_MATCHES", 1);
}

int port_netplay_menu_auto_players(void) {
    return std::clamp(EnvInt("SSB64_LOBBY_AUTO_PLAYERS", 2), 2, NETPLAY_MAX_PLAYERS);
}

/* The online lockstep session of decomp/src/sys/netgekko.c. */
int port_netplay_online_css(int *ranked) {
    const int up = syNetGekkoOnlineActive() != 0;
    if (ranked != nullptr) *ranked = (up && syNetGekkoOnlineRanked() != 0) ? 1 : 0;
    return up ? 1 : 0;
}

int port_netplay_online_flow(void) {
#ifdef SRD_RMGK_CORE
    return port_netplay_core_is_rmgk() != 0 ? 1 : 0;
#else
    return 0;
#endif
}

void port_netplay_online_leave(void) {
    syNetGekkoLeaveOnlineSession(); /* the other player's session sees the disconnect and returns to the hub too */
}

} // extern "C"
