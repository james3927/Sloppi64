/* SRD twin of src/remix/hook-parents/ifCommonBattleUpdateScoreStocks.c (written by make_twin.py).
 * source-sha256-lf: 258d7722ef91d75cfb963130edcfb0bb5f02fb0c0e58c5ab06bce1d3fe4e13e3
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifCommonBattleUpdateScoreStocks -> BSR's ifCommonBattleUpdateScoreStocks through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>
#include "rmx.h"

extern s32 sIFCommonBattlePlace;
extern u16 dIFCommonAnnounceDefeatedVoiceIDs[];
extern u8 rmxSceneCurr;
extern u8 rmxTransferGameRules;
RMX_PORT_TABLE(u32, rmxStaminaPercentPort);

void rmxHP_ifCommonBattleUpdateScoreStocks(FTStruct *fp)
{
    s32 teammates_remain;
    s32 current_team;
    s32 team;
    s32 i;
    s32 old_pkind;

    team = fp->team;

    for (i = teammates_remain = 0; i < ARRAY_COUNT(gSCManagerBattleState->players); i++)
    {
        if (gSCManagerBattleState->players[i].pkind == nFTPlayerKindNot)
        {
            continue;
        }

        switch (gSCManagerBattleState->is_team_battle)
        {
            case FALSE:
                current_team = i;
                break;
            case TRUE:
                current_team = gSCManagerBattleState->players[i].team;
                break;
        }

        if ((current_team == team) && (gSCManagerBattleState->players[i].stock_count != -1))
        {
            teammates_remain++;
        }
    }

    if (teammates_remain == 0)
    {
        switch (gSCManagerBattleState->is_team_battle)
        {
            case FALSE:
                gSCManagerBattleState->players[team].place = sIFCommonBattlePlace;
                break;
            case TRUE:
                for (i = 0; i < ARRAY_COUNT(gSCManagerBattleState->players); i++)
                {
                    if ((gSCManagerBattleState->players[i].pkind != nFTPlayerKindNot)
                        && (gSCManagerBattleState->players[i].team == team))
                    {
                        gSCManagerBattleState->players[i].place = sIFCommonBattlePlace;
                    }
                }
                break;
        }

        if (!((rmxTransferGameRules == 5) && (RMX_PORT_VALUE(rmxStaminaPercentPort, fp->player) != 0)))
        {
            sIFCommonBattlePlace--;
            if (sIFCommonBattlePlace == 0)
            {
                ifCommonAnnounceEndMessage();
            }
        }
    }

    if ((sIFCommonBattlePlace != 0) && (fp->stock_count == -1))
    {
        old_pkind = fp->pkind;
        if ((rmxSceneCurr == 22) && (rmxTransferGameRules == 5))
        {
            *(u8 *)(RMX_AS(fp, 0x23, pkind, 0)) = 5;
        }

        if (old_pkind == nFTPlayerKindMan)
        {
            ftPublicDefeatedAddID(dIFCommonAnnounceDefeatedVoiceIDs[fp->player]);
        }
        else
        {
            ftPublicDefeatedAddID(nSYAudioVoiceAnnounceComputerPlayer);
        }

        ftPublicDefeatedAddID(nSYAudioVoiceAnnounceDefeated);
    }
}
