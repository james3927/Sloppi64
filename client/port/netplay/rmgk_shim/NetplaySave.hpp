/* Sloppi64 (GPL-3) shim for RMG-K's RMG-Core header of the same name (port/netplay/rmgk_core_shim.cpp).
 * Declares only what rmgk_gekko.cpp uses; the definitions map onto Sloppi or are logged stubs. */
#ifndef SRD_RMGK_SHIM_NETPLAYSAVE_HPP
#define SRD_RMGK_SHIM_NETPLAYSAVE_HPP
#include "RmgkShimCommon.hpp"

/* RMG-K's in-match save-data tracking (EEPROM/SRAM). Sloppi starts its sessions at GO with no save data: stubs. */
void CoreNetplaySaveTrackReset(void);
void CoreNetplaySaveTrackStateSaved(int frame);
void CoreNetplaySaveTrackEndFrame(int confirmedFrame);
void CoreNetplaySaveTrackSessionEnd(int confirmedFrame);
/* Bytes a rollback state carries beyond RDRAM (expansion RAM of some ROM hacks). Sloppi: 0. */
std::uint32_t CoreGetNetplayExtraRam(void);

#endif
