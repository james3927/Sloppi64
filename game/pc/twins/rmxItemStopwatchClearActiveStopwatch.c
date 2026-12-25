/* SRD twin of pc/callee/rmxItemStopwatchClearActiveStopwatch.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6f977683639d811debe5ad2c4681e7cb98e38e371b081a0af279ff35b474e133
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.Stopwatch.clear_active_stopwatch_ (0x80452758), rmxItemStopwatchClearActiveStopwatch from src/remix/verified/b2_129_item_clear_active_stopwatch.c.
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>

#ifdef PORT
#include <if/ifremixrectangle.h>
extern void srdBsrStopwatchClearTimers(void);
extern void *rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchWatchGObj(void);
extern void *rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchEngineTimer(void);
extern void *rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchBgGObj(void);
extern void *rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchWatchSpeed(void);
extern void *rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchIsFastRoll(void);
extern void *rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchProjectileLimit(void);
extern void *rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchFunctionAbbr(void);
extern void *rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchIsPlayerAffected(void);
extern void *rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchIsEndSfxPlaying(void);

/* The native speed byte and physics flag are read even when no watch exists. */
#define WATCH_SPEED (*(u8 *)rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchWatchSpeed())
#define WATCH_ABBR (*(sb32 *)rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchFunctionAbbr())
#else
extern u8 rmxStopwatchWatchRoutine[]; /* 0x80452804 (Item.Stopwatch.watch_routine_) */
extern u8 rmxStopwatchEngineSpeedTimer[]; /* 0x80452800 (Item.Stopwatch.engine_speed_timer) */
extern u8 rmxStopwatchClockedOutPlayers[]; /* 0x80452808 (Item.Stopwatch.clocked_out_players_) */
extern u8 rmxStopwatchBackfireBgObject[]; /* 0x80452828 (Item.Stopwatch.backfire_bg_object) */
extern u8 rmxStopwatchWatchSpeedFlag[]; /* 0x804527F0 (Item.Stopwatch.watch_speed_flag) */
extern u8 rmxStopwatchFastOrSlow[]; /* 0x804527F4 (Item.Stopwatch.fast_or_slow_) */
extern u8 rmxStopwatchProjectileIdSpeedLimit[]; /* 0x804527FC (Item.Stopwatch.projectile_ID_speed_limit) */
extern u8 rmxStopwatchFunctionAbbr[]; /* 0x804527F8 (Item.Stopwatch.function_abbr) */
extern u8 rmxStopwatchPlayerAffected[]; /* 0x804527F3 (Item.Stopwatch.player_affected) */
extern u8 rmxStopwatchWatchEndFgmPlaying[]; /* 0x804527F2 (Item.Stopwatch.watch_end_FGM_playing) */

#define WATCH_SPEED rmxStopwatchWatchSpeedFlag[0]
#define WATCH_ABBR (*(s32 *)rmxStopwatchFunctionAbbr)
#endif
#include "rmx.h"

void rmxItemStopwatchClearActiveStopwatch(void)
{
#ifdef PORT
    *(GObj **)rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchWatchGObj() = NULL;
    *(s32 *)rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchEngineTimer() = 0;
    srdBsrStopwatchClearTimers();
    *(GObj **)rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchBgGObj() = NULL;
#else
    *(s32 *)rmxStopwatchWatchRoutine = 0;
    *(s32 *)rmxStopwatchEngineSpeedTimer = 0;
    *(s32 *)(rmxStopwatchClockedOutPlayers + 0x00) = 0;
    *(s32 *)(rmxStopwatchClockedOutPlayers + 0x04) = 0;
    *(s32 *)(rmxStopwatchClockedOutPlayers + 0x08) = 0;
    *(s32 *)(rmxStopwatchClockedOutPlayers + 0x0C) = 0;
    *(s32 *)(rmxStopwatchClockedOutPlayers + 0x10) = 0;
    *(s32 *)(rmxStopwatchClockedOutPlayers + 0x14) = 0;
    *(s32 *)(rmxStopwatchClockedOutPlayers + 0x18) = 0;
    *(s32 *)(rmxStopwatchClockedOutPlayers + 0x1C) = 0;
    *(s32 *)rmxStopwatchBackfireBgObject = 0;
#endif
    WATCH_SPEED = 0;
#ifdef PORT
    *(sb32 *)rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchIsFastRoll() = FALSE;
    ((s16 *)rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchProjectileLimit())[0] = 0;
    ((s16 *)rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchProjectileLimit())[1] = 0;
#else
    rmxStopwatchFastOrSlow[0] = 0;
    *(s32 *)rmxStopwatchProjectileIdSpeedLimit = 0;
#endif
    WATCH_ABBR = 0;
#ifdef PORT
    *(sb32 *)rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchIsPlayerAffected() = FALSE;
    *(sb32 *)rb_expose_addr__it_itremix_itremixstopwatch__sITRemixStopwatchIsEndSfxPlaying() = FALSE;
    ifRemixRectangleResetAll();
#else
    rmxStopwatchPlayerAffected[0] = 0;
    rmxStopwatchWatchEndFgmPlaying[0] = 0;
#endif
}
