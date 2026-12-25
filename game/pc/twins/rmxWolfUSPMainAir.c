/* SRD twin of src/remix/callee/rmxWolfUSPMainAir.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 145500f5f8681a3e48c9e0a5b5ccdbdd77d6502e2704d7749e8e0d858c33d206
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WolfUSP.main_air (0x8055436C), rmxWolfUSPMainAir from src/remix/verified/wolf_sheik_shorten_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxWolfUSP2TransitionAir from src/remix/verified/turbo_wolf_usp_2_transition_air.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxWolfUSP2TransitionAir srd_pull_rmxWolfUSPMainAir_rmxWolfUSP2TransitionAir
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH15_H_
#include <ft/fighter.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftmain.h>
#include <PR/os.h>
#include <math.h>
#define B_PRESSED_MASK     0x40     /* High byte of B_BUTTON: (B_BUTTON >> 8) */
#define WOLF_USP_SHORTEN_FRAME       18.0F    /* lui 0x4190 */
void rmxWolfUSP2TransitionAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH15_H_ */
/* Keep both phases on BSR's per-port halfword. The N64 code tests its high byte. */
#ifdef PORT
typedef u16 ShortenButtons;
extern u16 *srdBsrWolfButtonBuffer(void);
#define dRmxWolfUSPButtonPressBuffer (srdBsrWolfButtonBuffer())
#define SHORTEN_HIGH(v) ((v) >> 8)
#define SHORTEN_PRESSED(fp, hi) ((fp)->input.pl.button_tap)
#else
typedef u8 ShortenButtons;
u8 dRmxWolfUSPButtonPressBuffer[4] = { 0, 0, 0, 0 };
#define SHORTEN_HIGH(v) (v)
#define SHORTEN_PRESSED(fp, hi) (hi)
#endif
static void rmxShortenMainHelper(GObj *fighter_gobj, ShortenButtons buffer[4], f32 frame_threshold, void (*transition_fn)(GObj *))
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u8 player_port = fp->player;
    u8 pressed = (fp->input.pl.button_tap >> 8) & 0xFF;
    u8 buffered = SHORTEN_HIGH(buffer[player_port]);
    u8 effective_buttons;

    buffer[player_port] = SHORTEN_PRESSED(fp, pressed);
    effective_buttons = pressed | buffered;

    ftAnimEndCheckSetStatus(fighter_gobj, transition_fn);

    if (fighter_gobj->anim_frame > frame_threshold)
    {
        if (effective_buttons & B_PRESSED_MASK)
        {
            transition_fn(fighter_gobj);
        }
    }
}
void rmxWolfUSPMainAir(GObj *fighter_gobj)
{
    rmxShortenMainHelper(fighter_gobj, dRmxWolfUSPButtonPressBuffer, WOLF_USP_SHORTEN_FRAME, rmxWolfUSP2TransitionAir);
}

// ---- pulled in: rmxWolfUSP2TransitionAir from src/remix/verified/turbo_wolf_usp_2_transition_air.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxWolfUSP2TransitionAir(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0xE6, 0.0F, 1.0F, 3);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftFoxSpecialHiHoldInitStatusVars(fighter_gobj);
}
