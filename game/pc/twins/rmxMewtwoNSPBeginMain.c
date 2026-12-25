/* SRD twin of src/remix/callee/rmxMewtwoNSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f3023a0ff5e4da55d0d023c4c6c013c391dcccbaf720f74c91611b66c9d44505
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MewtwoNSP.begin_main_ (0x805593AC), rmxMewtwoNSPBeginMain from src/remix/verified/mewtwo_nsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMewtwoNSPAirChargeInitial from src/remix/verified/bulk225_mewtwonsp.c, rmxMewtwoNSPAirShootInitial from src/remix/verified/bs_086_mewtwonsp_air_shoot_initial.c, rmxMewtwoNSPAttachShadowBall from src/remix/verified/turbo_mewtwo_nsp_attach_shadow_ball.c, rmxMewtwoNSPGroundChargeInitial from src/remix/verified/bs_033_mewtwonsp_ground_charge_initial.c, rmxMewtwoNSPGroundShootInitial from src/remix/verified/b2_51_mewtwonsp_ground_shoot_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoNSPAirChargeInitial srd_pull_rmxMewtwoNSPBeginMain_rmxMewtwoNSPAirChargeInitial
#define rmxMewtwoNSPAirShootInitial srd_pull_rmxMewtwoNSPBeginMain_rmxMewtwoNSPAirShootInitial
#define rmxMewtwoNSPAttachShadowBall srd_pull_rmxMewtwoNSPBeginMain_rmxMewtwoNSPAttachShadowBall
#define rmxMewtwoNSPGroundChargeInitial srd_pull_rmxMewtwoNSPBeginMain_rmxMewtwoNSPGroundChargeInitial
#define rmxMewtwoNSPGroundShootInitial srd_pull_rmxMewtwoNSPBeginMain_rmxMewtwoNSPGroundShootInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH12_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftparam.h>
#include <ft/ftmain.h>
#include <wp/weapon.h>
typedef struct FTMewtwoSpecialNStatusVars
{
    sb32 is_release;   /* 0x0B18: 0 = charge, 1 = shoot */
    s32 charge_int;    /* 0x0B1C: charge interval countdown timer */
    GObj *charge_gobj; /* 0x0B20: attached shadow ball projectile GObj */
} FTMewtwoSpecialNStatusVars;
void rmxMewtwoNSPAttachShadowBall(GObj *fighter_gobj);
void rmxMewtwoNSPAirShootInitial(GObj *gobj);
void rmxMewtwoNSPAirChargeInitial(GObj *fighter_gobj);
void rmxMewtwoNSPGroundShootInitial(GObj *gobj);
void rmxMewtwoNSPGroundChargeInitial(GObj *gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH12_H_ */
void rmxMewtwoNSPBeginMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        FTMewtwoSpecialNStatusVars *status_vars = (FTMewtwoSpecialNStatusVars *)&fp->status_vars;

        if (fp->ga == nMPKineticsAir)
        {
            if (status_vars->is_release != FALSE)
            {
                rmxMewtwoNSPAttachShadowBall(fighter_gobj);
                rmxMewtwoNSPAirShootInitial(fighter_gobj);
            }
            else
            {
                rmxMewtwoNSPAirChargeInitial(fighter_gobj);
            }
        }
        else
        {
            if (status_vars->is_release != FALSE)
            {
                rmxMewtwoNSPAttachShadowBall(fighter_gobj);
                rmxMewtwoNSPGroundShootInitial(fighter_gobj);
            }
            else
            {
                rmxMewtwoNSPGroundChargeInitial(fighter_gobj);
            }
        }
    }
}

// ---- pulled in: rmxMewtwoNSPAirChargeInitial from src/remix/verified/bulk225_mewtwonsp.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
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
void rmxMewtwoNSPAttachShadowBall(GObj *fighter_gobj);
void rmxMewtwoNSPAirChargeInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 action_id;

    if (fp->fkind == 8)
    {
        action_id = 0x14E;
    }
    else if (fp->fkind == 0x30)
    {
        action_id = 0x14E;
    }
    else
    {
        action_id = 0xE2;
    }

    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, 2);
    rmxMewtwoNSPAttachShadowBall(fighter_gobj);
}

