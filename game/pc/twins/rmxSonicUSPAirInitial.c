/* SRD twin of src/remix/callee/rmxSonicUSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7a17b175f54ad7e8125ad536a5025dbbf1f093c9c2d6141d7b47ee9a107d254e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SonicUSP.air_initial_ (0x80560274), rmxSonicUSPAirInitial from src/remix/verified/bulk142_sonicusp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxSonicUSPAirInitial(GObj *gobj)
{
    FTStruct *fp;
    u8 fast_fall;

    ftMainSetStatus(gobj, 0xE4, 0.0f, 1.0f, 0.0f);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 1;
#ifdef PORT  /* BSR keeps the spring in a per-player static; N64 ftMainSetStatus resets temp var 3 */
    *(GObj **)RMX_FWA(GObj *, fp, 0x188, srdBsrSonicUSPSpringGObjs, 8) = NULL;
#endif
    *(s32 *)RMX_FWA(s32, fp, 0x0B18, srdBsrSonicUSPMovement, 4) = 0;
    *(s32 *)RMX_FWA(s32, fp, 0x0B1C, srdBsrSonicUSPGrounded, 4) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x48, physics.vel_air.x) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x4C, physics.vel_air.y) = 0;
    fast_fall = RMX_BR(u8, fp, 0x18D);
    fast_fall &= 7;
    RMX_BW(u8, fp, 0x18D, fast_fall);
}
