/* SRD twin of src/remix/callee/rmxSonicNSPBounceInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d89da416539c90302e0e73245c1f75a538f997722d3c83f28e0ba443e7cd14fc
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicNSP.bounce_initial_ (0x8055FDA4), rmxSonicNSPBounceInitial from src/remix/verified/bulk140_sonicnsp_p0.c.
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
#define RMX_N_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_N_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxSonicNSPBounceInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 kind = RMX_AM(RMX_N_S32, fp, 0x0008, fkind);
    s32 action = 0x104;

    if ((kind == 8) || (kind == 0x30))
    {
        action = 357;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_N_F32, fp, 0x0048, physics.vel_air.x) = RMX_AM(RMX_N_F32, fp, 0x0048, physics.vel_air.x) * 0.25F;
    RMX_AM(RMX_N_S32, fp, 0x004C, physics.vel_air.y) = 0x42700000; /* BOUNCE_Y_SPEED */
}
