/* SRD twin of src/remix/callee/rmxPeachUSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fe6836b1133821445ba67af26e9dd6161e0caa6f087177b9455bbbf5cef2a9ae
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PeachUSP.air_initial_ (0x80583544), rmxPeachUSPAirInitial from src/remix/verified/bs_034_peachusp_air_initial.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxPeachUSPAirInitial(GObj *gobj)
{
    FTStruct *fp;

    ftMainSetStatus(gobj, 0xE4, 0.0F, 1.0F, 0x20);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    *(s32 *)RMX_AT(fp, 0x17C, motion_vars.flags.flag0) = 0;
    *(s32 *)RMX_AT(fp, 0x180, motion_vars.flags.flag1) = 0;
    *(s32 *)RMX_AT(fp, 0x184, motion_vars.flags.flag2) = 1;
    RMX_BC(u8, fp, 0x18D, ~7, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
#ifdef PORT
    fp->physics.vel_air.y = fp->attr->gravity;
#else
    *(f32 *)RMX_AT(fp, 0x4C, physics.vel_air.y) = *(f32 *)RMX_AT(fp->attr, 0x58, gravity);
#endif
}
