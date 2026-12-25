/* SRD twin of src/remix/callee/rmxSonicNSPAirRecoilInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ebb5a1d6bbbdf8b5d17d4e3a16ee6f3c7f4de2873d8c9f3f3664a3b4647b9d49
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicNSP.air_recoil_initial_ (0x80560014), rmxSonicNSPAirRecoilInitial from src/remix/verified/bulk207_sonic.c.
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
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_SONIC_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxSonicNSPAirRecoilInitial(GObj *gobj)
{
    FTStruct *fp = RMX_AM(RMX_FP_PTR, gobj, 0x0084, user_data.p);
    s32 kind = RMX_AM(RMX_FP_S32, fp, 0x0008, fkind);
    s32 action;
    volatile s32 stack_pad[4]; /* Original frame: 0x30 bytes. */

    (void)stack_pad[0];
    if (kind == 8)
    {
        action = 0x164;
    }
    else if (kind == 0x30)
    {
        action = 0x164;
    }
    else
    {
        action = 0x103;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = RMX_AM(RMX_FP_PTR, gobj, 0x0084, user_data.p);
    /* Exact constants: 0xC1A00000 (-20.0F), 0x42A00000 (80.0F). */
    RMX_AM(RMX_SONIC_F32, fp, 0x0048, physics.vel_air.x) = -20.0F * (f32)RMX_AM(RMX_FP_S32, fp, 0x0044, lr);
    RMX_AM(RMX_FP_U32, fp, 0x004C, physics.vel_air.y) = 0x42A00000;
}
