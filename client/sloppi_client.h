/**
 * sloppi_client.h - Sloppi online service client (auth, presence, Quick Play,
 * Friend Code Direct, result reporting, leaderboard, tournaments, opt-in uploads).
 */
#ifndef PORT_NETPLAY_SLOPPI_CLIENT_H
#define PORT_NETPLAY_SLOPPI_CLIENT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum SloppiClientState {
    SLOPPI_CLI_SIGNED_OUT = 0,
    SLOPPI_CLI_AUTH_BUSY = 1,
    SLOPPI_CLI_ONLINE = 2,
    SLOPPI_CLI_QUEUED = 3,
    SLOPPI_CLI_DIRECT_WAIT = 4,
    SLOPPI_CLI_CONNECTING_UDP = 5,
    SLOPPI_CLI_IN_MATCH = 6,
    SLOPPI_CLI_ERROR = 7,
    SLOPPI_CLI_ROOM_WAIT = 8
};

/* Lifecycle (called from netplay_lobby_poll / netplay_gekko) */
void sloppi_client_init(void);
void sloppi_client_shutdown(void);
void sloppi_client_poll(void);

/* Snapshot getters (thread-safe, return pointers valid until next poll) */
int         sloppi_client_state(void);
int         sloppi_client_is_signed_in(void);
const char *sloppi_client_friend_code(void);
const char *sloppi_client_status_text(void);
const char *sloppi_client_opponent_code(void);
const char *sloppi_client_server_url(void);
int         sloppi_client_online_count(void);
int         sloppi_client_rating(void);
int         sloppi_client_wins(void);
int         sloppi_client_losses(void);
int         sloppi_client_opt_in_replays(void);
int         sloppi_client_opt_in_debug(void);
int         sloppi_client_is_relayed(void);
/*
 * The ping measured before a match, while connecting. 0 nothing to show; 1 the question about a slow connection is open
 * (seconds_left to answer); 2 this player said yes and the other hasn't yet; 3 slow, and nobody is asked: show it.
 */
int         sloppi_client_slow_connection(int *ms, int *seconds_left);
void        sloppi_client_slow_answer(int yes);
int         sloppi_client_active_match(void);

/* Auth & privacy actions */
void sloppi_client_register(const char *tag, const char *password);
void sloppi_client_login(const char *friend_code, const char *password);
void sloppi_client_logout(void);
/* Sign the game in with a code the player approves on the website (<server>/pair). */
enum { SLOPPI_PAIR_NONE, SLOPPI_PAIR_REQUESTING, SLOPPI_PAIR_WAITING, SLOPPI_PAIR_DONE, SLOPPI_PAIR_EXPIRED,
       SLOPPI_PAIR_FAILED };
void sloppi_client_pair_start(void);
int  sloppi_client_pair_state(void);
/* Copies the code (ABC-DEF) and the address; returns seconds left while waiting. */
int  sloppi_client_pair_get(char *code_out, int code_cap, char *url_out, int url_cap);
void sloppi_client_pair_cancel(void);
/* Uploads: debug 0 is replays, 1 is debug logs. Off counts at once; on counts when the server has confirmed it. */
const char *sloppi_client_upload_text(int debug);  /* what the switch says; call it each time the switch is drawn */
int         sloppi_client_press_upload(int debug); /* the player presses the switch as it was drawn last; 0 if that decided nothing */
void        sloppi_client_hide_uploads(void);      /* the switches are not on the screen any more */
/* "Let others watch my matches": the server keeps it. Call watch_text each time the row is drawn; press changes what it showed. */
const char *sloppi_client_watch_text(void); /* ON, OFF, SENDING, CHECKING, SIGN IN, or NOT YET (a server without the setting) */
const char *sloppi_client_watch_help(void); /* the line that goes with it */
int         sloppi_client_press_watch(void); /* 0 if the press changed nothing */

/* Matchmaking & direct connect */
void sloppi_client_queue_join(int ranked, int stage_id, int fkind, int costume);
/* Returns 1 for Quick Play. The server stage is -1 until paired. */
int  sloppi_client_quick_play_info(int *ranked, int *stage_id);
void sloppi_client_queue_leave(void);
void sloppi_client_direct_connect(const char *friend_code, int fkind, int costume, int stage_kind);
void sloppi_client_cancel(void);

/* Friend Code rooms */
void sloppi_client_room_host(int capacity);
void sloppi_client_room_join(const char *code);
void sloppi_client_room_leave(void);
void sloppi_client_room_pick(int fkind, int costume, int ready);
void sloppi_client_room_rules(int stage, int stocks, int minutes);
void sloppi_client_room_start(void);
/* Quick Play lobby: 0 = not in one, 1 = Ranked, 2 = Unranked (each player picks a stage). */
int  sloppi_client_room_quick_mode(void);
int  sloppi_client_room_my_stage(void);
void sloppi_client_room_set_stage(int stage_kind);

/* Leaderboard */
void sloppi_client_fetch_leaderboard(const char *mode);
/* Regional ladders: region 0 Global, 1 US, 2 AU. */
void sloppi_client_fetch_leaderboard_region(int region);
int  sloppi_client_region(void);
/* ONLINE NOW: everyone online and what they are doing.
 * presence_request asks the server once (call every few seconds while the page is open); the getters read the last
 * answer. */
enum { SLOPPI_PRESENCE_IDLE = 0, SLOPPI_PRESENCE_QUEUE, SLOPPI_PRESENCE_LOBBY, SLOPPI_PRESENCE_PLAYING };
void sloppi_client_presence_request(void);
int  sloppi_client_presence_counts(int *online, int *searching, int *playing); /* 0 until the first answer */
int  sloppi_client_presence_count(void);
int  sloppi_client_presence_get(int idx, char *code_out, int code_cap, char *opp_out, int opp_cap,
                                int *state, int *ranked, int *region, int *is_me);          /* the player's Quick Play region, saved in the auth config */
