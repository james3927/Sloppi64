/* SRD twin of src/remix/hook-parents/ftCommonDeadUpFallProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: 117016670ae6efa3592ba55a8aaf79d8953933d0fe74847942b5d99fbb9ab28a
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDeadUpFallProcUpdate -> BSR's ftCommonDeadUpFallProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonDeadUpFallProcUpdate (ft/ftcommon/ftcommondead.c, ovl3 vram 0x8013C80C, rom 0x0B724C, 672 bytes).
// Folds Remix 2.0.1 hook:
//   0x8013C9B8 j 0x8050D640 Stamina.stamina_ko_prevent_front (96 B; src/Stamina.asm:787)
//     Replaces `jal ftCommonDeadUpdateRumble; lw a0, 0x1C(sp)` (the delay slot becomes `li a1, 5`).
//     In a stamina match (Stamina.VS_MODE byte 0x800A4D0B == 5) a fighter whose battle-state stock byte is already -1
//     (KO'd at 0 HP) skips the rumble, the three hide flags and ftCommonDeadUpdateScore: j 0x8013C9EC.
//     Otherwise the original call runs in the fragment and it returns to 0x8013C9C0.
//
// Register contract (read from the ROM, 0x8013C99C..0x8013C9F8 and 0x8050D640..0x8050D69C):
//   The fragment reads a1 (= 5, set by the patched delay slot) and 0x1C(sp) (= fp, stored by the parent at 0x8013C9A0,
//   in the delay slot of the ftPhysicsStopVelAll call). It writes a0, a1, a2 only; the parent reloads a0/a2 from
//   0x1C(sp) on both return paths (0x8013C9C0, 0x8013C9F4), so nothing is live out. No caller live-in.
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>
#include "rmx.h"

extern void ftCommonDeadUpdateRumble(FTStruct *this_fp);
extern void ftCommonDeadUpdateScore(FTStruct *this_fp);
extern void ftCommonDeadAddDeadSFXSoundQueue(u16 sfx_id);
extern void ftCommonDeadCheckRebirth(GObj *fighter_gobj);

#define RMX_VS_MODE          (gSCManagerTransferBattleState.game_rules)  // Stamina.VS_MODE byte (0x800A4D0B)
#define RMX_VS_MODE_STAMINA  5                                           // Stamina.STAMINA_MODE

void rmxHP_ftCommonDeadUpFallProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 sfx_id;

    switch (fp->motion_vars.flags.flag1)
    {
    case 1:
        if (DObjGetStruct(fighter_gobj)->translate.vec.f.y < gMPCollisionGroundData->map_bound_bottom)
        {
            fp->physics.vel_air.y = 0.0F;
        }
        break;

    default:
        break;
    }
    if (fp->status_vars.common.dead.wait != 0)
    {
        fp->status_vars.common.dead.wait--;
    }
    if (fp->status_vars.common.dead.wait == 0)
    {
        switch (fp->motion_vars.flags.flag1)
        {
        case 0:
            fp->physics.vel_air.y = (gMPCollisionGroundData->camera_bound_bottom - DObjGetStruct(fighter_gobj)->translate.vec.f.y) / FTCOMMON_DEADUP_WAIT;

            DObjGetStruct(fighter_gobj)->translate.vec.f.z = CObjGetStruct(gGMCameraGObj)->vec.eye.z - 3000.0F;

            if (DObjGetStruct(fighter_gobj)->translate.vec.f.z < 2000.0F)
            {
                DObjGetStruct(fighter_gobj)->translate.vec.f.z = 2000.0F;
            }
            DObjGetStruct(fighter_gobj)->translate.vec.f.x = CObjGetStruct(gGMCameraGObj)->vec.eye.x;
            DObjGetStruct(fighter_gobj)->translate.vec.f.y = CObjGetStruct(gGMCameraGObj)->vec.eye.y + 3000.0F;

            if (DObjGetStruct(fighter_gobj)->translate.vec.f.y > gMPCollisionGroundData->map_bound_top)
            {
                DObjGetStruct(fighter_gobj)->translate.vec.f.y = gMPCollisionGroundData->map_bound_top;
            }
            fp->status_vars.common.dead.wait = FTCOMMON_DEADUP_WAIT;

            fp->motion_vars.flags.flag1++;
            break;

        case 1:
            ftPhysicsStopVelAll(fighter_gobj);
            ifScreenFlashSetColAnimID(nGMColAnimScreenFlashDeadExplode, 0);
            efManagerQuakeMakeEffect(2);

            // Stamina.stamina_ko_prevent_front (0x8050D640): lbu a2, VS_MODE; bne a1(5), a2, _end;
            // lb a1, 0x2B(battle_state + fp->player * 0x74); bne a1, -1, _end; j 0x8013C9EC
            if ((RMX_VS_MODE != RMX_VS_MODE_STAMINA) || (gSCManagerBattleState->players[fp->player].stock_count != -1))
            {
                // _end (0x8050D690): jal ftCommonDeadUpdateRumble; lw a0, 0x1C(sp); j 0x8013C9C0
                ftCommonDeadUpdateRumble(fp);

                fp->is_playertag_hide = TRUE;
                fp->is_invisible = TRUE;
                fp->is_menu_ignore = TRUE;

                ftCommonDeadUpdateScore(fp);
            }
            if 
            (
                ((gSCManagerBattleState->gkind >= nGRKindBonus1Start) && (gSCManagerBattleState->gkind <= nGRKindBonus1End)) ||
                ((gSCManagerBattleState->gkind >= nGRKindBonus2Start) && (gSCManagerBattleState->gkind <= nGRKindBonus2End))
            )
            {
                sfx_id = nSYAudioFGMDeadExplodeS;
            }
            else sfx_id = nSYAudioFGMDeadExplodeL;

            ftCommonDeadAddDeadSFXSoundQueue(sfx_id);

            if (fp->attr->dead_fgm_ids[0] != nSYAudioFGMVoiceEnd)
            {
                ftCommonDeadAddDeadSFXSoundQueue(fp->attr->dead_fgm_ids[0]);
            }
            if (fp->attr->dead_fgm_ids[1] != nSYAudioFGMVoiceEnd)
            {
                ftCommonDeadAddDeadSFXSoundQueue(fp->attr->dead_fgm_ids[1]);
            }
            fp->status_vars.common.dead.wait = FTCOMMON_DEAD_WAIT;
            fp->motion_vars.flags.flag1++;
            break;

        case 2:
            ftCommonDeadCheckRebirth(fighter_gobj);
            break;

        default:
            break;
        }
    }
}
