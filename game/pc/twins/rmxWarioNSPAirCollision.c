/* SRD twin of src/remix/callee/rmxWarioNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 34d1ba41f1d8a093e1306388b25bb85bc582eb7b8dba0ded18c0830359fcdda4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): WarioNSP.air_collision_ (0x80545024), rmxWarioNSPAirCollision from src/remix/verified/wario_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxWarioNSPBeginRecoil from src/remix/verified/mvp_wario_nsp_begin_recoil.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxWarioNSPBeginRecoil srd_pull_rmxWarioNSPAirCollision_rmxWarioNSPBeginRecoil
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH32_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include "rmx.h"
#define FTKIND_JKIRBY                       48   /* 0x30: Japan Kirby */
#define WARIO_ACTION_NSP_GROUND             223  /* 0x00DF: Wario / Polygon Wario NSP Ground */
#define JKIRBY_ACTION_WARIO_NSP_GROUND      312  /* 0x0138: Kirby copied Wario NSP Ground */
#define WARIO_NSP_PHASE_MOVE                2    /* MOVE (0x2) */
#define WARIO_NSP_RECOIL_X_SPEED            -40.0F /* 0xC220: float -40.0 */
#define WARIO_NSP_RECOIL_Y_SPEED            40.0F  /* 0x4220: float 40.0 */
extern u8 dRmxWarioNSPSpecialJimFlag[4];
void rmxWarioNSPBeginRecoil(GObj *fighter_gobj);
void rmxWarioNSPAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH32_H_ */
#ifdef PORT
#define dRmxWarioNSPSpecialJimFlag ((u8 *)RMX_VS(0x805453F8, sFTRemixWarioSpecialJimFlag))
#else
u8 dRmxWarioNSPSpecialJimFlag[4] = { 0, 0, 0, 0 };
#endif
/* The native build already binds the separately verified air-to-ground twin. */
#ifndef PORT
void rmxWarioNSPAirToGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Set grounded kinetic state */
    mpCommonSetFighterGround(fp);

    /* Determine character-specific grounded status ID */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = JKIRBY_ACTION_WARIO_NSP_GROUND;
    }
    else
    {
        status_id = WARIO_ACTION_NSP_GROUND;
    }

    /* Change action preserving animation frame, color animation, and hitboxes */
    ftMainSetStatus(
        fighter_gobj,
        status_id,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT);
}
#endif
static sb32 rmxWarioNSPCheckRecoil(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if hitbox collision occurred (temp variable 1 != 0) */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        /* Transition to recoil action */
        rmxWarioNSPBeginRecoil(fighter_gobj);

        /* Reset temp variable 2 (flag1) */
        fp->motion_vars.flags.flag1 = 0;

        /* Set initial horizontal recoil velocity: RECOIL_X_SPEED * DIRECTION */
        fp->physics.vel_air.x = WARIO_NSP_RECOIL_X_SPEED * (f32)fp->lr;

        /* Set initial vertical recoil velocity */
        fp->physics.vel_air.y = WARIO_NSP_RECOIL_Y_SPEED;

        return TRUE;
    }

    return FALSE;
}
void rmxWarioNSPAirCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u8 player = fp->player;

    /* Update per-player wall collision flag (special_jim_flag) */
    if (fp->motion_vars.flags.flag2 == WARIO_NSP_PHASE_MOVE)
    {
        u16 wall_flag = (fp->lr >= 0) ? MAP_FLAG_LWALL : MAP_FLAG_RWALL;

        if (fp->coll_data.mask_prev & wall_flag) /* asm 0x80545054 lhu 0xCC = mask_prev; mask_curr is already clear here */
        {
            dRmxWarioNSPSpecialJimFlag[player] = TRUE;
        }
        else
        {
            dRmxWarioNSPSpecialJimFlag[player] = FALSE;
        }
    }
    else
    {
        dRmxWarioNSPSpecialJimFlag[player] = FALSE;
    }

    /* Check for recoil transition upon hit */
    if (rmxWarioNSPCheckRecoil(fighter_gobj) != FALSE)
    {
        return;
    }

    /* Common aerial collision with landing and ledge grab enabled */
    mpCommonProcFighterCliff(fighter_gobj, rmxWarioNSPAirToGround);
}

// ---- pulled in: rmxWarioNSPBeginRecoil from src/remix/verified/mvp_wario_nsp_begin_recoil.c
#include <ft/fttypes.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <PR/gu.h>
void rmxWarioNSPBeginRecoil(GObj *fighter_gobj)
{
    FTStruct *fp;
    s32 fkind;
    s32 status_id;

    #ifdef PORT
    func_800269C0_275C0(0x117U);
#else
    RMX_CF(0x8041309C, void (*)(u32), func_800269C0_275C0)(0x117U);
#endif
    fp = ftGetStruct(fighter_gobj);
    if (fp->ga == nMPKineticsGround)
    {
        mpCommonSetFighterAir(fp);
    }

    fkind = *(s32 *)(RMX_AT(fp, 8, fkind));
    if ((fkind == 8) || (fkind == 0x30))
    {
        status_id = 0x13B;
    }
    else
    {
        status_id = 0xE6;
    }
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 3U);
}
