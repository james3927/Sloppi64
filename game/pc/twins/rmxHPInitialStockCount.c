/* SRD twin of pc/callee/rmxHPInitialStockCount.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 05695b97836398775c175bc5391c84f3d565328948ee6e9b5fe0e2a51369a57a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
/* StockMode.set_initial_stock_count_ (0x8050CD60), extracted from
 * src/remix/hook-parents/scVSBattleStartBattle.c. The static helper is
 * external here so its IDO body can be compared independently. */
#ifndef PORT
#include <sc/scene.h>
extern s32 rmxVsModeFlag;                       // VsRemixMenu.vs_mode_flag
extern s32 rmxStockModeTable[];                 // StockMode.stockmode_table
extern u8 rmxStockCountTable[];                 // StockMode.stock_count_table
extern s8 rmxPreviousStockCountTable[];         // StockMode.previous_stock_count_table
extern s8 rmxInitialPreviousStockCountTable[];  // StockMode.initial_previous_stock_count_table
extern u8 rmxInitialStockCountTable[];          // StockMode.initial_stock_count_table
extern s32 rmxTwelveCbFlag;                     // TwelveCharBattle.twelve_cb_flag
extern u8 rmxTwelveCbP1Match[];                 // TwelveCharBattle.config.p1.match
extern u8 rmxTwelveCbP2Match[];                 // TwelveCharBattle.config.p2.match
extern s32 rmxTwelveCbCurrentGame;              // TwelveCharBattle.config.current_game
extern u8 rmxTwelveCbStocksByPortrait[];        // TwelveCharBattle.config.stocks_by_portrait_id

#define RMX_VSMODE_TUG_OF_WAR   5               // VsRemixMenu.mode.TUG_OF_WAR
#define RMX_STOCKMODE_LAST      1               // StockMode.mode.LAST
#else
#include <gm/gmremixmode.h>
#include <gm/gmremixpanel.h>
#include <gm/gmremixtwelvecb.h>
#include <mn/mnvsmode/mnremixvsmode.h>
#endif
#include "rmx.h"

#ifdef PORT
/* The helper takes the caller's stock count and private Last tables.
 * The IDO labels have narrower storage and are not host table addresses. */
#undef rmxTwelveCbFlag
#undef rmxInitialPreviousStockCountTable
#undef rmxVsModeFlag
#define rmxTwelveCbFlag twelve
#define rmxPreviousStockCountTable previous
#define rmxInitialPreviousStockCountTable initial_previous
#define rmxVsModeFlag gmRemixModeGet()
#define RMX_VSMODE_TUG_OF_WAR MNREMIX_VSMODE_TUG_OF_WAR
#define RMX_STOCKMODE_LAST 1
#endif

#ifdef PORT
s32 rmxHPInitialStockCount(s32 player, s32 match_stocks, s32 *previous, s32 *initial_previous)
#else
s32 rmxHPInitialStockCount(s32 player)
#endif
{
#ifdef PORT
    sb32 twelve = gmRemixTwelveCBIsActive();
#else
    u8 *queue;
#endif
    s32 stock;
    s32 mode;
    s32 prev;

    if (rmxTwelveCbFlag == 0)
    {
#ifdef PORT
        stock = match_stocks;
#else
        stock = gSCManagerBattleState->stocks;
#endif
    }
    else
    {
#ifdef PORT
        /* The host has already applied the queue and portrait rules. */
        stock = gmRemixTwelveCBGetStocks(player, match_stocks);
#else
        queue = (player != 0) ? rmxTwelveCbP2Match : rmxTwelveCbP1Match;

        // the first game reads as -1: stocks by portrait
        if (rmxTwelveCbCurrentGame < 0)
        {
            stock = rmxTwelveCbStocksByPortrait[queue[3]];
        }
        else
        {
            queue += rmxTwelveCbCurrentGame * 8;    // previous match
            stock = (s8)queue[2];                   // remaining stocks, -1 if defeated

            if (stock <= 0)
            {
                queue += 8;
                stock = rmxTwelveCbStocksByPortrait[queue[3]];  // portrait of the current match
            }
        }
#endif
    }
    // StockMode.set_initial_stock_count_
    if (rmxTwelveCbFlag == 0)
    {
#ifdef PORT
        mode = gmRemixPanel(STOCK_MODE, player);
        if (mode != 1 && mode != 2)
        {
            mode = 0;
        }
#else
        mode = rmxStockModeTable[player];
#endif

        if (mode != 0)
        {
            if (mode != RMX_STOCKMODE_LAST)
            {
                // manual
#ifdef PORT
                s32 manual = gmRemixPanel(STOCK_COUNT, player);
                if (manual >= 0 && manual < stock)
                {
                    stock = manual;
                }
#else
                if ((u32)rmxStockCountTable[player] < (u32)stock)
                {
                    stock = rmxStockCountTable[player];
                }
#endif
            }
            else
            {
                prev = rmxPreviousStockCountTable[player];
                rmxInitialPreviousStockCountTable[player] = prev;

                if (prev < 0)
                {
                    rmxPreviousStockCountTable[player] = stock;
                }
                else if (rmxVsModeFlag == RMX_VSMODE_TUG_OF_WAR)
                {
                    stock = prev;
                }
#ifdef PORT
                else if (prev < stock)
#else
                else if ((u32)prev < (u32)stock)
#endif
                {
                    stock = prev;
                }
            }
        }
    }
#ifndef PORT
    rmxInitialStockCountTable[player] = stock;
#endif
    /* gmRemixStockModeBeginMatch stores the returned count before Stamina. */

    return stock;
}
