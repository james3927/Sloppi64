/* Sloppi64 (GPL-3): force-included into every RMG-K GekkoNet fork and rmgk_gekko translation unit.
 *
 * The fork keeps upstream GekkoNet's names (the gekko_* C API, namespace Gekko, the Gekko* types and zpp), and
 * the legacy netplay path links upstream GekkoNet 14cbd83 into the same exe. Renaming every one of them here gives
 * the fork its own linker symbols without editing a vendored file, and leaves the legacy objects untouched.
 * test_rmgk_core_shim.py checks this list still covers every such name in the vendored sources. */
#ifndef SRD_RMGK_RENAME_H
#define SRD_RMGK_RENAME_H

#define Gekko SrdRmgk_Gekko
#define GekkoAdvance SrdRmgk_GekkoAdvance
#define GekkoAdvanceEvent SrdRmgk_GekkoAdvanceEvent
#define GekkoConfig SrdRmgk_GekkoConfig
#define GekkoConnected SrdRmgk_GekkoConnected
#define GekkoDesyncDetected SrdRmgk_GekkoDesyncDetected
#define GekkoDesynced SrdRmgk_GekkoDesynced
#define GekkoDisconnected SrdRmgk_GekkoDisconnected
#define GekkoEmptyGameEvent SrdRmgk_GekkoEmptyGameEvent
#define GekkoEmptySessionEvent SrdRmgk_GekkoEmptySessionEvent
#define GekkoEventData SrdRmgk_GekkoEventData
#define GekkoGameEvent SrdRmgk_GekkoGameEvent
#define GekkoGameEventType SrdRmgk_GekkoGameEventType
#define GekkoGameSession SrdRmgk_GekkoGameSession
#define GekkoInputObserver SrdRmgk_GekkoInputObserver
#define GekkoInputPredictor SrdRmgk_GekkoInputPredictor
#define GekkoInputWait SrdRmgk_GekkoInputWait
#define GekkoLoad SrdRmgk_GekkoLoad
#define GekkoLoadEvent SrdRmgk_GekkoLoadEvent
#define GekkoLocalPlayer SrdRmgk_GekkoLocalPlayer
#define GekkoNetAdapter SrdRmgk_GekkoNetAdapter
#define GekkoNetAddress SrdRmgk_GekkoNetAddress
#define GekkoNetResult SrdRmgk_GekkoNetResult
#define GekkoNetworkStats SrdRmgk_GekkoNetworkStats
#define GekkoPacingMode SrdRmgk_GekkoPacingMode
#define GekkoPeerStats SrdRmgk_GekkoPeerStats
#define GekkoPlayerConnected SrdRmgk_GekkoPlayerConnected
#define GekkoPlayerDisconnected SrdRmgk_GekkoPlayerDisconnected
#define GekkoPlayerSyncing SrdRmgk_GekkoPlayerSyncing
#define GekkoPlayerType SrdRmgk_GekkoPlayerType
#define GekkoRemotePlayer SrdRmgk_GekkoRemotePlayer
#define GekkoSave SrdRmgk_GekkoSave
#define GekkoSaveEvent SrdRmgk_GekkoSaveEvent
#define GekkoSession SrdRmgk_GekkoSession
#define GekkoSessionData SrdRmgk_GekkoSessionData
#define GekkoSessionEvent SrdRmgk_GekkoSessionEvent
#define GekkoSessionEventType SrdRmgk_GekkoSessionEventType
#define GekkoSessionStarted SrdRmgk_GekkoSessionStarted
#define GekkoSessionType SrdRmgk_GekkoSessionType
#define GekkoSpectateSession SrdRmgk_GekkoSpectateSession
#define GekkoSpectator SrdRmgk_GekkoSpectator
#define GekkoSpectatorPaused SrdRmgk_GekkoSpectatorPaused
#define GekkoSpectatorUnpaused SrdRmgk_GekkoSpectatorUnpaused
#define GekkoStressSession SrdRmgk_GekkoStressSession
#define GekkoSyncing SrdRmgk_GekkoSyncing
#define gekko_add_actor SrdRmgk_gekko_add_actor
#define gekko_add_local_input SrdRmgk_gekko_add_local_input
#define gekko_confirmed_frame SrdRmgk_gekko_confirmed_frame
#define gekko_create SrdRmgk_gekko_create
#define gekko_current_frame SrdRmgk_gekko_current_frame
#define gekko_default_adapter SrdRmgk_gekko_default_adapter
#define gekko_default_adapter_destroy SrdRmgk_gekko_default_adapter_destroy
#define gekko_default_udp SrdRmgk_gekko_default_udp
#define gekko_destroy SrdRmgk_gekko_destroy
#define gekko_disconnect_player SrdRmgk_gekko_disconnect_player
#define gekko_frames_ahead SrdRmgk_gekko_frames_ahead
#define gekko_game_event_name SrdRmgk_gekko_game_event_name
#define gekko_net_adapter_set SrdRmgk_gekko_net_adapter_set
#define gekko_network_poll SrdRmgk_gekko_network_poll
#define gekko_network_stats SrdRmgk_gekko_network_stats
#define gekko_peer_stats SrdRmgk_gekko_peer_stats
#define gekko_pending_rollback SrdRmgk_gekko_pending_rollback
#define gekko_session_event_name SrdRmgk_gekko_session_event_name
#define gekko_session_events SrdRmgk_gekko_session_events
#define gekko_set_advance_limit SrdRmgk_gekko_set_advance_limit
#define gekko_set_disconnect_timeout SrdRmgk_gekko_set_disconnect_timeout
#define gekko_set_input_predictor SrdRmgk_gekko_set_input_predictor
#define gekko_set_local_delay SrdRmgk_gekko_set_local_delay
#define gekko_set_prediction_window SrdRmgk_gekko_set_prediction_window
#define gekko_set_runahead SrdRmgk_gekko_set_runahead
#define gekko_start SrdRmgk_gekko_start
#define gekko_update_session SrdRmgk_gekko_update_session
#define gekko_update_session_with_input_wait SrdRmgk_gekko_update_session_with_input_wait
#define zpp SrdRmgk_zpp

/* rmgk_gekko.cpp and rmgk_core_shim.cpp (the srd_rmgk_core library, SRD_RMGK_CORE_LIB): eight of the core's
 * session calls go to the shim, which keeps the session pointer (netgekko.c's hold reads its frames), the local handle
 * and its current delay (the delay-0 hold), sets its own disconnect timeout, and around each update fills in the
 * checksums peers compare and reads the session events (desyncs, disconnects), then calls the fork's own function. The fork
 * library itself (SrdGekkoNetRmgk) keeps the names above. */
#if defined(SRD_RMGK_CORE_LIB)
#undef gekko_create
#define gekko_create SrdRmgkShim_gekko_create
#undef gekko_destroy
#define gekko_destroy SrdRmgkShim_gekko_destroy
#undef gekko_add_actor
#define gekko_add_actor SrdRmgkShim_gekko_add_actor
#undef gekko_set_local_delay
#define gekko_set_local_delay SrdRmgkShim_gekko_set_local_delay
#undef gekko_set_disconnect_timeout
#define gekko_set_disconnect_timeout SrdRmgkShim_gekko_set_disconnect_timeout
#undef gekko_network_poll
#define gekko_network_poll SrdRmgkShim_gekko_network_poll
#undef gekko_update_session
#define gekko_update_session SrdRmgkShim_gekko_update_session
#undef gekko_update_session_with_input_wait
#define gekko_update_session_with_input_wait SrdRmgkShim_gekko_update_session_with_input_wait
#endif

#endif
