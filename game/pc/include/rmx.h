/* Twin boundary macros (architecture our notes §3, v2.1).
 * A twin (pc/twins/<x>.c) is our verified source with only these macros added. The N64 form (rmx_n64.h) expands to
 * the original expression, so the twin built with IDO must give the verified object byte for byte; the PC form
 * (rmx_pc.h) expands to what the 64-bit host needs. PORT is defined by BSR's build for every decomp file. */
#ifndef SRD_RMX_H
#define SRD_RMX_H
#ifdef PORT
#include "rmx_pc.h"
/* Only a selected clone update defines its private pulled-in adapter
 * before including rmx.h. Leave the engine setter and other callers alone. */
#if defined(rmxWolfReflectorGraphicSubroutine) && defined(SRD_OVERRIDE_rmxWolfReflectorGraphicRoutine)
extern void ftRemixWolfReflectorSetAnimID(GObj *effect_gobj, s32 anim_id);
#define efManagerFoxReflectorSetAnimID ftRemixWolfReflectorSetAnimID
#elif defined(rmxSlippyReflectorGraphicSubroutine) && defined(SRD_OVERRIDE_rmxSlippyReflectorGraphicRoutine)
extern void ftRemixSlippyReflectorSetAnimID(GObj *effect_gobj, s32 anim_id);
#define efManagerFoxReflectorSetAnimID ftRemixSlippyReflectorSetAnimID
#endif
#else
#include "rmx_n64.h"
#endif
#endif
