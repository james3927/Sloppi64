/* SRD twin of src/remix/callee/rmxMewtwoUSPAirBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e7e421cec9c46cb381c4bf2e3b82c28f1d35727c2d1f06bf262d18d0bf40d4af
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MewtwoUSP.air_begin_initial_ (0x8055A490), rmxMewtwoUSPAirBeginInitial from src/remix/verified/bulk097_mewtwousp_p0.c.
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_M_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_M_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define RMX_M_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxMewtwoUSPAirBeginInitial(GObj *gobj)
{
    FTStruct *fp;

    ftMainSetStatus(gobj, 0xED, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_M_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_M_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_M_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
    RMX_AM(RMX_M_F32, fp, 0x0048, physics.vel_air.x) = RMX_AM(RMX_M_F32, fp, 0x0048, physics.vel_air.x) * 0.5F;
    RMX_AM(RMX_M_F32, fp, 0x004C, physics.vel_air.y) = RMX_AM(RMX_M_F32, fp, 0x004C, physics.vel_air.y) * 0.5F;
    RMX_BC(u8, fp, 0x018D, ~7, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
}
