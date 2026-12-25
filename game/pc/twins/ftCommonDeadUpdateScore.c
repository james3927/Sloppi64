/* SRD twin of src/remix/hook-parents/ftCommonDeadUpdateScore.c (written by make_twin.py).
 * source-sha256-lf: af837684559c34341d6a5eef2054a500c6e44af0350244e6417627b4d6eb08c4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDeadUpdateScore -> BSR's ftCommonDeadUpdateScore through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonDeadUpdateScore (vanilla 0x8013BD64, ovl3, ROM 0x0B67A4, 560 bytes).
// Folded Remix 2.0.1 patches:
//   0x8013BE44  TugOfWar.credit_stock_to_koer_ (0x80504AEC, 444 B)
//   0x8013BE84  TugOfWar.credit_stock_when_no_koer_ (0x80504CA8, 404 B)
//   0x8013BEB8  Stamina.stamina_fix_2 (0x8050D73C, 116 B)
//   0x8013BEF0, 0x8013BF48  TwelveCharBattle.update_stocks_remaining_ (0x804FD100, 284 B)
//   0x8013BF0C  Stamina.stamina_fix_5 (0x8050D7E0, 24 B)
//   0x8013BF50  SinglePlayerModes.clear_percent (0x804EFB1C, 52 B)
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>
#include "rmx.h"

extern void ifCommonPlayerDamageStartBreakAnim(FTStruct *fp);
extern void ifCommonPlayerStockMakeStockSnap(FTStruct *fp);
extern void ifCommonPlayerScoreMakeEffect(FTStruct *fp, s32 score);
extern void ifCommonBattleUpdateScoreStocks(FTStruct *fp);
extern void sc1PGameSetPlayerDefeatStats(s32 player, s32 team_order);
extern void ifCommonAnnounceEndMessage(void);
extern void ftCommonRebirthDownSetStatus(GObj *fighter_gobj);

extern u32 rmxVsModeFlag;
extern u8 RMX_XN(rmxTugTeamByPort)[];
extern s8 RMX_XN(rmxTugLastHitByPort)[];
extern u32 RMX_XN(rmxTugIs1v1);
extern void RMX_XN(rmxTugUpdatePlace)(FTStruct *koer_fp);
extern s8 RMX_XN(rmxStockPrevTable)[];
extern void RMX_XN(rmxPokemonKoSounds)(void);
extern u32 RMX_XN(rmxTwelveCbFlag);
extern u8 RMX_XN(rmxTwelveCbP1Match)[];
extern u8 RMX_XN(rmxTwelveCbP1EndingStocks)[];
extern u8 RMX_XN(rmxTwelveCbP2Match)[];
extern u32 RMX_XN(rmxTwelveCbStatus);
extern u32 RMX_XN(rmxTwelveCbCurrGame);
extern s8 RMX_XN(rmxTwelveCbStocksByPortrait)[];
extern u32 RMX_XN(rmxSpModeFlag);
extern u32 RMX_XN(rmxAllstarPercent);

static void rmxHP_tugCreditPort(SCBattleState *bs, s32 credit_port)
{
    volatile s32 pstride = RMX_PLAYER_STRIDE();
    SCPlayerData *bp = RMX_KO_CREDIT();
    FTStruct *koer_fp = ftGetStruct(bp->fighter_gobj);
    s32 sc = koer_fp->stock_count;
    s8 bsc;

    if (sc < 0xFF)
    {
        sc += 1;
    }
    koer_fp->stock_count = (s8)sc;

    bsc = (s8)(bp->stock_count + 1);
    bp->stock_count = bsc;
    RMX_KO_TUG();

    if (bsc == 0)
    {
        ftCommonRebirthDownSetStatus(koer_fp->fighter_gobj);
        rmxTugUpdatePlace(koer_fp);
    }
}

static s8 rmxHP_updateStocksRemaining(FTStruct *this_fp, s8 old_stock)
{
    s8 new_stock = (s8)(old_stock - 1);

    if (gSCManagerSceneData.scene_curr == 0x16)
    {
        u32 player = this_fp->player;

        if (RMX_KO_TWELVE())
        {
            RMX_KO_PLAYER();
            s32 rem = RMX_KO_POOL() - 1;
            u32 goff;
            RMX_KO_GAME_PTR();
            RMX_KO_END_PTR();

            RMX_KO_POOL() = rem;
            if (rem == 0)
            {
                rmxTwelveCbStatus = 2;
            }
            RMX_KO_INDEX();
            RMX_KO_MATCH();
            es = (player != 0) ? rmxTwelveCbP2Match : rmxTwelveCbP1EndingStocks;
            RMX_KO_END() = (u8)new_stock;
            RMX_KO_PORTRAIT();
        }
        else
        {
            if (gSCManagerTransferBattleState.game_rules == 5)
            {
                if (old_stock == -1)
                {
                    new_stock = old_stock;
                }
            }
            RMX_KO_STOCK();
        }
    }
    return new_stock;
}

void rmxHP_ftCommonDeadUpdateScore(FTStruct *this_fp)
{
    RMX_KO_SETUP();

    ifCommonPlayerDamageStartBreakAnim(this_fp);
    ifCommonPlayerStockMakeStockSnap(this_fp);

    gSCManagerBattleState->players[this_fp->player].falls++;

    if (gSCManagerBattleState->is_show_score)
    {
        ifCommonPlayerScoreMakeEffect(this_fp, -1);
    }
    if ((this_fp->damage_player != -1) && (this_fp->damage_player != GMCOMMON_PLAYERS_MAX))
    {
        SCBattleState *bs = gSCManagerBattleState;

        bs->players[this_fp->damage_player].score++;

        bs->players[this_fp->damage_player].total_kos_players[this_fp->player]++;

        if (rmxVsModeFlag == 5)
        {
            s32 credit_port = this_fp->damage_player;

            this_fp->shield_player = -1;
            if (this_fp->team == rmxTugTeamByPort[credit_port])
            {
                credit_port = rmxTugLastHitByPort[this_fp->team];
            }
            if (credit_port >= 0)
            {
                rmxHP_tugCreditPort(bs, credit_port);
                if (rmxTugIs1v1 == 0)
                {
                    rmxTugLastHitByPort[this_fp->player] = -1;
                }
            }
        }

        if (bs->is_show_score)
        {
            ifCommonPlayerScoreMakeEffect(ftGetStruct(bs->players[this_fp->damage_player].fighter_gobj), 1);
        }
    }
    else
    {
        if (rmxVsModeFlag == 5)
        {
            u32 p = this_fp->player;
            s8 attacker = rmxTugLastHitByPort[p];

            this_fp->shield_player = -1;
            if (rmxTugIs1v1 == 0)
            {
                rmxTugLastHitByPort[p] = -1;
            }
            if (attacker >= 0)
            {
                rmxHP_tugCreditPort(gSCManagerBattleState, attacker);
            }
        }
        gSCManagerBattleState->players[this_fp->player].total_selfdestructs++;
    }

    RMX_KO_ANNOUNCE();

    rules = gSCManagerBattleState->game_rules;
    if ((gSCManagerSceneData.scene_curr == 0x16) && (rules == 5))
    {
        rules = 3;
    }

    if (rules & SCBATTLE_GAMERULE_STOCK)
    {
        s8 new_stock;

        this_fp->stock_count--;

        new_stock = rmxHP_updateStocksRemaining(this_fp, gSCManagerBattleState->players[this_fp->player].stock_count);
        gSCManagerBattleState->players[this_fp->player].stock_count = new_stock;

        ifCommonBattleUpdateScoreStocks(this_fp);

        rules = gSCManagerBattleState->game_rules;
        if (rules == 5)
        {
            rules = 2;
        }
    }
    if (rules & SCBATTLE_GAMERULE_1PGAME)
    {
        s8 new_stock;

        this_fp->stock_count--;

        new_stock = rmxHP_updateStocksRemaining(this_fp, gSCManagerBattleState->players[this_fp->player].stock_count);
        gSCManagerBattleState->players[this_fp->player].stock_count = new_stock;

        if ((RMX_KO_ALLSTAR()) && (this_fp->pkind == nFTPlayerKindMan))
        {
            RMX_KO_PERCENT();
        }

        sc1PGameSetPlayerDefeatStats(this_fp->player, this_fp->team_order);
        rules = gSCManagerBattleState->game_rules;
    }
    if (rules & SCBATTLE_GAMERULE_BONUS)
    {
        RMX_KO_BONUS();
    }
}
