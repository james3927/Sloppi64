/* SRD twin of src/remix/callee/rmxSheikDSPAttackCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fc085e1045aa1e02fa1fe39076d638f2d3cb315d8da978ec0fe718068b5c72dc
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikDSP.attack_collision_ (0x80566A48), rmxSheikDSPAttackCollision from src/remix/verified/sheik_dsp_attack_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSheikDSPAirToGround from src/remix/verified/sheik_dsp_air_collision.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikDSPAirToGround srd_pull_rmxSheikDSPAttackCollision_rmxSheikDSPAirToGround
#define rmxSheikDSPCheckRecoil srd_pull_rmxSheikDSPAttackCollision_rmxSheikDSPCheckRecoil
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH60_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <sys/objanim.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include <math.h>
#include "rmx.h"
#define SHEIK_ACTION_DSP_RECOIL                 243 /* 0x00F3: Bouncing Fish Recoil */
#define SHEIK_DSP_WALL_COLLISION_MASK           0x0021         /* MAP_FLAG_LWALL (0x0001) | MAP_FLAG_RWALL (0x0020) */
#define SHEIK_DSP_RECOIL_VEL_Y                  65.0F          /* 0x42820000: upward velocity applied on wall/kick recoil */
void rmxSheikDSPAirToGround(GObj *fighter_gobj);
extern sb32 rmxSheikDSPCheckRecoil(GObj *fighter_gobj, u32 status_flags);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH60_H_ */
sb32 rmxSheikDSPCheckRecoil(GObj *fighter_gobj, u32 status_flags)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if recoil flag is armed (by wall collision or hitbox connection) */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        /* Set upward rebound velocity */
        fp->physics.vel_air.y = SHEIK_DSP_RECOIL_VEL_Y;

        /* Reset motion flags */
        fp->motion_vars.flags.flag0 = 0;
        fp->motion_vars.flags.flag1 = 0;

        /* Transition action to Down Special Recoil */
        ftMainSetStatus(
            fighter_gobj,
            SHEIK_ACTION_DSP_RECOIL,
            0.0F,
            1.0F,
            status_flags /* asm passes its a1 (0x80566acc) as the 5th arg */);

        return TRUE;
    }

    return FALSE;
}
void rmxSheikDSPAttackCollision(GObj *fighter_gobj)
{
    /* asm: 0x18 frame, no saved s0. Taking the parameter's address keeps it in its home slot (reloaded before every call)
     * instead of in s0 (which would make the frame 0x20); the stale 0x10(sp) flags word that the original
     * SheikDSP.air_to_ground_ passes to ftMainSetStatus depends on the exact frame size */
    GObj * volatile *g = &fighter_gobj;
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Check for wall contact to prime recoil */
    if (fp->coll_data.mask_prev & SHEIK_DSP_WALL_COLLISION_MASK)
    {
        fp->motion_vars.flags.flag0 = 1;
    }

    /* 2. Check for recoil initiation; if recoiling, terminate collision handling */
    /* The asm passes the leftover a1 (0x80566acc, the address of its own epilogue) through to ftMainSetStatus as the flags word */
    if (rmxSheikDSPCheckRecoil(*g, RMX_DX(0x80566acc, SRD_SHEIK_DSP_RECOIL_FLAGS)) != FALSE)
    {
        return;
    }

    /* 3. Check for ground landing transition */
    mpCommonProcFighterLanding(*g, rmxSheikDSPAirToGround);

    /* 4. Check for ledge/cliff grab (0x800DE87C) */
    if (mpCommonCheckFighterCeilHeavyCliff(*g) != FALSE)
    {
        if (ftGetStruct(*g)->coll_data.mask_stat & MAP_FLAG_CLIFF_MASK)
        {
            ftCommonCliffCatchSetStatus(*g);
        }
    }
}

// ---- pulled in: rmxSheikDSPAirToGround from src/remix/verified/sheik_dsp_air_collision.c
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#define SHEIK_ACTION_DSP_LANDING                242 /* 0x00F2: Sheik DSP_Landing */
void rmxSheikDSPAirToGround(GObj *fighter_gobj)
{
    /* the asm never initialises 0x10(sp) before ftMainSetStatus: the flags word is stack residue; 4 args here, frame padded to the asm's 0x38 */
    volatile u8 frame_pad[0x18];
    FTStruct *fp = ftGetStruct(fighter_gobj);

    frame_pad[0] = 0;
    mpCommonSetFighterGround(fp);
#ifdef PORT
    ftMainSetStatus(fighter_gobj, SHEIK_ACTION_DSP_LANDING, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
#else
    ((void (*)(GObj *, s32, f32, f32))ftMainSetStatus)(fighter_gobj, SHEIK_ACTION_DSP_LANDING, 0.0F, 1.0F);
#endif
}
