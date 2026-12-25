/* SRD twin of src/remix/callee/rmxPeachNSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 695d6f13d538280adc43bf3af53c36c5a698ee1c49fc9e327e92760649d111ef
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PeachNSP.air_collision_ (0x80583F24), rmxPeachNSPAirCollision from src/remix/verified/peach_nsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeachNSPRecoilInitial from src/remix/verified/bulk204_peach.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeachNSPRecoilInitial srd_pull_rmxPeachNSPAirCollision_rmxPeachNSPRecoilInitial
#define rmxPeachNSPAirToGround srd_pull_rmxPeachNSPAirCollision_rmxPeachNSPAirToGround
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH30_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#define FTKIND_PEACH        73   /* 0x49: Princess Peach */
#define PEACH_ACTION_NSP_GROUND             223  /* 0x00DF: Peach / Polygon Peach NSP Ground */
#define KIRBY_ACTION_PEACH_NSP_GROUND       434  /* 0x01B2: Kirby copied Peach NSP Ground */
#define PEACH_NSP_PHASE_MOVE                2    /* MOVE (0x2) */
void rmxPeachNSPRecoilInitial(GObj *gobj);
extern void rmxPeachNSPShieldClangHit(GObj *fighter_gobj);
void rmxPeachNSPAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH30_H_ */
void rmxPeachNSPAirToGround(GObj *fighter_gobj)
{
    /* Stack layout is behaviour (sf-peach residue): the asm's 0x20 frame writes only ra 0x1C, the gobj in its home slot
     * and the fifth argument. Taking the parameter's address keeps the gobj in that home slot (no s0), and fp is
     * re-derived after each call as the asm does. */
    GObj *volatile *gp = (GObj *volatile *)&fighter_gobj;
    s32 status_id;

    mpCommonSetFighterGround(ftGetStruct(*gp));

    /* asm 0x80584014: only fkind 0x49 (Peach) gets 0xDF; Polygon Peach takes the other action */
    status_id = (ftGetStruct(*gp)->fkind == FTKIND_PEACH) ? PEACH_ACTION_NSP_GROUND : KIRBY_ACTION_PEACH_NSP_GROUND;

    ftMainSetStatus(*gp, status_id, (*gp)->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT);

    ftGetStruct(*gp)->proc_shield = rmxPeachNSPShieldClangHit;
    ftGetStruct(*gp)->proc_hit = rmxPeachNSPRecoilInitial;
}
void rmxPeachNSPAirCollision(GObj *fighter_gobj)
{
    /* Stack layout is behaviour (sf-peach-r1-5 f1791 residue): the asm's 0x28 frame writes only ra 0x14 and the gobj at
     * 0x18; the volatile scalars only size the frame (read, never written) and g is the gobj slot. */
    volatile s32 p0;
    volatile s32 p1;
    volatile s32 p2;
    GObj *volatile g;
    FTStruct *fp;

    (void)p0;
    (void)p1;
    (void)p2;
    g = fighter_gobj;
    /* Check landing collision and execute transition if on ground */
    if (mpCommonProcFighterLanding(fighter_gobj, rmxPeachNSPAirToGround) == FALSE)
    {
        fp = ftGetStruct(g);
        /* Only check wall collision during active movement phase */
        if (fp->motion_vars.flags.flag2 == PEACH_NSP_PHASE_MOVE)
        {
            u16 wall_flag = (fp->lr >= 0) ? MAP_FLAG_LWALL : MAP_FLAG_RWALL;

            /* asm 0x80583f54 lhu a1,0xCC: coll_data.mask_prev */
            if (fp->coll_data.mask_prev & wall_flag)
            {
                rmxPeachNSPRecoilInitial(g);
            }
        }
    }
}

// ---- pulled in: rmxPeachNSPRecoilInitial from src/remix/verified/bulk204_peach.c
#include <ft/fttypes.h>
#include <ft/ftcommon.h>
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