void sloppi_client_set_region(int region);
int  sloppi_client_leaderboard_count(void);
/* Each player's most-played fighter (fkind), or -1 when they have no reported matches. */
int  sloppi_client_leaderboard_main(int idx);
int  sloppi_client_leaderboard_get(int idx, char *code_out, int code_cap,
                                   int *rating_out, int *wins_out, int *losses_out);

/* Tournaments */
void sloppi_client_fetch_tournaments(void);
int  sloppi_client_tournament_count(void);
int  sloppi_client_tournament_get(int idx, char *id_out, int id_cap,
                                  char *name_out, int name_cap,
                                  char *status_out, int status_cap,
                                  int *players_out, int *max_out);
void sloppi_client_join_tournament(const char *tournament_id);

/* start.gg account link. Only the phone and server participate in OAuth. */
void        sloppi_client_startgg_link_start(void);
int         sloppi_client_startgg_link_state(void); /* 0 unlinked, 1 pending, 2 linked */
const char *sloppi_client_startgg_link_code(void);
const char *sloppi_client_startgg_link_url(void);
const char *sloppi_client_startgg_gamer_tag(void);
void        sloppi_client_startgg_unlink(void);

/* start.gg sets. Scores are always [me, opponent]. */
void sloppi_client_fetch_my_sets(void);
int  sloppi_client_refresh_x_down(void); /* PC gamepad X, absent from the N64 button mask */
int  sloppi_client_my_set_count(void);
int  sloppi_client_my_set_get(int idx, char *id_out, int id_cap, char *event_out, int event_cap,
                              char *round_out, int round_cap, char *opponent_out, int opponent_cap,
                              int *online_out, int *best_of_out, int *me_out, int *opponent_score_out,
                              char *status_out, int status_cap);
void sloppi_client_set_join(const char *set_id);
void sloppi_client_set_mode(int friendly);
int  sloppi_client_set_friendly(void);
int  sloppi_client_set_opponent_friendly(void); /* -1 until known */
void sloppi_client_set_ready(const char *set_id, int game_number, int fkind, int costume, int stage_kind);
void sloppi_client_set_cancel(void);
const char *sloppi_client_set_id(void);
const char *sloppi_client_set_event_name(void);
const char *sloppi_client_set_round_text(void);
const char *sloppi_client_set_opponent_tag(void);
int         sloppi_client_set_game_number(void);
int         sloppi_client_set_best_of(void);
void        sloppi_client_set_score(int *me_out, int *opponent_out);
int         sloppi_client_set_stage_picker(void); /* 0 none, 1 me, 2 opponent */
int         sloppi_client_set_stage_count(void);
int         sloppi_client_set_stage_kind(int idx); /* -1 for no pick */
const char *sloppi_client_set_status(void);
int         sloppi_client_set_reported(void);

/* Match completion & opt-in uploads */
// The battle of an online match begins. What may be uploaded of the match is decided here (sloppi_consent.h).
void sloppi_client_on_match_start(void);
void sloppi_client_on_match_end(int reason, uint32_t final_tick, uint32_t final_full_hash,
                                int player_count, const int32_t *stocks, const int32_t *damage, uint32_t desyncs);
/* The online lockstep session ended (a player left the CSS/stage select): back to online, no result submitted. */
void sloppi_client_online_ended(void);

/* Spectating (server/sloppi/sloppi_server/spectate.py).
 * Players: each battle of a live Sloppi match uploads its confirmed inputs (netplay_gekko.cpp). Viewers: ask for a
 * match from ONLINE NOW; the battle starts on the first upload (its CONFIG) and plays the inputs from tick 0. */
enum { SLOPPI_SPECTATE_NONE = 0, SLOPPI_SPECTATE_JOINING, SLOPPI_SPECTATE_BUFFERING, SLOPPI_SPECTATE_WATCHING };
int  sloppi_client_presence_match_id(int idx, char *out, int cap); /* 1 when that player is in a live match */
/* 1 while in a match or on the way to one, between two games against the same player, or in a room: nothing is watched then. */
int  sloppi_client_playing(void);
void sloppi_client_spectate_request(const char *match_id);
void sloppi_client_spectate_leave(void);
int  sloppi_client_spectate_state(void);
/* players, battle start: 1 = upload this battle. game is the online session's game index (0 = the match itself; an
 * online-CSS rematch streams as <match>.g<game + 1>, opened with spectate_next). end_game closes a rematch's stream. */
int  sloppi_client_spectate_begin_game(int game);
void sloppi_client_spectate_end_game(void);
void sloppi_client_spectate_upload(uint32_t from_tick, const uint8_t *data, uint32_t len, const char *settings_hash);
/* viewers, game thread: 1 = this tick's inputs are in out, 0 = wait, -1 = the match is over (or gone) */
int  sloppi_client_spectate_inputs(uint32_t tick, uint32_t *out, int players);
void sloppi_client_spectate_finished(void); /* the viewer's battle ended */
/* viewer fast-forward: extra ticks to run now (behind the stream delay), and a received tick's inputs (1 = there) */
int  sloppi_client_spectate_catchup(uint32_t tick);
int  sloppi_client_spectate_peek(uint32_t tick, uint32_t *out, int players);

#ifdef __cplusplus
}
namespace netplay { struct LobbyView; }
bool sloppi_client_room_view(netplay::LobbyView &view, char *code, int cap);
#endif

#endif /* PORT_NETPLAY_SLOPPI_CLIENT_H */
