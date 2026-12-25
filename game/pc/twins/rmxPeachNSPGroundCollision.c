/* SRD twin of src/remix/callee/rmxPeachNSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 56d8f8ec56c7021291de8a2076893d11c8b305fdb6a175d7415bc39e2259d374
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PeachNSP.ground_collision_ (0x80583EC4), rmxPeachNSPGroundCollision from src/remix/verified/peach_nsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeachNSPRecoilInitial from src/remix/verified/bulk204_peach.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeachNSPRecoilInitial srd_pull_rmxPeachNSPGroundCollision_rmxPeachNSPRecoilInitial
#define rmxPeachNSPGroundToAir srd_pull_rmxPeachNSPGroundCollision_rmxPeachNSPGroundToAir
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
#define FTKIND_PEACH       73   /* 0x49: Princess Peach */
#define PEACH_ACTION_NSP_AIR                224  /* 0x00E0: Peach / Polygon Peach NSP Air */
#define KIRBY_ACTION_PEACH_NSP_AIR          435  /* 0x01B3: Kirby copied Peach NSP Air */
#define PEACH_NSP_PHASE_MOVE                2    /* MOVE */
void rmxPeachNSPRecoilInitial(GObj *gobj);
extern void rmxPeachNSPShieldClangHit(GObj *fighter_gobj);
void rmxPeachNSPGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH26_H_ */
void rmxPeachNSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Set aerial kinetic state */
    mpCommonSetFighterAir(fp);

    /* Determine character-specific aerial status ID */
    status_id = (fp->fkind == FTKIND_PEACH) /* asm: only fkind 0x49; Polygon Peach takes the other action */
        ? PEACH_ACTION_NSP_AIR
        : KIRBY_ACTION_PEACH_NSP_AIR;

    /* Transition action preserving animation frame, color animation, and hitboxes */
    ftMainSetStatus(
        fighter_gobj,
        status_id,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT);

    /* Re-attach shield clang and hit callbacks */
    fp->proc_shield = rmxPeachNSPShieldClangHit;
    fp->proc_hit = rmxPeachNSPRecoilInitial;
}
void rmxPeachNSPGroundCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check floor collision and slide-off */
    if (mpCommonProcFighterOnFloor(fighter_gobj, rmxPeachNSPGroundToAir) != FALSE)
    {
        /* Only check wall collision during active movement phase */
        if (fp->motion_vars.flags.flag2 == PEACH_NSP_PHASE_MOVE)
        {
            u16 wall_flag = (fp->lr >= 0) ? MAP_FLAG_LWALL : MAP_FLAG_RWALL;

            /* If colliding with a wall in facing direction, initiate recoil bounce */
            if (fp->coll_data.mask_prev & wall_flag) /* asm lhu 0xCC = mask_prev */
            {
                rmxPeachNSPRecoilInitial(fighter_gobj);
            }
        }
    }
}

// ---- pulled in: rmxPeachNSPRecoilInitial from src/remix/verified/bulk204_peach.c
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_PEACH_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
void rmxPeachNSPRecoilInitial(GObj *gobj)
{
    FTStruct *fp = (FTStruct *)RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    s32 status;
    union
    {
        u32 u;
        f32 f;
    } recoil_x;

    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0)
    {
        mpCommonSetFighterAir(fp);
    }
    fp = (FTStruct *)RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    if (RMX_AM(RMX_FP_S32, fp, 0x08, fkind) == 0x49)
    {
        status = 0xE1;
    }
    else
    {
        status = 0x1B4;
    }
    ftMainSetStatus(gobj, status, 0.0F, 1.0F, 0);
    fp = (FTStruct *)RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    recoil_x.u = 0xC2080000;
    RMX_AM(RMX_PEACH_F32, fp, 0x48, physics.vel_air.x) = recoil_x.f * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
    RMX_AM(RMX_FP_U32, fp, 0x4C, physics.vel_air.y) = 0x42200000;
}
