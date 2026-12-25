/* SRD twin of src/remix/callee/rmxSheikNSPAirChargeInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 12245d9819932e79b76bd9c3403265b1494d9ae0e33c18200b4c19812929837e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SheikNSP.air_charge_interrupt_ (0x80565E90), rmxSheikNSPAirChargeInterrupt from src/remix/verified/sheik_nsp_air_charge_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSheikNSPAirShootInitial from src/remix/verified/bulk123_sheiknsp_p2.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikNSPAirShootInitial srd_pull_rmxSheikNSPAirChargeInterrupt_rmxSheikNSPAirShootInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH26_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
void rmxSheikNSPAirShootInitial(GObj *gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH26_H_ */
void rmxSheikNSPAirChargeInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if A or B was pressed to fire needles */
    if (fp->input.pl.button_tap & (B_BUTTON | A_BUTTON))
    {
        rmxSheikNSPAirShootInitial(fighter_gobj);
        return;
    }

    /* Check if shield (Z-trigger) was pressed to cancel into falling */
    if (fp->input.pl.button_tap & fp->input.button_mask_z)
    {
        ftCommonFallSetStatus(fighter_gobj);
    }
}

// ---- pulled in: rmxSheikNSPAirShootInitial from src/remix/verified/bulk123_sheiknsp_p2.c
#include <ft/fttypes.h>
#include <ft/ftparam.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
void rmxSheikNSPAirShootInitial(GObj *gobj)
{
    FTStruct *fp;
    s32 status;
    s32 kind;

    fp = ftGetStruct(gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0)
    {
        mpCommonSetFighterAir(fp);
        ftPhysicsClampAirVelXMax(fp);
    }

    fp = ftGetStruct(gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;

    if (RMX_AM(RMX_FP_S32, fp, 0xAE0, passive_vars.samus.charge_recoil) == 0)
    {
        RMX_AM(RMX_FP_S32, fp, 0xAE0, passive_vars.samus.charge_recoil) = 1;
    }

    kind = RMX_AM(RMX_FP_S32, fp, 8, fkind);
    if (kind == 8)
    {
        status = 0x16B;
    }
    else if (kind == 0x30)
    {
        status = 0x16B;
    }
    else
    {
        status = 0xEF;
    }

    ftMainSetStatus(gobj, status, 0.0F, 1.0F, 2);

    kind = RMX_AM(RMX_FP_S32, fp, 8, fkind);
    if (kind == 8)
    {
        *(void (**)(GObj *))RMX_AT(fp, 0x9EC, proc_damage) = (void (*)(GObj *))RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage);
    }
    else if (kind == 0x30)
    {
        *(void (**)(GObj *))RMX_AT(fp, 0x9EC, proc_damage) = (void (*)(GObj *))RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage);
    }
    else
    {
        *(void (**)(GObj *))RMX_AT(fp, 0x9EC, proc_damage) = (void (*)(GObj *))RMX_VS(0x8015D338, ftSamusSpecialNProcDamage);
    }
}
