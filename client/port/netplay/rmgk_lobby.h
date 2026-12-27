/**
 * rmgk_lobby.h - client for an RMG-K rollback lobby (WebSocket JSON), shown as the "RMG-K LOBBY (UNOFFICIAL)" netplay menu entry.
 * Lists rooms, hosts a room, joins a room. Sloppi matchmaking (sloppi_client) is separate and unchanged.
 *
 * The lobby address has no default: set SSB64_RMGK_LOBBY_URL or the gRmgk.LobbyUrl CVar (ws://host:port/ws).
 * On MATCH_BEGIN the menu takes the match (rmgk_lobby_take_match) and runs it through our own netplay lobby: slot 1
 * hosts on its game UDP port, the others join the endpoint the lobby's UDP anchor saw. MATCH_CONNECTED and
 * MATCH_FINISHED report back. Only rooms tagged "Smash Remix (Sloppi64)" are listed.
 */
#ifndef PORT_NETPLAY_RMGK_LOBBY_H
#define PORT_NETPLAY_RMGK_LOBBY_H

#ifdef __cplusplus
extern "C" {
#endif

enum RmgkLobbyState {
    RMGK_LOBBY_OFF = 0,
    RMGK_LOBBY_NO_ADDRESS = 1,
    RMGK_LOBBY_CONNECTING = 2,
    RMGK_LOBBY_ONLINE = 3,
    RMGK_LOBBY_ROOM_BUSY = 4, /* ROOM_CREATE or ROOM_JOIN sent, no answer yet */
    RMGK_LOBBY_IN_ROOM = 5,
    RMGK_LOBBY_MATCH = 6,     /* MATCH_BEGIN received */
    RMGK_LOBBY_ERROR = 7
};

void rmgk_lobby_connect(void);
void rmgk_lobby_disconnect(void);

int         rmgk_lobby_state(void);
const char *rmgk_lobby_status_text(void); /* valid until the next call */
const char *rmgk_lobby_address(void);     /* "" when unset; valid until the next call */

int  rmgk_lobby_room_count(void);
int  rmgk_lobby_room_get(int idx, char *name_out, int name_cap, int *players_out, int *max_out, int *waiting_out,
                         int *locked_out);
void rmgk_lobby_host(void);
void rmgk_lobby_join(int idx);
void rmgk_lobby_leave(void);
void rmgk_lobby_start(void);

int rmgk_lobby_is_host(void);
/* The room we are in: name, max players, password (1/0). Returns 1 when in a room. */
int rmgk_lobby_room_current(char *name, int cap, int *max_players, int *has_password);
int rmgk_lobby_seat_count(void);
int rmgk_lobby_seat_get(int idx, char *name_out, int name_cap, int *slot_out);

/* Match handoff. take_match returns 1 once per MATCH_BEGIN; peer_out is the host's "ip:port" (unused by the host). */
int  rmgk_lobby_take_match(int *is_host, char *peer_out, int peer_cap, int *local_port, int *players);
void rmgk_lobby_match_connected(void);
int  rmgk_lobby_online_css(void); /* 1: a 2-player match goes into the online CSS (the default) */
void rmgk_lobby_match_finished(void);
/* The match never started: the room shows why until the next one begins. */
void rmgk_lobby_match_failed(const char *why);

/* The online list (everyone but us), invites and host controls. user_get's state is the lobby's: idle,
 * browsing, hosting, in_room, searching, playing, spectating, away; sloppi_out is 1 for Sloppi64 players, the only
 * ones we can invite. An invite from inside our room asks them into it; otherwise accepting makes a private room. */
int  rmgk_lobby_user_count(void);
int  rmgk_lobby_user_get(int idx, char *name_out, int name_cap, char *state_out, int state_cap, int *sloppi_out);
void rmgk_lobby_invite(int idx);
void rmgk_lobby_invite_cancel(void);
/* 1 while an invite waits for our answer; room_out is the room's name for an invite into a room, else "". */
int  rmgk_lobby_incoming(char *from_out, int from_cap, char *room_out, int room_cap);
void rmgk_lobby_respond(int accept);
void rmgk_lobby_kick(int seat_idx);
/* Autotest: SSB64_RMGK_AUTO_INVITE=1 makes the menu autotest host invite and the joiner accept, not join from the list. */
int  rmgk_lobby_auto_invite(void);

#ifdef __cplusplus
}
#endif

#endif /* PORT_NETPLAY_RMGK_LOBBY_H */
