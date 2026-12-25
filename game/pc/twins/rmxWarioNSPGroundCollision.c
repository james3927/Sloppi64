/* SRD twin of src/remix/callee/rmxWarioNSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8ee92d7d7896cdc46f05a765768a0eaad75fd8c7b7a8e5657a6845eb2c8868e2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxWarioNSPBeginRecoil srd_pull_rmxWarioNSPGroundCollision_rmxWarioNSPBeginRecoil
#define rmxWarioNSPCheckRecoil srd_pull_rmxWarioNSPGroundCollision_rmxWarioNSPCheckRecoil
#define rmxWarioNSPGroundToAir srd_pull_rmxWarioNSPGroundCollision_rmxWarioNSPGroundToAir
#endif
// SRD callee unit (make_callee.py): WarioNSP.ground_collision_ (0x80544D54), rmxWarioNSPGroundCollision from src/remix/verified/wario_nsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH34_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ef/efmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include "rmx.h"
#define FTKIND_JKIRBY                       48   /* 0x30: Japan Kirby */
#define WARIO_ACTION_NSP_GROUND             223  /* 0x00DF: Wario / Polygon Wario NSP Ground */
#define WARIO_ACTION_NSP_AIR                224  /* 0x00E0: Wario / Polygon Wario NSP Air */
#define WARIO_ACTION_NSP_RECOIL_AIR         230  /* 0x00E6: Wario / Polygon Wario NSP Recoil Air */
#define KIRBY_ACTION_WARIO_NSP_GROUND       312  /* 0x0138: Kirby copied Wario NSP Ground */
#define KIRBY_ACTION_WARIO_NSP_AIR          313  /* 0x0139: Kirby copied Wario NSP Air */
#define KIRBY_ACTION_WARIO_NSP_RECOIL_AIR   315  /* 0x013B: Kirby copied Wario NSP Recoil Air */
#define WARIO_NSP_PHASE_MOVE                2    /* MOVE (0x2) */
#define WARIO_NSP_RECOIL_X_SPEED            (-40.0F) /* 0xC2200000: float -40.0 */
#define WARIO_NSP_RECOIL_Y_SPEED            40.0F    /* 0x42200000: float 40.0 */
#define WARIO_NSP_JUMP_SPEED                68.0F    /* 0x42880000: float 68.0 */
#define WARIO_NSP_FGM_RECOIL                0x0117   /* SFX ID for recoil impact */
#define WARIO_NSP_FGM_JUMP                  0x005E   /* SFX ID for jump trigger */
#ifndef PORT  /* rmx_pc_decls.h declares it for the PC */
extern void *RMX_XN(func_800269C0_275C0)(u16 fgm_id);
#endif
extern u8 dRmxWarioSpecialJimFlag[4];
sb32 rmxWarioNSPCheckRecoil(GObj *fighter_gobj);
void rmxWarioNSPBeginRecoil(GObj *fighter_gobj);
void rmxWarioNSPGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH34_H_ */
#define dRmxWarioSpecialJimFlag ((u8 *)RMX_VS(0x805453F8, sFTRemixWarioSpecialJimFlag))
void rmxWarioNSPBeginRecoil(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Play recoil impact sound effect (FGM 0x0117) */
    func_800269C0_275C0(WARIO_NSP_FGM_RECOIL);

    /* If grounded, transition fighter kinetics to aerial state */
    if (fp->ga == nMPKineticsGround)
    {
        mpCommonSetFighterAir(fp);
    }

    /* Select character-appropriate aerial recoil action */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = KIRBY_ACTION_WARIO_NSP_RECOIL_AIR;
    }
    else
    {
        status_id = WARIO_ACTION_NSP_RECOIL_AIR;
    }

    /* Transition action preserving hitboxes and color animation */
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_HIT | FTSTATUS_PRESERVE_COLANIM);
}
sb32 rmxWarioNSPCheckRecoil(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if recoil trigger flag is set (fp->motion_vars.flags.flag0) */
    if (fp->motion_vars.flags.flag0 == 0)
    {
        return FALSE;
    }

    /* Transition into aerial recoil status */
    rmxWarioNSPBeginRecoil(fighter_gobj);

    /* Clear motion variable 2 (flag1) */
    fp->motion_vars.flags.flag1 = 0;

    /* Assign initial backward recoil velocity opposing facing direction */
    fp->physics.vel_air.x = WARIO_NSP_RECOIL_X_SPEED * (f32)fp->lr;

    /* Assign initial upward pop velocity */
    fp->physics.vel_air.y = WARIO_NSP_RECOIL_Y_SPEED;

    return TRUE;
}
void rmxWarioNSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Set aerial physics kinetics */
    mpCommonSetFighterAir(fp);

    /* Select character-appropriate aerial Body Slam action */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = KIRBY_ACTION_WARIO_NSP_AIR;
    }
    else
    {
        status_id = WARIO_ACTION_NSP_AIR;
    }

    /* Transition action preserving hitboxes and color animation */
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_HIT | FTSTATUS_PRESERVE_COLANIM);
}
void rmxWarioNSPGroundCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u8 *p_jim_flag;
    u16 wall_flag;

    /* Read player-specific Jim flag pointer */
    p_jim_flag = &dRmxWarioSpecialJimFlag[fp->player];

    /* Wall collision only active during MOVE phase (flag2 == 2) */
    if (fp->motion_vars.flags.flag2 != WARIO_NSP_PHASE_MOVE)
    {
        *p_jim_flag = 0;
    }
    else
    {
        /* Check wall in facing direction */
        wall_flag = (fp->lr >= 0) ? MAP_FLAG_LWALL : MAP_FLAG_RWALL;

        if (!(fp->coll_data.mask_prev & wall_flag)) /* asm lhu 0xCC = mask_prev */
        {
            *p_jim_flag = 0;
        }
        else if (*p_jim_flag == 0)
        {
            /* Trigger recoil on initial unflagged wall impact */
            fp->motion_vars.flags.flag0 = 1;
        }
    }

    /* If recoil was triggered, execute recoil and terminate collision processing */
    if (rmxWarioNSPCheckRecoil(fighter_gobj))
    {
        return;
    }

    /* Check floor edge / slide-off detection */
    mpCommonProcFighterOnFloor(fighter_gobj, rmxWarioNSPGroundToAir);

    /* Ensure fighter is still in grounded Body Slam status */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == FTKIND_JKIRBY))
    {
        if (fp->status_id != KIRBY_ACTION_WARIO_NSP_GROUND)
        {
            return;
        }
    }
    else
    {
        if (fp->status_id != WARIO_ACTION_NSP_GROUND)
        {
            return;
        }
    }

    /* Jump-cancel check is only allowed during active MOVE phase */
    if (fp->motion_vars.flags.flag2 != WARIO_NSP_PHASE_MOVE)
    {
        return;
    }

    /* Check if player initiated stick or button jump */
    if (ftCommonKneeBendGetInputTypeCommon(fp) != 0)
    {
        /* Transition into aerial Body Slam */
        rmxWarioNSPGroundToAir(fighter_gobj);

        /* Impart jump vertical velocity */
        fp->physics.vel_air.y = WARIO_NSP_JUMP_SPEED;

        /* Spawn jump smoke particle effect at fighter position */
        efManagerDustHeavyDoubleMakeEffect(fp->coll_data.p_translate, 1, 1.0F);

        /* Play jump sound effect (FGM 0x005E) */
        func_800269C0_275C0(WARIO_NSP_FGM_JUMP);
    }
}
