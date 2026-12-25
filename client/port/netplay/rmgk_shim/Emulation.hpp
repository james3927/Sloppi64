/* Sloppi64 (GPL-3) shim for RMG-K's RMG-Core header of the same name (port/netplay/rmgk_core_shim.cpp).
 * Declares only what rmgk_gekko.cpp uses; the definitions map onto Sloppi or are logged stubs. */
#ifndef SRD_RMGK_SHIM_EMULATION_HPP
#define SRD_RMGK_SHIM_EMULATION_HPP
#include "RmgkShimCommon.hpp"

/* CoreRollbackRunFrame's flags: which outputs a frame produces. None = a resimulated (hidden) tick. */
enum CoreFrameOutput
{
    CoreFrameOutput_None = 0,
    CoreFrameOutput_Video = 1,
    CoreFrameOutput_Audio = 2,
    CoreFrameOutput_All = 3,
};

/* The session tick: Sloppi's syNetInputGetTick. */
int CoreGetCurrentFrameCount(void);
void CoreSetFrameOutput(int flags);

#endif
