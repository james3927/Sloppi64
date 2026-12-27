/**
 * netplay_scene_bridge.h - plain C bridge between the in-game Netplay menu scene
 * (decomp/src/mn/mncommon/mnnetplay.c) and the C++ lobby (port/netplay/netplay_lobby.h),
 * plus LAN IPv4 discovery, recent-hosts CVar persistence, and optional menu autotest hooks.
 */
#ifndef PORT_NETPLAY_SCENE_BRIDGE_H
#define PORT_NETPLAY_SCENE_BRIDGE_H

#include <stdint.h>

/* Single brand constant for all user-facing online UI labels (change in one place if renamed). */
#define SLOPPI_BRAND_NAME  "Sloppi"
#define SLOPPI_BRAND_UPPER "SLOPPI"

#ifdef __cplusplus
extern "C" {
#endif

/* Mirrors enum NetplayLobbyState in netplay_lobby.h */
enum PortNetplaySceneState {
    PORT_NP_STATE_IDLE = 0,
    PORT_NP_STATE_HOSTING = 1,
    PORT_NP_STATE_JOINING = 2,
    PORT_NP_STATE_CONNECTED = 3,
    PORT_NP_STATE_STARTING = 4,
    PORT_NP_STATE_IN_MATCH = 5,
    PORT_NP_STATE_POST_MATCH = 6,
    PORT_NP_STATE_ERROR = 7
};

/* Lobby view getters */
int         port_netplay_scene_get_state(void);
const char *port_netplay_scene_room_code(void); /* empty outside Friend Code */
const char *port_netplay_scene_get_status(void);
const char *port_netplay_scene_get_failure(void); /* why the session can't work out, "" while nothing is wrong */
const char *port_netplay_scene_get_last_result(void);
int         port_netplay_scene_get_local_player(void);
int         port_netplay_scene_get_local_port(void);
int         port_netplay_scene_get_ping_ms(void);
int         port_netplay_scene_player_count(void);
int         port_netplay_scene_max_players(void);
const char *port_netplay_scene_player_tag(int player);
void        port_netplay_scene_get_rules(int *stocks, int *minutes);
void        port_netplay_scene_get_pick(int player, int *out_fkind, int *out_costume, int *out_ready);
void        port_netplay_scene_get_settings(int *out_stage_kind, int *out_delay, int *out_rollback_frames);
int         port_netplay_scene_can_start(void);

/* Lobby actions */
void        port_netplay_scene_host(int port, int max_players);
void        port_netplay_scene_join(const char *addr, int local_port);
void        port_netplay_scene_leave(void);
void        port_netplay_scene_set_pick(int fkind, int costume, int ready);
void        port_netplay_scene_set_settings(int stage_kind, int delay, int rollback_frames);
void        port_netplay_scene_set_rules(int stocks, int minutes);
void        port_netplay_scene_start(void);
/* Hosted rooms: a 2-player match goes into the online lockstep CSS (netplay::Lobby::set_online_css). */
void        port_netplay_scene_set_online_css(int on);

/* Fighter / costume / stage providers (defined in netplay_gekko.cpp) */
int         port_netplay_fighter_count(void);
const char *port_netplay_fighter_name(int i);
int         port_netplay_fighter_kind(int i);
int         port_netplay_costume_count(int fkind);
int         port_netplay_stage_count(void);
const char *port_netplay_stage_name(int i);
int         port_netplay_stage_kind(int i);

/* LAN IPv4 addresses formatted as comma-separated string (e.g. "192.168.1.42"). */
void        port_netplay_scene_get_lan_ips(char *out, int cap);

/* Recent hosts persisted in CVar gNetplay.RecentHosts (max 5). */
#define PORT_NETPLAY_RECENT_MAX 5
int         port_netplay_scene_recent_count(void);
const char *port_netplay_scene_recent_get(int index);
void        port_netplay_scene_recent_add(const char *addr);

/* Return-to-Netplay tracking: returns 1 if the user entered nSCKindNetplay. */
void        port_netplay_scene_mark_entered(void);
int         port_netplay_scene_should_return_here(void);

/* Optional env-driven menu autotest (SSB64_NETPLAY_MENU_AUTO=host|join|shots). Off unless set. */
int         port_netplay_menu_auto_mode(void); /* 0=off, 1=host, 2=join, 3=shots, 4=rmgk-host, 5=rmgk-join */
int         port_netplay_menu_auto_port(int fallback);
const char *port_netplay_menu_auto_peer(void);
int         port_netplay_menu_auto_fighter(int fallback);
int         port_netplay_menu_auto_matches(void);
int         port_netplay_menu_auto_players(void);

/* Online character select (CSS).
 * port_netplay_online_css: nonzero while a lockstep online session is up (connected through the CSS, stage select,
 * battle and results); sets *ranked (may be NULL) to 1 for a Ranked match. port_netplay_online_leave: ends the
 * session for both players; the menu then returns to the Sloppi hub. */
int         port_netplay_online_css(int *ranked);
void        port_netplay_online_leave(void);
/* 1 when a two-player Quick Play or Friend Code match will go to the online CSS (an SRD_RMGK_CORE build with
 * SSB64_NET_CORE=rmgk), so the menus can drop the pre-match picks; 0 otherwise. Always defined. */
int         port_netplay_online_flow(void);

#ifdef __cplusplus
}
#endif

#endif /* PORT_NETPLAY_SCENE_BRIDGE_H */
