/* SRD twin of src/remix/callee/rmxSheikNSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f07569f3c2702f1e6b7fdd18a03ad812452dba9fa3d5b8a836179b59c04e2cbb
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SheikNSP.begin_main_ (0x8056596C), rmxSheikNSPBeginMain from src/remix/verified/sheik_nsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSheikNSPAirChargeInitial from src/remix/verified/bulk123_sheiknsp_p0.c, rmxSheikNSPAirShootInitial from src/remix/verified/bulk123_sheiknsp_p2.c, rmxSheikNSPGroundChargeInitial from src/remix/verified/bulk122_sheiknsp_p2.c, rmxSheikNSPGroundShootInitial from src/remix/verified/b2_04_sheiknsp_ground_shoot_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikNSPAirChargeInitial srd_pull_rmxSheikNSPBeginMain_rmxSheikNSPAirChargeInitial
#define rmxSheikNSPAirShootInitial srd_pull_rmxSheikNSPBeginMain_rmxSheikNSPAirShootInitial
#define rmxSheikNSPGroundChargeInitial srd_pull_rmxSheikNSPBeginMain_rmxSheikNSPGroundChargeInitial
#define rmxSheikNSPGroundShootInitial srd_pull_rmxSheikNSPBeginMain_rmxSheikNSPGroundShootInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH10_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftparam.h>
typedef struct FTSheikSpecialNStatusVars
{
    s32 is_shoot;                       /* 0x0B18: 0 = charge, 1 = shoot */
} FTSheikSpecialNStatusVars;
void rmxSheikNSPAirChargeInitial(GObj *gobj);
void rmxSheikNSPAirShootInitial(GObj *gobj);
void rmxSheikNSPGroundChargeInitial(GObj *gobj);
void rmxSheikNSPGroundShootInitial(GObj *gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH10_H_ */
void rmxSheikNSPBeginMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check whether the startup animation has reached completion */
    if (fighter_gobj->anim_frame <= 0.0f)
    {
        FTSheikSpecialNStatusVars *status_vars = (FTSheikSpecialNStatusVars *)&fp->status_vars;

        /* Check kinetic state: 0 = grounded, non-zero = aerial (0x014C is fp->ga) */
        if (fp->ga == nMPKineticsAir)
        {
            /* Aerial startup completion */
            if (status_vars->is_shoot != 0)
            {
                rmxSheikNSPAirShootInitial(fighter_gobj);
            }
            else
            {
                rmxSheikNSPAirChargeInitial(fighter_gobj);
            }
        }
        else
        {
            /* Grounded startup completion */
            if (status_vars->is_shoot != 0)
            {
                rmxSheikNSPGroundShootInitial(fighter_gobj);
            }
            else
            {
                rmxSheikNSPGroundChargeInitial(fighter_gobj);
            }
        }
    }
}

// ---- pulled in: rmxSheikNSPAirChargeInitial from src/remix/verified/bulk123_sheiknsp_p0.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxSheikNSPAirChargeInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 id;
    s32 action_id;

    RMX_FWM(RMX_FP_S32, s32, fp, 0xB1C) = 0x12;
    id = RMX_AM(RMX_FP_S32, fp, 8, fkind);
    action_id = 0xEE;
    if ((id == 8) || (id == 0x30))
    {
        action_id = 0x16A;
    }
    ftMainSetStatus(gobj, action_id, 0.0F, 1.0F, 2);
}

// ---- pulled in: rmxSheikNSPAirShootInitial from src/remix/verified/bulk123_sheiknsp_p2.c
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

// ---- pulled in: rmxSheikNSPGroundChargeInitial from src/remix/verified/bulk122_sheiknsp_p2.c
void rmxSheikNSPGroundChargeInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 id;
    s32 action_id;

    RMX_FWM(RMX_FP_S32, s32, fp, 0xB1C) = 0x12;
    id = RMX_AM(RMX_FP_S32, fp, 8, fkind);
    action_id = 0xEB;
    if ((id == 8) || (id == 0x30))
    {
        action_id = 0x167;
    }
    ftMainSetStatus(gobj, action_id, 0.0F, 1.0F, 2);
}

// ---- pulled in: rmxSheikNSPGroundShootInitial from src/remix/verified/b2_04_sheiknsp_ground_shoot_initial.c
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
void rmxSheikNSPGroundShootInitial(GObj *gobj)
{
    FTStruct *fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));
    s32 char_id;
    s32 status_id;

    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    if (RMX_AM(RMX_FP_S32, fp, 0xAE0, passive_vars.samus.charge_recoil) == 0)
        RMX_AM(RMX_FP_S32, fp, 0xAE0, passive_vars.samus.charge_recoil) = 1;
    char_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (char_id == 0x08 || char_id == 0x30)
        status_id = 0x168; /* Kirby.Action.SHEIK_NSP_Ground_Shoot */
    else
        status_id = 0xEC;  /* Sheik.Action.NSPG_SHOOT */
    ftMainSetStatus(gobj, status_id, 0.0F, 1.0F, 2);

    char_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (char_id == 0x08 || char_id == 0x30)
        RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage); /* ftKirbyCopySamusSpecialNProcDamage */
    else
        RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)RMX_VS(0x8015D338, ftSamusSpecialNProcDamage); /* ftSamusSpecialNProcDamage */
}
