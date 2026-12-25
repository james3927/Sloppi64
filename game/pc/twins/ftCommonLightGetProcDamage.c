/* SRD twin of src/remix/hook-parents/ftCommonLightGetProcDamage.c (written by make_twin.py).
 * source-sha256-lf: ce86747fdac25e2bc89554af87e903fe5eea8facdec9ce477605dc0eba6cb5de
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonLightGetProcDamage -> BSR's ftCommonLightGetProcDamage through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonLightGetProcDamage (ovl3 0x80145BE4, ROM 0x0C0624, 324 bytes).
// Folds all 3 Remix hooks + 1 inline delay-slot patch (exact 4/4 ROM word-diffs) + table_frag Item.Dango.pickup_main_:
//   0x80145C14  Item.item_pickup_check_ (jal 0x804450E0, 48 B):
//               for custom consumable items (ip->kind >= 45), dispatches to Item.item_pickup_table[kind - 45].
//               Folds Item.Dango.pickup_main_ (0x80449AC8, 16 B in table_frags) so Dango (heal 10) executes
//               the folded C Crash.crash_eat_sfx directly instead of jumping back to ROM 0x80145C40.
//   0x80145C44  Crash.crash_eat_sfx (j 0x80582F84, 60 B):
//               when Crash (fkind == 0x48) eats a Tomato or Dango, plays SFX 0x5BF (1471) before healing.
//   0x80145CA4  SinglePlayerModes.heart_counter (j 0x804F04B0, 72 B; delay li a1, 5):
//               in All-Star (singleplayer_mode_flag == 5) rest stage (spgame_stage == 0),
//               increments SinglePlayerModes.allstar_hearts when eating a Heart Container.
// ABI note: other Item.item_pickup_table[] handlers (CloakingDevice, Lightning, etc.) store a2/a3 to
// 24(sp)/28(sp) and jump into vanilla 0x80145C4C -> lw ra, 20(sp); addiu sp, sp, 32; jr ra. Keeping
// `FTStruct *volatile fp` preserves the exact vanilla -0x20 stack frame (`addiu sp, sp, -32; sw ra, 20(sp)`,
// 0 $s-regs) and passes (a0=fp, a2=item_gobj, a3=fp).
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include "rmx.h"

extern void ftParamSetHealDamage(FTStruct *fp, s32 heal);
extern void itMainDestroyItem(GObj *item_gobj);
extern void RMX_XN(func_800269C0_275C0)(u16 sfx_id);
extern u8 gSC1PGameBonusTomatoCount;
extern u8 gSC1PGameBonusHeartCount;

extern void (*RMX_XN(rmxItemPickupTable)[])(FTStruct *, s32, GObj *, FTStruct *);
extern void RMX_XN(rmxDangoPickupMain)(FTStruct *, s32, GObj *, FTStruct *);
extern u32 RMX_XN(rmxSinglePlayerModeFlag);
extern u32 RMX_XN(rmxAllStarHeartCount);

// 0x80145BE4
void rmxHP_ftCommonLightGetProcDamage(GObj *fighter_gobj)
{
    FTStruct *volatile fp = ftGetStruct(fighter_gobj);
    GObj *item_gobj = fp->item_gobj;

    if (item_gobj != NULL)
    {
        ITStruct *ip = itGetStruct(item_gobj);

        if (ip->type == nITTypeConsume)
        {
            if (RMX_CONSUME_CUSTOM())
            {
                RMX_CONSUME_LOOKUP();
                if (RMX_CONSUME_OTHER())
                {
                    RMX_CONSUME_CALL();
                    return;
                }
                if (fp->fkind == 0x48)
                {
                    func_800269C0_275C0(0x5BF);
                    fp = ftGetStruct(fighter_gobj);
                    item_gobj = fp->item_gobj;
                }
                ftParamSetHealDamage(fp, 10);
                itMainDestroyItem(item_gobj);

                if ((gSCManagerBattleState->game_type == nSCBattleGameType1PGame) && (fp->player == gSCManagerSceneData.player) && (gSC1PGameBonusTomatoCount < U8_MAX))
                {
                    gSC1PGameBonusTomatoCount++;
                }
                return;
            }
            switch (ip->kind)
            {
            case nITKindTomato:
                if (fp->fkind == 0x48)
                {
                    func_800269C0_275C0(0x5BF);
                    fp = ftGetStruct(fighter_gobj);
                    item_gobj = fp->item_gobj;
                }
                ftParamSetHealDamage(fp, ITTOMATO_DAMAGE_HEAL);
                itMainDestroyItem(item_gobj);

                if ((gSCManagerBattleState->game_type == nSCBattleGameType1PGame) && (fp->player == gSCManagerSceneData.player) && (gSC1PGameBonusTomatoCount < U8_MAX))
                {
                    gSC1PGameBonusTomatoCount++;
                }
                break;

            case nITKindHeart:
                RMX_CONSUME_HEART()
                ftParamSetHealDamage(fp, ITHEART_DAMAGE_HEAL);
                itMainDestroyItem(item_gobj);

                if ((gSCManagerBattleState->game_type == nSCBattleGameType1PGame) && (fp->player == gSCManagerSceneData.player) && (gSC1PGameBonusHeartCount < U8_MAX))
                {
                    gSC1PGameBonusHeartCount++;
                }
                RMX_CONSUME_END();

            case nITKindHammer:
                fp->hammer_tics = ITHAMMER_TIME;

                ftParamTryPlayItemMusic(nSYAudioBGMHammer);
                break;

            default:
                break;
            }
        }
    }
}
