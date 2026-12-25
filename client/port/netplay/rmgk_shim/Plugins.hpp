/* Sloppi64 (GPL-3) shim for RMG-K's RMG-Core header of the same name (port/netplay/rmgk_core_shim.cpp).
 * Declares only what rmgk_gekko.cpp uses; the definitions map onto Sloppi or are logged stubs. */
#ifndef SRD_RMGK_SHIM_PLUGINS_HPP
#define SRD_RMGK_SHIM_PLUGINS_HPP
#include "RmgkShimCommon.hpp"

enum class CorePluginType
{
    Invalid = 0,
    Rsp,
    Gfx,
    Audio,
    Input
};

struct CorePlugin
{
    std::string File;
    std::string Name;
    CorePluginType Type = CorePluginType::Invalid;
};

bool CorePluginsGetCurrent(CorePluginType type, CorePlugin& plugin);
/* Sloppi has no RDRAM and no graphics plugin writing it: its states are rb_snapshot tokens, so "tracked" is true. */
bool CorePluginsGfxRdramWritesTracked(void);
bool CorePluginsSetGfxSkipHiddenRendering(bool skip);

/* Input plugin extensions RMG-K's predictor and pad-wait read. NULL: Sloppi's input has none of them yet. */
using InputPadScheduleFn = int (*)(int control, int* intervalUs, int* dueInUs, int* marginUs);
using InputPadStateAgeFn = int (*)(int control);
using InputArmPadSamplesFn = void*;
using RaphnetArmHintFn = void*;
using RaphnetArmPadSamplesFn = void*;
InputPadScheduleFn CoreGetInputPadSchedule(void);
InputPadStateAgeFn CoreGetInputPadStateAge(void);
InputArmPadSamplesFn CoreGetInputArmPadSamples(void);
RaphnetArmHintFn CoreGetRaphnetArmHint(void);
RaphnetArmPadSamplesFn CoreGetRaphnetArmPadSamples(void);
bool CoreRaphnetAutoUsesCache(void);
bool CoreHasRaphnetLatencyWarning(void);

#endif
