/* SRD twin of src/remix/hook-parents/ftCommonDeadCheckInterruptCommon.c (written by make_twin.py).
 * source-sha256-lf: 6c466df4fc26b8668db5a5011bdd411396c5b1ad09cf4da1d5740bfa30d9e5f0
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDeadCheckInterruptCommon -> BSR's ftCommonDeadCheckInterruptCommon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonDeadCheckInterruptCommon (vanilla 0x8013CB7C, ovl3, ROM 0x0B75BC, 996 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommondead.c, with the seven Remix 2.0.1 patches inside it
// folded in. Each patch replaces a `jal ftCommonDead*SetStatus` with `j <fragment>`:
//
//   0x8013CD64  GBowser._remix_1p_prevent_bottom_blast_zone_KO  (GBowser.asm:450)  1P team bottom: Giga Bowser (CPU, Remix 1P) is bounced back
//   0x8013CE68  BlastZone.loop_screen_bottom_                    (BlastZone.asm:322) bottom: BlastZone Warp toggle bit 2 -> warp to the top
//   0x8013CE9C  BlastZone.loop_screen_right_                     (BlastZone.asm:112) right:  toggle bit 1 -> warp to the left bound
//   0x8013CECC  BlastZone.loop_screen_left_                      (BlastZone.asm:165) left:   toggle bit 1 -> warp to the right bound
//   0x8013CF20  BlastZone.loop_screen_top_1_                     (BlastZone.asm:213) top (UpFall): toggle bit 2 -> warp to the bottom bound
//   0x8013CF30  BlastZone.loop_screen_top_2_                     (BlastZone.asm:267) top (UpStar): same
//
// The fragments use two registers the vanilla function never sets: s1 and a2, the caller's. The only caller is
// ftMainProcPhysicsMap (0x800E22F0, re-routed by HRC.turn_off_blastzones_), where s1 = fp and a2 = &fp->coll_data.pos_prev:
// a2 is the third argument of syVectorDiff3D(&fp->coll_data.pos_diff, topn_translate, &fp->coll_data.pos_prev) just
// before, and the calls in between (syVectorAdd3D, mpCollisionCheckExistLineID, mpCollisionGetSpeedLineID) leave a2
// alone except on their debug-print error paths. So the warp writes pos_prev as well as the top joint's translate.
// The caller ignores the return value (ftmain.c: `ftCommonDeadCheckInterruptCommon(fighter_gobj);`); the warp paths
// return whatever the asm left in v0, here FALSE.
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>
#include "rmx.h"

extern alSoundEffect* RMX_XN(func_800269C0_275C0)(u16);

// Remix routines (ordinary C-ABI routines in the Remix block; bound by the manifest's data_syms)
extern void rmxBlastZoneGrabReleaseCheck(FTStruct *fp);           // BlastZone.grab_release_check_
extern void rmxBlastZoneSetAerialFromGrounded(GObj *fighter_gobj); // BlastZone.set_aerial_from_grounded
extern void rmxBlastZoneResetHitboxInterpolation(GObj *fighter_gobj); // BlastZone.reset_hitbox_interpolation
extern u32 rmxToggleEntryBlastzoneWarp[];                          // Toggles.entry_blastzone_warp; [1] = current value
extern u32 rmxSinglePlayerModeFlag;                                // SinglePlayerModes.singleplayer_mode_flag

#define RMX_FTKIND_GBOWSER   0x35
#define RMX_SP_MODE_REMIX_1P 4

// sign bit of a float (the asm tests it with `lh` + `andi 0x8000`, so -0.0F counts as negative)
#define RMX_SIGN(f) (*(u16*)&(f) & 0x8000)

// Inlined via macro (not a helper call) so BlastZone.loop_screen_{right,left,top_1,top_2}_ match vanilla+Remix's
// exact -0x18 stack depth when calling BlastZone.set_aerial_from_grounded -> mpProcessUpdateMain (whose local
// `sb32 result` is uninitialized when coll_data->is_coll_end == TRUE, hit on World 1-1 s4-dead-w1r frame 815).
#define RMX_DEAD_WARP_TAIL(gobj) \
    do { \
        rmxBlastZoneGrabReleaseCheck(ftGetStruct((gobj))); \
        if (ftGetStruct((gobj))->ga == nMPKineticsGround) \
        { \
            rmxBlastZoneSetAerialFromGrounded((gobj)); \
        } \
        rmxBlastZoneResetHitboxInterpolation((gobj)); \
    } while (0)

// BlastZone.loop_screen_right_ / loop_screen_left_
#define RMX_DEAD_WARP_X(gobj, fp_, xval) \
    do { \
        f32 _wx = (xval); \
        DObjGetStruct((gobj))->translate.vec.f.x = _wx; \
        (fp_)->coll_data.pos_prev.x = _wx; \
        RMX_DEAD_WARP_TAIL((gobj)); \
    } while (0)

// BlastZone.loop_screen_top_1_ / loop_screen_top_2_
#define RMX_DEAD_WARP_TOP(gobj) \
    do { \
        f32 _wy = gMPCollisionGroundData->map_bound_bottom; \
        ftGetStruct((gobj))->coll_data.pos_prev.y = _wy; \
        DObjGetStruct((gobj))->translate.vec.f.y = _wy; \
        RMX_DEAD_WARP_TAIL((gobj)); \
    } while (0)

// GBowser._remix_1p_prevent_bottom_blast_zone_KO bounce body (in its own helper like Remix's -0x28 frame)
static void rmxHPDeadGBowserBounce(GObj *fighter_gobj, FTStruct *fp)
{
    if (RMX_BLAST_SIGN(fp->physics.vel_air.y) && (fp->coll_data.pos_prev.y <= -6464.0F))
    {
        f32 x;
        s32 lr;

        fp->physics.vel_air.y = 256.0F;
        RMX_BLAST_CLEAR();

        if (RMX_BLAST_SIGN(fp->coll_data.pos_prev.x))
        {
            lr = +1;
            x = -4576.0F;   // lui 0xC58F
        }
        else
        {
            lr = -1;
            x = 4576.0F;    // lui 0x458F
        }
        fp->coll_data.pos_prev.x = x;
        fp->lr = lr;
        mpCommonSetFighterWaitOrFall(fighter_gobj);
        func_800269C0_275C0(0x369);
    }
}

// BlastZone.loop_screen_bottom_
static void rmxHPDeadWarpBottom(GObj *fighter_gobj, FTStruct *fp)
{
    f32 y = gMPCollisionGroundData->map_bound_top;
    s32 fkind, status_id;

    fp->coll_data.pos_prev.y = y;
    DObjGetStruct(fighter_gobj)->translate.vec.f.y = y;

    status_id = fp->status_id;
    fkind = fp->fkind;

    // asm order: Yoshi 0xE3, then kinds 0x34/GBOWSER 0xE3 (A) or 0xE6 (B), then any kind 0x9F (A), then Kirby 0xE5 (B)
    if (((fkind == nFTKindYoshi) && (status_id == 0xE3)) ||
        (((fkind == 0x34) || (fkind == RMX_FTKIND_GBOWSER)) && (status_id == 0xE3)) ||
        (status_id == 0x9F))
    {
        if (fp->status_total_tics >= 250)
        {
            ftMainSetStatus(fighter_gobj, 0x1A, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
        }
    }
    else if ((((fkind == 0x34) || (fkind == RMX_FTKIND_GBOWSER)) && (status_id == 0xE6)) ||
             ((fkind == nFTKindKirby) && (status_id == 0xE5)))
    {
        ftCommonCatchCaptureSetStatusRelease(fighter_gobj);
    }
    else
    {
        rmxBlastZoneGrabReleaseCheck(fp);

        if (fp->ga == nMPKineticsGround)
        {
            rmxBlastZoneSetAerialFromGrounded(fighter_gobj);
        }
    }
    rmxBlastZoneResetHitboxInterpolation(fighter_gobj);
}

sb32 rmxHP_ftCommonDeadCheckInterruptCommon(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f *pos = &fp->joints[nFTPartsJointTopN]->translate.vec.f;

    if (fp->fkind == nFTKindBoss)
    {
        return FALSE;
    }
    if (fp->is_ignore_dead)
    {
        return FALSE;
    }
    if (fp->is_limit_map_bounds)
    {
        if (pos->y < gMPCollisionGroundData->map_bound_bottom)
        {
            pos->y = gMPCollisionGroundData->map_bound_bottom + 500.0F;

            fp->physics.vel_air.x = 0.0F;
            fp->physics.vel_air.y = 0.0F;
            fp->physics.vel_air.z = 0.0F;
        }
        else if (pos->y > gMPCollisionGroundData->map_bound_top)
        {
            pos->y = gMPCollisionGroundData->map_bound_top - 500.0F;

            fp->physics.vel_air.x = 0.0F;
            fp->physics.vel_air.y = 0.0F;
            fp->physics.vel_air.z = 0.0F;
        }
        if (pos->x > gMPCollisionGroundData->map_bound_right)
        {
            pos->x = gMPCollisionGroundData->map_bound_right - 500.0F;

            fp->physics.vel_air.x = 0.0F;
            fp->physics.vel_air.y = 0.0F;
            fp->physics.vel_air.z = 0.0F;
        }
        else if (pos->x < gMPCollisionGroundData->map_bound_left)
        {
            pos->x = gMPCollisionGroundData->map_bound_left + 500.0F;

            fp->physics.vel_air.x = 0.0F;
            fp->physics.vel_air.y = 0.0F;
            fp->physics.vel_air.z = 0.0F;
        }
        return FALSE;
    }
    else if (!(fp->is_ghost))
    {
        if ((gSCManagerBattleState->game_type == nSCBattleGameType1PGame) && (gSCManagerBattleState->players[fp->player].is_spgame_enemy != FALSE))
        {
            if (pos->y < gMPCollisionGroundData->map_bound_team_bottom)
            {
                // GBowser._remix_1p_prevent_bottom_blast_zone_KO
                if ((fp->fkind == RMX_FTKIND_GBOWSER) && (rmxSinglePlayerModeFlag == RMX_SP_MODE_REMIX_1P) &&
                    (fp->pkind != nFTPlayerKindMan))
                {
                    rmxHPDeadGBowserBounce(fighter_gobj, fp);
                    pos = &ftGetStruct(fighter_gobj)->joints[nFTPartsJointTopN]->translate.vec.f;
                    // not KO'd: carry on with the side and top checks (the asm jumps back to 0x8013CD78)
                }
                else
                {
                    ftCommonDeadDownSetStatus(fighter_gobj);

                    return TRUE;
                }
            }
            if (pos->x > gMPCollisionGroundData->map_bound_team_right)
            {
                ftCommonDeadRightSetStatus(fighter_gobj);

                return TRUE;
            }
            if (pos->x < gMPCollisionGroundData->map_bound_team_left)
            {
                ftCommonDeadLeftSetStatus(fighter_gobj);

                return TRUE;
            }
            if (pos->y > gMPCollisionGroundData->map_bound_team_top)
            {
                if (syUtilsRandFloat() < (1.0F / 6.0F))
                {
                    ftCommonDeadUpFallSetStatus(fighter_gobj);

                    return TRUE;
                }
                else ftCommonDeadUpStarSetStatus(fighter_gobj);

                return TRUE;
            }
        }
        else if (pos->y < gMPCollisionGroundData->map_bound_bottom)
        {
            if (rmxToggleEntryBlastzoneWarp[1] & 2)     // BlastZone.loop_screen_bottom_
            {
                rmxHPDeadWarpBottom(fighter_gobj, fp);

                return FALSE;
            }
            ftCommonDeadDownSetStatus(fighter_gobj);

            return TRUE;
        }
        else if (pos->x > gMPCollisionGroundData->map_bound_right)
        {
            if (rmxToggleEntryBlastzoneWarp[1] & 1)     // BlastZone.loop_screen_right_
            {
                RMX_DEAD_WARP_X(fighter_gobj, fp, gMPCollisionGroundData->map_bound_left);

                return FALSE;
            }
            ftCommonDeadRightSetStatus(fighter_gobj);

            return TRUE;
        }
        else if (pos->x < gMPCollisionGroundData->map_bound_left)
        {
            if (rmxToggleEntryBlastzoneWarp[1] & 1)     // BlastZone.loop_screen_left_
            {
                RMX_DEAD_WARP_X(fighter_gobj, fp, gMPCollisionGroundData->map_bound_right);

                return FALSE;
            }
            ftCommonDeadLeftSetStatus(fighter_gobj);

            return TRUE;
        }
        else if (pos->y > gMPCollisionGroundData->map_bound_top)
        {
            // the asm draws the random number first in both cases, then each arm's hook checks the toggle
            if (syUtilsRandFloat() < (1.0F / 6.0F))
            {
                if (rmxToggleEntryBlastzoneWarp[1] & 2) // BlastZone.loop_screen_top_1_
                {
                    RMX_DEAD_WARP_TOP(fighter_gobj);

                    return FALSE;
                }
                ftCommonDeadUpFallSetStatus(fighter_gobj);
            }
            else
            {
                if (rmxToggleEntryBlastzoneWarp[1] & 2) // BlastZone.loop_screen_top_2_
                {
                    RMX_DEAD_WARP_TOP(fighter_gobj);

                    return FALSE;
                }
                ftCommonDeadUpStarSetStatus(fighter_gobj);
            }
            return TRUE;
        }
    }
    return FALSE;
}