// ---- pulled in: rmxMewtwoNSPAirShootInitial from src/remix/verified/bs_086_mewtwonsp_air_shoot_initial.c
void rmxMewtwoNSPAirShootInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    if (*(s32 *)RMX_AT(fp, 0x14C, ga) == 0)
    {
        mpCommonSetFighterAir((FTStruct *)fp);
        ftPhysicsClampAirVelXMax((FTStruct *)fp);
    }
    ftMainSetStatus(gobj, ((*(s32 *)RMX_AT(ftGetStruct(gobj), 8, fkind) == 8) || (*(s32 *)RMX_AT(ftGetStruct(gobj), 8, fkind) == 0x30)) ? 0x14F : 0xE4, 0.0F, 1.0F, 2);
    if ((*(s32 *)RMX_AT(fp, 8, fkind) == 8) || (*(s32 *)RMX_AT(fp, 8, fkind) == 0x30))
    {
        *(void (**)(GObj *))RMX_AT(fp, 0x9EC, proc_damage) = (void (*)(GObj *))RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage); /* ftKirbyCopySamusSpecialNProcDamage */
    }
    else
    {
        *(void (**)(GObj *))RMX_AT(fp, 0x9EC, proc_damage) = (void (*)(GObj *))RMX_VS(0x8015D338, ftSamusSpecialNProcDamage); /* ftSamusSpecialNProcDamage */
    }
}

// ---- pulled in: rmxMewtwoNSPAttachShadowBall from src/remix/verified/turbo_mewtwo_nsp_attach_shadow_ball.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
void rmxMewtwoNSPAttachShadowBall(GObj *fighter_gobj)
{
    volatile s32 pad[6];
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 kind = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    Vec3f pos;
    s32 charge;

    (void)pad[0];
    if ((kind == 8) || (kind == 0x30))
    {
        RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)ftKirbyCopySamusSpecialNProcDamage;
    }
    else
    {
        RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)ftSamusSpecialNProcDamage;
    }

    RMX_AM(RMX_FP_S32, fp, 0xB1C, status_vars.samus.specialn.charge_int) = 0x14;
    ftSamusSpecialNGetChargeShotPosition(fp, &pos);

    kind = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if ((kind == 8) || (kind == 0x30))
    {
        charge = RMX_AM(RMX_FP_S32, fp, 0xAE0, passive_vars.kirby.copysamus_charge_level);
    }
    else
    {
        charge = RMX_AM(RMX_FP_S32, fp, 0xADC, passive_vars.samus.charge_level);
    }

    RMX_AM(RMX_FP_PTR, fp, 0xB20, status_vars.samus.specialn.charge_gobj) = RMX_MEWTWO_ATTACH(fighter_gobj, &pos, charge);
}

// ---- pulled in: rmxMewtwoNSPGroundChargeInitial from src/remix/verified/bs_033_mewtwonsp_ground_charge_initial.c
void rmxMewtwoNSPGroundChargeInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 status_id;
    s32 char_id = *(s32 *)RMX_AT(fp, 0x8, fkind);

    if (char_id == 8) {
        status_id = 0x14B;
    } else if (char_id == 0x30) {
        status_id = 0x14B;
    } else {
        status_id = 0xDF;
    }

    ftMainSetStatus(gobj, status_id, 0.0F, 1.0F, 2);
    rmxMewtwoNSPAttachShadowBall(gobj);
}

// ---- pulled in: rmxMewtwoNSPGroundShootInitial from src/remix/verified/b2_51_mewtwonsp_ground_shoot_initial.c
void rmxMewtwoNSPGroundShootInitial(GObj *gobj)
{
    FTStruct *fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));
    s32 char_id;
    s32 status_id;

    char_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (char_id == 0x08 || char_id == 0x30)
        status_id = 0x14C;
    else
        status_id = 0xE0;
    ftMainSetStatus(gobj, status_id, 0.0F, 1.0F, 2);

    char_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (char_id == 0x08 || char_id == 0x30)
        RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)ftKirbyCopySamusSpecialNProcDamage;
    else
        RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)ftSamusSpecialNProcDamage;
}
