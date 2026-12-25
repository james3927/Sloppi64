/* SRD twin of src/remix/hook-parents/ftCommonDeadInitStatusVars.c (written by make_twin.py).
 * source-sha256-lf: f2826cc08e1c973feaea4064e1841121be2e087a5bf5b5f22b8a5e9c71a899c8
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDeadInitStatusVars -> BSR's ftCommonDeadInitStatusVars through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>
#include "rmx.h"

extern u32 rmxVsModeFlag;

/* Stamina.stamina_ko_prevent uses byte 13 of the incoming s1. The three
 * blast-zone callers pass the fighter struct there, Stamina.stamina_ko_
 * passes the GObj. Capture it at entry. jr ra / or v0,s1,zero */
static const u32 rmxHPReadS1Code[] = { 0x03E00008, 0x02201025 };

/* Stamina.stamina_invis_prevent skips only the invisibility store. */
static sb32 rmxKeepFighterVisible(FTStruct *fp)
{
    s32 status;
    s32 i;

    if ((gSCManagerSceneData.scene_curr != nSCKindVSBattle) ||
        (gSCManagerTransferBattleState.game_rules != 5))
    {
        return FALSE;
    }
    status = fp->status_id;
    if ((status == nFTCommonStatusDamageFlyN) || (status == nFTCommonStatusCapturePulled) ||
        (status == nFTCommonStatusCaptureWait))
    {
        return TRUE;
    }
    if ((fp->fkind == 0x4A) && ((status == 0xF2) || (status == 0xF6)))
    {
        return TRUE;
    }
    /* The branch tests the counter before its delay-slot increment. */
    i = 0;
    do
    {
        volatile s32 base = nFTCommonStatusCaptureCaptain;
        if (status == base + i)
        {
            return TRUE;
        }
    }
    while (i++ != (nFTCommonStatusThrownFoxB - nFTCommonStatusCaptureCaptain));
    return FALSE;
}

void rmxHP_ftCommonDeadInitStatusVars(GObj *volatile fighter_gobj)
{
    RMX_DEAD_CALLER();
    FTStruct *fp = ftGetStruct(fighter_gobj);
    RMX_DEAD_SETUP();

    /* KingOfTheHill.delay_respawn_ and Stamina.egg_crash_prevent. */
    wait = (rmxVsModeFlag == 3) ? 120 : FTCOMMON_DEAD_WAIT;
    if ((gSCManagerSceneData.scene_curr != nSCKindVSBattle) ||
        (gSCManagerTransferBattleState.game_rules != 5) || (fp->status_id != nFTCommonStatusYoshiEgg))
    {
        fp->status_vars.common.dead.wait = wait;
    }
    ftPhysicsStopVelAll(fighter_gobj);
    if (!rmxKeepFighterVisible(fp))
    {
        fp->is_invisible = TRUE;
    }
    fp->is_menu_ignore = TRUE;
    fp->is_playertag_hide = TRUE;
    efManagerQuakeMakeEffect(2);

    /* A repeat stamina KO skips rumble, scoring and both voice cues. */
    if ((gSCManagerTransferBattleState.game_rules == 5) &&
        (gSCManagerBattleState->players[RMX_DEAD_PORT()].stock_count == -1))
    {
        return;
    }
    ftCommonDeadUpdateRumble(fp);
    ftCommonDeadUpdateScore(fp);
    if (fp->attr->dead_fgm_ids[0] != nSYAudioFGMVoiceEnd)
    {
        ftCommonDeadAddDeadSFXSoundQueue(fp->attr->dead_fgm_ids[0]);
    }
    if (fp->attr->dead_fgm_ids[1] != nSYAudioFGMVoiceEnd)
    {
        ftCommonDeadAddDeadSFXSoundQueue(fp->attr->dead_fgm_ids[1]);
    }
}
