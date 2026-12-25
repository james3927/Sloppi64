/* SRD twin of src/remix/callee/rmxPeppyNSPAirChargeInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c7abff2b91c12190037f6ff8eb3b84fb56688a7e8ecd816b90a4d176c5f99abd
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.air_charge_interrupt_ (0x80574250), rmxPeppyNSPAirChargeInterrupt from src/remix/verified/peppy_nsp_air_charge_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeppyNSPAirShootInitial from src/remix/verified/bulk109_peppynsp_p0.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyNSPAirShootInitial srd_pull_rmxPeppyNSPAirChargeInterrupt_rmxPeppyNSPAirShootInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH35_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftmain.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
void rmxPeppyNSPAirShootInitial(GObj *arg0);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH35_H_ */
sb32 rmxPeppyNSPAirChargeInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u16 button_tap = fp->input.pl.button_tap;

    /* 1. Fire on A or B button press */
    if ((button_tap & (B_BUTTON | A_BUTTON)) != 0)
    {
        rmxPeppyNSPAirShootInitial(fighter_gobj);
        return TRUE;
    }

    /* 2. Cancel into aerial fall on Shield / Z button press */
    if ((button_tap & fp->input.button_mask_z) != 0)
    {
        ftCommonFallSetStatus(fighter_gobj);
        return TRUE;
    }

    return FALSE;
}

// ---- pulled in: rmxPeppyNSPAirShootInitial from src/remix/verified/bulk109_peppynsp_p0.c
#include <ft/ftphysics.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftanimend.h>
#include <it/itmain.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
void rmxPeppyNSPAirShootInitial(GObj *arg0)
{
    FTStruct *fp;
    FTStruct *fp2;
    s32 character_id;
    void *on_hit_func;

    fp = ftGetStruct(arg0);
    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0) {
        mpCommonSetFighterAir(fp);
        ftPhysicsClampAirVelXMax(fp);
    }
    fp2 = ftGetStruct(arg0);
    RMX_AM(RMX_FP_S32, fp2, 0x017C, motion_vars.flags.flag0) = 0;
    if (RMX_AM(RMX_FP_S32, fp2, 0x0AE0, passive_vars.samus.charge_recoil) == 0) {
        RMX_AM(RMX_FP_S32, fp2, 0x0AE0, passive_vars.samus.charge_recoil) = 1;
    }
    character_id = RMX_AM(RMX_FP_S32, fp2, 0x08, fkind);
    if (character_id == 8) {
        ftMainSetStatus(arg0, 0x19A, 0.0F, 1.0F, 2);
    } else if (character_id == 0x30) {
        ftMainSetStatus(arg0, 0x19A, 0.0F, 1.0F, 2);
    } else {
        ftMainSetStatus(arg0, 0xF3, 0.0F, 1.0F, 2);
    }
    character_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (character_id == 8) {
        on_hit_func = (void *)RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage);
    } else if (character_id == 0x30) {
        on_hit_func = (void *)RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage);
    } else {
        on_hit_func = (void *)RMX_VS(0x8015D338, ftSamusSpecialNProcDamage);
    }
    RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = on_hit_func;
}
