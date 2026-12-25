/* SRD twin of src/remix/hook-parents/ftFoxSpecialAirHiProcMap.c (written by make_twin.py).
 * source-sha256-lf: a0aba7972a8143ce31d2418a08e09b7dff19d85f03e41ea6a417bf85dc4fce94
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftFoxSpecialAirHiProcMap -> BSR's ftFoxSpecialAirHiProcMap through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftFoxSpecialAirHiProcMap (vanilla 0x8015C29C, ovl3, ROM 0x0D6CDC, 464 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftchar/ftfox/ftfoxspecialhi.c, with the one Remix 2.0.1 patch folded in:
//
//   0x8015C2C0  Slippy.usp_collision_patch_  (src/Slippy/Slippy.asm:516, fragment 0x8057797C, 96 bytes)
//       Replaces `jal mpCommonCheckFighterPass` (delay slot `sw a0, 0x20(sp)` kept). For Slippy (fkind 0x43, read
//       from `lw t6, 8(s0); ori at, r0, 0x43`) it calls mpCommonCheckFighterPassCliff (0x800DE798) with the same
//       a0/a1 instead; on a nonzero result with coll_data.mask_stat (FTStruct + 0xD2) & 0x3000 (MAP_FLAG_CLIFF_MASK)
//       it calls ftCommonCliffCatchSetStatus (0x80144C24) and returns through this function's own epilogue
//       (lw ra 0x1C / lw s0 0x18 / addiu sp 0x20). Otherwise the call's result feeds the vanilla floor check
//       (j back to 0x8015C2C8). Every other fighter runs the original mpCommonCheckFighterPass call.
//
// s0 is this function's own fp (set at 0x8015C2A8), and the early return uses this function's 0x20 frame, so the
// fragment folds alone. No other Remix j/jal targets the parent's interior (scan of 0x02C00000..+4 MB: only the
// fragment's j-back to 0x8015C2C8).
#include <ft/fighter.h>
#include <ft/ftchar/ftfox/ftfox.h>
#include "rmx.h"

#define RMX_FTKIND_SLIPPY 0x43

void rmxHP_ftFoxSpecialAirHiProcMap(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u16 mask;
    sb32 is_coll;

    fp->status_vars.fox.specialhi.pass_timer++;

    if (fp->fkind == RMX_FTKIND_SLIPPY)                  // Slippy.usp_collision_patch_
    {
        is_coll = mpCommonCheckFighterPassCliff(fighter_gobj, ftFoxSpecialHiProcPass);

        if ((is_coll != FALSE) && (fp->coll_data.mask_stat & MAP_FLAG_CLIFF_MASK))
        {
            ftCommonCliffCatchSetStatus(fighter_gobj);
            return;
        }
    }
    else is_coll = mpCommonCheckFighterPass(fighter_gobj, ftFoxSpecialHiProcPass);   // _original

    if (is_coll != FALSE)
    {
        mask = (fp->coll_data.mask_prev ^ fp->coll_data.mask_curr) & fp->coll_data.mask_curr & MAP_FLAG_FLOOR;

        if (!(mask & MAP_FLAG_FLOOR) || (lbCommonCheckAdjustSim2D(&fp->physics.vel_air, &fp->coll_data.floor_angle, FTFOX_FIREFOX_BOUND_ANGLE) == FALSE))
        {
            if (syVectorAngleDiff3D(&fp->coll_data.floor_angle, &fp->physics.vel_air) > F_CST_DTOR32(110.0F)) // 1.9198622F
            {
                ftFoxSpecialAirHiBoundSetStatus(fighter_gobj);
            }
            else ftFoxSpecialHiEndSetStatus(fighter_gobj);

            return;
        }
        goto coll_end;
    }
    mask = (fp->coll_data.mask_prev ^ fp->coll_data.mask_curr) & fp->coll_data.mask_curr & (MAP_FLAG_CEIL | MAP_FLAG_RWALL | MAP_FLAG_LWALL);

    if (mask & MAP_FLAG_CEIL)
    {
        if (lbCommonCheckAdjustSim2D(&fp->physics.vel_air, &fp->coll_data.ceil_angle, FTFOX_FIREFOX_BOUND_ANGLE) != FALSE)
        {
            goto coll_end;
        }
    }
    else if (mask & MAP_FLAG_LWALL)
    {
        if (lbCommonCheckAdjustSim2D(&fp->physics.vel_air, &fp->coll_data.lwall_angle, FTFOX_FIREFOX_BOUND_ANGLE) != FALSE)
        {
            goto coll_end;
        }
    }
    else if ((mask & MAP_FLAG_RWALL) && (lbCommonCheckAdjustSim2D(&fp->physics.vel_air, &fp->coll_data.rwall_angle, FTFOX_FIREFOX_BOUND_ANGLE) != FALSE))
    {
    coll_end:
        fp->lr = (fp->physics.vel_air.x >= 0.0F) ? +1 : -1;

        fp->joints[nFTPartsJointTopN]->rotate.vec.f.y = fp->lr * F_CST_DTOR32(90.0F);

        fp->status_vars.fox.specialhi.angle = syUtilsArcTan2(fp->physics.vel_air.y, fp->physics.vel_air.x * fp->lr);

        ftFoxSpecialHiUpdateModelPitch(fighter_gobj);
    }
}
