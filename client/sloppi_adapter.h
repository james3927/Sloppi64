/**
 * sloppi_adapter.h - Custom GekkoNetAdapter over a single hole-punched UDP socket
 * with automatic fallback to the Sloppi UDP relay (:7400) for symmetric NAT / CGNAT.
 */
#ifndef PORT_NETPLAY_SLOPPI_ADAPTER_H
#define PORT_NETPLAY_SLOPPI_ADAPTER_H

#include <stdint.h>

#ifdef SRD_NETPLAY
#include <gekkonet.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

enum SloppiTransportState {
    SLOPPI_TRANS_IDLE = 0,
    SLOPPI_TRANS_RENDEZVOUS = 1,
    SLOPPI_TRANS_PUNCHING = 2,
    SLOPPI_TRANS_CONNECTED_DIRECT = 3,
    SLOPPI_TRANS_CONNECTED_RELAY = 4,
    SLOPPI_TRANS_FAILED = 5
};

/**
 * Begins UDP rendezvous with the Sloppi server (udp_host:udp_port), performs simultaneous
 * UDP hole punching for up to 2.0 seconds, and automatically falls back to server relay
 * if direct P2P cannot be established (or if SSB64_SLOPPI_FORCE_RELAY=1).
 * Returns 1 if started, 0 on socket/DNS error.
 */
int  sloppi_adapter_begin(const char *udp_host, uint16_t udp_port, uint64_t session_token, int local_slot);
int  sloppi_adapter_begin_room(const char *udp_host, uint16_t udp_port, uint64_t session_token,
                               int local_slot, int player_count, uint64_t slot_key);
/** The secret shared with each other player of a room, by slot; 0 where there is none. Right after begin_room. */
void sloppi_adapter_peer_keys(const uint64_t *keys, int count);
const char *sloppi_adapter_address(int slot);

/** Pumps rendezvous / hole-punch packets (call every frame while connecting). */
void sloppi_adapter_poll(void);

/** Current transport state (enum SloppiTransportState). */
int  sloppi_adapter_state(void);

/** 1 when connected (direct or relay) and ready to hand to GekkoNet. */
int  sloppi_adapter_is_ready(void);

/** 1 if any peer uses relay fallback, 0 if all direct. */
int  sloppi_adapter_is_relayed(void);

/**
 * Between ready and the match: measures the ping and, with ask, puts the question about a slow connection
 * (port/netplay/sloppi_ping.h), on a thread of its own. Stop it before GekkoNet gets the socket; closing stops it too.
 */
void sloppi_adapter_check_start(int ask);
void sloppi_adapter_check_stop(void);
/** 0 when no check runs. *state is a sloppi::ping::State, *ms -1 while unknown. */
int  sloppi_adapter_check(int *state, int *ms, int *seconds_left);
void sloppi_adapter_check_answer(int yes);

/** Closes the UDP socket and resets transport state. */
void sloppi_adapter_close(void);

#ifdef SRD_NETPLAY
/** Returns the GekkoNetAdapter* backed by the active hole-punched / relayed socket. */
GekkoNetAdapter *sloppi_adapter_get(void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* PORT_NETPLAY_SLOPPI_ADAPTER_H */
