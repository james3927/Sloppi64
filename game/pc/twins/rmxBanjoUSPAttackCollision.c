/* SRD twin of src/remix/callee/rmxBanjoUSPAttackCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7e688f4db28ba59321360572049be5ec691d042773acf81add4d680686ffca21
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoUSP.attack_collision_ (0x80578DE8), rmxBanjoUSPAttackCollision from src/remix/verified/banjo_usp_attack_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxBanjoUSPWallSplatInitial srd_pull_rmxBanjoUSPAttackCollision_rmxBanjoUSPWallSplatInitial
#undef rmxBanjoUSPCollision
#define rmxBanjoUSPCollision srd_pull_rmxBanjoUSPAttackCollision_rmxBanjoUSPCollision
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH44_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftmario/ftmariofunctions.h>
#include <ft/ftchar/ftdonkey/ftdonkeyfunctions.h>
#include <it/itmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define BANJO_ACTION_USP_WALL_SPLAT             243 /* 0x00F3: Banjo USP Wall Splat */
#define BANJO_USP_ATTACK_MOVE                   3   /* attack_physics_.MOVE: active forward flight phase */
extern void rmxBanjoUSPWallSplatInitial(GObj *fighter_gobj, Vec3f *angles, Vec3f *pos);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH44_H_ */
#define BANJO_USP_SPLAT_Y_SPEED 5.0F /* lui at, 0x40A0 per Remix ROM 0x02D786F4 */
void rmxBanjoUSPWallSplatInitial(GObj *fighter_gobj, Vec3f *angles, Vec3f *pos)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 angle;

    ftMainSetStatus(fighter_gobj, BANJO_ACTION_USP_WALL_SPLAT, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);

    angle = RMX_CF(0x8001863C, f32 (*)(f32, f32), syUtilsArcTan2)(-angles->x, angles->y);

#ifdef PORT
    /* Size._wall_bounce reads s0, which the host receives through the owning fighter. */
    ((void (*)(Vec3f *, s32, f32, GObj *))RMX_VS(0x80505D70, srdBsrBanjoUSPWallBounce))(pos, 4, angle, fighter_gobj);
#else
    ((void (*)(Vec3f *, s32, f32))RMX_VS(0x80505D70, srdBsrBanjoUSPWallBounce))(pos, 4, angle);
#endif
    efManagerQuakeMakeEffect(2);

    fp->physics.vel_air.y = BANJO_USP_SPLAT_Y_SPEED;
    fp->physics.vel_air.x = 0.0F;
    fp->motion_vars.flags.flag0 = 0;
    fp->motion_vars.flags.flag1 = 0;
    fp->motion_vars.flags.flag2 = 0;
}
void rmxBanjoUSPCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsAir)
    {
        if ((fp->motion_vars.flags.flag1 == 0) || (fp->physics.vel_air.y >= 0.0F))
        {
            mpCommonCheckFighterProject(fighter_gobj);
        }
        else if (mpCommonCheckFighterPassCliff(fighter_gobj, ftMarioSpecialHiProcPass) != FALSE)
        {
            if (fp->coll_data.mask_stat & MAP_FLAG_CLIFF_MASK)
            {
                ftCommonCliffCatchSetStatus(fighter_gobj);
            }
            else
            {
                ftCommonLandingFallSpecialSetStatus(fighter_gobj, FALSE, 1.0028125047683716F); /* asm lui 0x3f80 + ori 0x5c29 */
            }
        }
    }
    else
    {
        mpCommonSetFighterFallOnEdgeBreak(fighter_gobj);
    }
}
void rmxBanjoUSPAttackCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Run baseline aerial Up Special collision handler */
    rmxBanjoUSPCollision(fighter_gobj);

    /* 2. Check for wall contact during active forward flight phase */
    if (fp->motion_vars.flags.flag2 == BANJO_USP_ATTACK_MOVE)
    {
        u16 wall_flag = (fp->lr >= 0) ? MAP_FLAG_LWALL : MAP_FLAG_RWALL;

        if (fp->coll_data.mask_prev & wall_flag) /* asm lhu 0xCC = mask_prev */
        {
            DObj *topn_dobj = DObjGetStruct(fighter_gobj);
            Vec3f pos;
            Vec3f *angles;

            pos.x = topn_dobj->translate.vec.f.x;
            pos.y = topn_dobj->translate.vec.f.y;
            pos.z = 0.0F;

            angles = (fp->lr >= 0)
                ? &fp->coll_data.lwall_angle
                : &fp->coll_data.rwall_angle;

            /* Transition to wall splat action and trigger impact effects */
            rmxBanjoUSPWallSplatInitial(fighter_gobj, angles, &pos);

            /* Align model rotation to match wall surface angle */
            topn_dobj = DObjGetStruct(fighter_gobj);
            topn_dobj->rotate.vec.f.x = angles->y; /* asm sw 0x30(dobj) = rotate.vec.f.x */
        }
    }
}
