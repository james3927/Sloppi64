/* SRD twin of src/remix/hook-parents/ftCommonDamageAirCommonProcMap.c (written by make_twin.py).
 * source-sha256-lf: 8a943c03ebcf5c64991d43fced9b89d5115ec9a897c5ccf9cdbbf63c473693b9
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDamageAirCommonProcMap -> BSR's ftCommonDamageAirCommonProcMap through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonDamageAirCommonProcMap (ovl3, vanilla 0x8014093C, ROM 0x0BB37C, 128 bytes).
// Folded Remix 2.0.1 patch:
//   0x80140980  AI.random_teching_ (src/AI.asm:444, 0x80518844, 584 B + _roll_left 0x80518A8C 44 B +
//               _roll_right 0x80518AB8 44 B via tech_option_table 0x80518AE4; plus 9 inline nops
//               0x80140984..0x801409A4 = exact 10/10 ROM word-diffs):
//               handles Sandbag no-tech, Single Button Mode, CPU level>=10 / Remix 1P / Training /
//               Improved AI random/menu tech roll or in-place tech, and VsStats.tech_miss_tracker++.
// Note on live-in $s1: AI.random_teching_._fail (0x80518A34) reads `lbu t2, 0xD(s1)` (fp->player);
// closed ROM scan confirms 0 jal/j callers of 0x8014093C and only status-table proc_map entries,
// all invoked by ftMainProcPhysicsMapDefault with $s1 == fp == ftGetStruct(fighter_gobj).
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern sb32 mpCommonCheckFighterDamageCollision(GObj *fighter_gobj);
extern sb32 ftCommonWallDamageCheckGoto(GObj *fighter_gobj);
extern sb32 ftCommonPassiveStandCheckInterruptDamage(GObj *fighter_gobj);
extern sb32 ftCommonPassiveCheckInterruptDamage(GObj *fighter_gobj);
extern void ftCommonPassiveStandSetStatus(GObj *fighter_gobj, s32 status_id);
extern void ftCommonPassiveSetStatus(GObj *fighter_gobj);
extern void ftCommonDownBounceSetStatus(GObj *fighter_gobj);
extern s32 syUtilsRandIntRange(s32 range);

#ifdef PORT
#include <gm/gmremixtoggle.h>
#include <mn/mnvsmode/mnremixvsstats.h>
#include <ft/ftremix/ftremixaiteachingrules.h>
#include <ft/ftremix/ftremixairecovery.h>
#include <sc/sc1pmode/sc1premix1p.h>
#include <remix/remix_training.h>
#else
extern u32 rmxEntrySingleButtonMode[];
extern u32 rmxSinglePlayerModeFlag;
extern u32 rmxEntryImprovedAi[];
extern u32 rmxTrainingEntryTechBehavior[];
extern u32 rmxVsStatsTechMissTracker[];
extern u32 rmxTechOptionTable[];
extern u8 rmxTechRollBackward[];
extern u8 rmxTechRollForward[];
extern u8 rmxTechInPlace[];
extern u8 rmxTechRollLeft[];
extern u8 rmxTechRollRight[];
extern u8 rmxTechFailArm[];

#endif
static void rmxHP_techFail(GObj *fighter_gobj, FTStruct *fp)
{
#ifdef PORT
    mnRemixVSStatsCountTracker(fp->player, nMNRemixVSStatsTrackerTechMiss);
    ftCommonDownBounceSetStatus(fighter_gobj);
#else
    ftCommonDownBounceSetStatus(fighter_gobj);
    rmxVsStatsTechMissTracker[fp->player]++;
#endif
}

static void rmxHP_techOriginal(GObj *fighter_gobj, FTStruct *fp)
{
    if (ftCommonPassiveStandCheckInterruptDamage(fighter_gobj) != FALSE)
    {
        return;
    }
    if (ftCommonPassiveCheckInterruptDamage(fighter_gobj) != FALSE)
    {
        return;
    }
    rmxHP_techFail(fighter_gobj, fp);
}

static void rmxHP_randomTeching(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u32 sbm;
#ifdef PORT
#else
    u8 *p;
    u8 *end;
    s32 pkind;
    volatile s32 pstride = 0x74;

#endif
    if (fp->fkind == 0x3C)
    {
        rmxHP_techFail(fighter_gobj, fp);
        return;
    }
#ifdef PORT
    sbm = gmRemixToggle(single_button_mode);
#else
    sbm = rmxEntrySingleButtonMode[1];
#endif
    if (sbm != 0)
    {
        if (sbm >= 4)
        {
            sbm -= 3;
        }
        if (sbm != 3)
        {
            rmxHP_techFail(fighter_gobj, fp);
            return;
        }
    }
#ifdef PORT
    if (fp->pkind != nFTPlayerKindCom)
    {
        rmxHP_techOriginal(fighter_gobj, fp);
        return;
    }
    s32 scene = gSCManagerSceneData.scene_curr;
    if (scene != nSCKind1PTrainingMode)
    {
        if (((fp->level < 10) && !sc1PRemix1PIsActive() &&
             (ftRemixAiRecoveryIsClassicMode() || !gmRemixToggle(improved_ai))) ||
            (scene == nSCKindExplain) || (scene == nSCKindOpeningJungle))
        {
            rmxHP_techOriginal(fighter_gobj, fp);
            return;
        }
    }
    if (scene == nSCKind1PTrainingMode)
    {
        u32 opt = remix_training_get(REMIX_TRAINING_TECH);
#else
    if ((s32)fp->level < 10)
    {
        if (rmxSinglePlayerModeFlag != 4)
        {
            s8 sc = (s8)gSCManagerSceneData.scene_curr;
            if (sc == 0x36)
            {
                goto improved_ai;
            }
            if (gSCManagerBattleState->game_type == 5)
            {
                rmxHP_techOriginal(fighter_gobj, fp);
                return;
            }
            if (rmxEntryImprovedAi[1] == 0)
            {
                rmxHP_techOriginal(fighter_gobj, fp);
                return;
            }
        }
    }
    {
        s32 scu = gSCManagerSceneData.scene_curr;
        if ((scu == 0x3C) || (scu == 0x2D))
        {
            rmxHP_techOriginal(fighter_gobj, fp);
            return;
        }
    }
improved_ai:
    p = (u8 *)gSCManagerBattleState;
    end = p + 0x1D0;
    for (;;)
    {
        if ((s32)end < (s32)p)
        {
            rmxHP_techOriginal(fighter_gobj, fp);
            return;
        }
        pkind = p[0x22];
        if (pkind == 2)
        {
            p += pstride;
            continue;
        }
        if (*(GObj **)(p + 0x78) == fighter_gobj)
        {
            break;
        }
        p += pstride;
    }
    if (pkind == 0)
    {
        rmxHP_techOriginal(fighter_gobj, fp);
        return;
    }
    if ((s8)gSCManagerSceneData.scene_curr == 0x36)
    {
        u32 opt = rmxTrainingEntryTechBehavior[1];
#endif
        if (opt != 0)
        {
#ifdef PORT
#else
            u32 arm = rmxTechOptionTable[opt];
#endif
#ifdef PORT
            if (opt == FTREMIX_AI_TECH_MENU_BACKWARD)
#else
            if (arm == (u32)rmxTechRollBackward)
#endif
            {
                ftCommonPassiveStandSetStatus(fighter_gobj, 0x4A);
                return;
            }
#ifdef PORT
            if (opt == FTREMIX_AI_TECH_MENU_FORWARD)
#else
            if (arm == (u32)rmxTechRollForward)
#endif
            {
                ftCommonPassiveStandSetStatus(fighter_gobj, 0x49);
                return;
            }
#ifdef PORT
            if (opt == FTREMIX_AI_TECH_MENU_IN_PLACE)
#else
            if (arm == (u32)rmxTechInPlace)
#endif
            {
                ftCommonPassiveSetStatus(fighter_gobj);
                return;
            }
#ifdef PORT
            if (opt == FTREMIX_AI_TECH_MENU_LEFT)
#else
            if (arm == (u32)rmxTechRollLeft)
#endif
            {
                ftCommonPassiveStandSetStatus(fighter_gobj, (fp->lr == 1) ? 0x4A : 0x49);
                return;
            }
#ifdef PORT
            if (opt == FTREMIX_AI_TECH_MENU_RIGHT)
#else
            if (arm == (u32)rmxTechRollRight)
#endif
            {
                ftCommonPassiveStandSetStatus(fighter_gobj, (fp->lr == 1) ? 0x49 : 0x4A);
                return;
            }
#ifdef PORT
            if (TRUE)
#else
            if (arm == (u32)rmxTechFailArm)
#endif
            {
                rmxHP_techFail(fighter_gobj, fp);
                return;
            }
        }
    }
    {
        u32 r = (u32)syUtilsRandIntRange(100);
#ifdef PORT
        if (!fp->is_magnify_show)
        {
#else
        if ((*(s16 *)((u8 *)fp + 0x18C) & 4) == 0)
        {
#endif
            if (r < 30)
            {
                ftCommonPassiveStandSetStatus(fighter_gobj, 0x49);
                return;
            }
            if (r < 60)
            {
                ftCommonPassiveStandSetStatus(fighter_gobj, 0x4A);
                return;
            }
        }
        if (r < 90)
        {
            ftCommonPassiveSetStatus(fighter_gobj);
            return;
        }
        rmxHP_techFail(fighter_gobj, fp);
    }
}

void rmxHP_ftCommonDamageAirCommonProcMap(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if ((mpCommonCheckFighterDamageCollision(fighter_gobj) != FALSE) &&
        (ftCommonWallDamageCheckGoto(fighter_gobj) == FALSE) &&
        (fp->status_vars.common.damage.coll_mask_curr & MAP_FLAG_FLOOR))
    {
        rmxHP_randomTeching(fighter_gobj);
    }
}
