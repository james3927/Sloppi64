/* SRD twin of src/remix/hook-parents/ifCommonBattleUpdateInterfaceAll.c (written by make_twin.py).
 * source-sha256-lf: 6dd749162d04df6bee8133d4c0fa12e6c6667d403fab4df1617d57a8db461d09
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifCommonBattleUpdateInterfaceAll -> BSR's ifCommonBattleUpdateInterfaceAll through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ifCommonBattleUpdateInterfaceAll (vanilla 0x8011485C, ovl2, ROM 0x09005C, 252 bytes).
// Folded Remix 2.0.1 patch:
//   0x8011486C  FD.music_fix_ (src/FD.asm:59, fragment 0x8048AEDC, 228 B):
//               on FD stages (0x10, 0x90, 0x8F) or 1P/Remix 1P stage 0x0D (singleplayer_mode_flag 0 or 4),
//               resets timer_start on tick 0 and transitions BGM 0x18 -> 0x19 at elapsed == 0x348.
#include <if/interface.h>
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include <sys/video.h>
#include <sys/rdp.h>
#include <reloc_data.h>
#include "rmx.h"

extern u32 sIFCommonTimerStamp;
extern u32 sIFCommonTimerIsStarted;
extern u32 dSYTaskmanUpdateCount;
extern void ifCommonBattleGoUpdateInterface(void);
extern void ifCommonBattlePauseUpdateInterface(void);
extern void ifCommonBattlePauseRestoreInterfaceAll(void);
extern void ifCommonBattleEndUpdateInterface(void);
extern void ifCommonBattleBossDefeatUpdateInterface(void);
extern void ifCommonBattleSetUpdateInterface(void);
extern void ifCommonSetMaxNumGObj(void);

void rmxHP_ifCommonBattleUpdateInterfaceAll(void)
{
    u8 stage = gSCManagerBattleState->gkind;
    sb32 is_fd = ((stage == 0x10) || (stage == 0x90) || (stage == 0x8F));

    if (!is_fd)
    {
        s32 sp_flag = *(s32 *)RMX_RA(0x804EA86C);

        if (((sp_flag == 4) || (sp_flag == 0)) && (*(s8 *)RMX_DX(0x800A4AE7, &gSCManagerSceneData.spgame_stage) == 0x0D))
        {
            is_fd = TRUE;
        }
    }

    if (is_fd)
    {
        u32 cnt = dSYTaskmanUpdateCount;

        if (cnt == 0)
        {
            *(u32 *)RMX_RA(0x8048AFC0) = 0;
        }
        if (((cnt - *(u32 *)RMX_RA(0x8048AFC0)) == 0x348) && (gMPCollisionBGMDefault == 0x18))
        {
            gMPCollisionBGMCurrent = 0x19;
            gMPCollisionBGMDefault = 0x19;
            syAudioPlayBGM(0, 0x19);
        }
    }

    if (gSCManagerBattleState->game_status != nSCBattleGameStatusGo)
    {
        sIFCommonTimerIsStarted = FALSE;
    }
    else if (sIFCommonTimerIsStarted == FALSE)
    {
        sIFCommonTimerIsStarted = TRUE;
        sIFCommonTimerStamp = 0;

        sySchedulerSetTicCount(0);
    }
    switch (gSCManagerBattleState->game_status)
    {
    case nSCBattleGameStatusWait:
        gcRunAll();
        break;

    case nSCBattleGameStatusGo:
        ifCommonBattleGoUpdateInterface();
        break;

    case nSCBattleGameStatusPause:
        ifCommonBattlePauseUpdateInterface();
        break;

    case nSCBattleGameStatusUnpause:
        ifCommonBattlePauseRestoreInterfaceAll();
        break;

    case nSCBattleGameStatusEnd:
        ifCommonBattleEndUpdateInterface();
        /* fallthrough */

    case nSCBattleGameStatusBossDefeat:
        ifCommonBattleBossDefeatUpdateInterface();
        break;

    case nSCBattleGameStatusSet:
        ifCommonBattleSetUpdateInterface();
        break;
    }
    ifCommonSetMaxNumGObj();
}
