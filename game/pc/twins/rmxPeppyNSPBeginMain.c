/* SRD twin of src/remix/callee/rmxPeppyNSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3bd9193975a365e5bae8cb844387468ad93512c44839ad72f058496a3921cadc
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.begin_main_ (0x80573D38), rmxPeppyNSPBeginMain from src/remix/verified/peppy_nsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeppyNSPAirChargeInitial from src/remix/verified/bulk108_peppynsp_p2.c, rmxPeppyNSPAirShootInitial from src/remix/verified/bulk109_peppynsp_p0.c, rmxPeppyNSPGroundChargeInitial from src/remix/verified/bulk108_peppynsp_p1.c, rmxPeppyNSPGroundShootInitial from src/remix/verified/bulk109_peppynsp_p0.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyNSPAirChargeInitial srd_pull_rmxPeppyNSPBeginMain_rmxPeppyNSPAirChargeInitial
#define rmxPeppyNSPAirShootInitial srd_pull_rmxPeppyNSPBeginMain_rmxPeppyNSPAirShootInitial
#define rmxPeppyNSPGroundChargeInitial srd_pull_rmxPeppyNSPBeginMain_rmxPeppyNSPGroundChargeInitial
#define rmxPeppyNSPGroundShootInitial srd_pull_rmxPeppyNSPBeginMain_rmxPeppyNSPGroundShootInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH22_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxPeppyNSPGroundChargeInitial(GObj *fighter_gobj);
void rmxPeppyNSPAirChargeInitial(GObj *gobj);
void rmxPeppyNSPGroundShootInitial(GObj *arg0);
void rmxPeppyNSPAirShootInitial(GObj *arg0);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH22_H_ */
void rmxPeppyNSPBeginMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if ((fp->input.pl.button_tap & B_BUTTON) && (RMX_PEPPY_BEGIN_CHARGE(fp) != 0))
    {
        RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = 1;
    }
    else if (fighter_gobj->anim_frame > 0.0F)
    {
        return;
    }

    if (fp->ga == nMPKineticsGround)
    {
        if (RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) != 0)
        {
            rmxPeppyNSPGroundShootInitial(fighter_gobj);
        }
        else
        {
            rmxPeppyNSPGroundChargeInitial(fighter_gobj);
        }
    }
    else
    {
        if (RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) != 0)
        {
            rmxPeppyNSPAirShootInitial(fighter_gobj);
        }
        else
        {
            rmxPeppyNSPAirChargeInitial(fighter_gobj);
        }
    }
}

// ---- pulled in: rmxPeppyNSPAirChargeInitial from src/remix/verified/bulk108_peppynsp_p2.c
#include <ft/fttypes.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
void rmxPeppyNSPAirChargeInitial(GObj *gobj)
{
    FTStruct *fp;
    s32 action_id;

    fp = ftGetStruct(gobj);
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB1C) = 0x12;

    if (fp->fkind == 8 || fp->fkind == 0x30) {
        action_id = 0x199;
    } else {
        action_id = 0xF2;
    }
    ftMainSetStatus(gobj, action_id, 0.0F, 1.0F, 2);
}

// ---- pulled in: rmxPeppyNSPAirShootInitial from src/remix/verified/bulk109_peppynsp_p0.c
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

// ---- pulled in: rmxPeppyNSPGroundChargeInitial from src/remix/verified/bulk108_peppynsp_p1.c
void rmxPeppyNSPGroundChargeInitial(GObj *fighter_gobj)
{
    FTStruct *fp;
    s32 character_id;
    s32 action_id;

    fp = ftGetStruct(fighter_gobj);
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB1C) = 0x12;
    character_id = fp->fkind;

    if (character_id == 8 || character_id == 0x30)
    {
        action_id = 0x196;
    }
    else
    {
        action_id = 0xE2;
    }

    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, 2);
}

// ---- pulled in: rmxPeppyNSPGroundShootInitial from src/remix/verified/bulk109_peppynsp_p0.c
void rmxPeppyNSPGroundShootInitial(GObj *arg0)
{
    FTStruct *fp;
    FTStruct *fp2;
    s32 character_id;
    void *on_hit_func;

    fp = ftGetStruct(arg0);
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    if (RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) == 0) {
        RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) = 1;
    }
    character_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (character_id == 8) {
        ftMainSetStatus(arg0, 0x197, 0.0F, 1.0F, 2);
    } else if (character_id == 0x30) {
        ftMainSetStatus(arg0, 0x197, 0.0F, 1.0F, 2);
    } else {
        ftMainSetStatus(arg0, 0xED, 0.0F, 1.0F, 2);
    }
    fp2 = ftGetStruct(arg0);
    character_id = RMX_AM(RMX_FP_S32, fp2, 0x08, fkind);
    if (character_id == 8) {
        on_hit_func = (void *)RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage);
    } else if (character_id == 0x30) {
        on_hit_func = (void *)RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage);
    } else {
        on_hit_func = (void *)RMX_VS(0x8015D338, ftSamusSpecialNProcDamage);
    }
    RMX_AM(RMX_FP_PTR, fp2, 0x9EC, proc_damage) = on_hit_func;
}
