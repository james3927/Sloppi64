/* SRD twin of src/remix/callee/rmxSonicNSPBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9701de31932dcce2c7172b5c168f8c3c50750fca132d0ada505076dd6084e331
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SonicNSP.begin_initial_ (0x8055F520), rmxSonicNSPBeginInitial from src/remix/verified/bulk139_sonicnsp_p0.c.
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
#define RMX_S_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_S_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
void rmxSonicNSPBeginInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 kind;
    s32 action;
    volatile s32 pad[8];

    (void)pad[0];
    if (RMX_AM(RMX_FP_S32, fp, 0x014C, ga) == 0) {
        RMX_CF(0x800DEEC8, void (*)(FTStruct *), mpCommonSetFighterAir)(fp);
    }
    kind = RMX_AM(RMX_S_S32, ftGetStruct(gobj), 0x0008, fkind);
    if (kind == 8) {
        action = 0x15E;
    } else if (kind == 0x30) {
        action = 0x15E;
    } else {
        action = 0xFD;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
    RMX_FWMA(RMX_FP_S32, GObj *, fp, 0x0B18, srdBsrSonicNSPTarget, sizeof(GObj *)) = 0;
    RMX_FWM(RMX_FP_S32, s32, fp, 0x0B1C) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0048, physics.vel_air.x) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x004C, physics.vel_air.y) = 0x41400000;
    RMX_BC(u8, fp, 0x018D, ~7, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
}
