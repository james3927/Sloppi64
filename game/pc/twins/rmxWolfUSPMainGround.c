/* SRD twin of src/remix/callee/rmxWolfUSPMainGround.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d21cd13616f7ece8e4dee5b942b94d085ad90e7c1f0e2eb8be92211e55441752
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WolfUSP.main_ground (0x805542EC), rmxWolfUSPMainGround from src/remix/verified/wolf_sheik_shorten_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH15_H_
#include <ft/fighter.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftmain.h>
#include <PR/os.h>
#include <math.h>
#include "rmx.h"
#define B_PRESSED_MASK     0x40     /* High byte of B_BUTTON: (B_BUTTON >> 8) */
#define WOLF_USP_SHORTEN_FRAME       18.0F    /* lui 0x4190 */
#ifdef PORT
/* WolfUSP.usp_2_transition_ground is the host's part-two transition. */
extern void func_805543EC(GObj *fighter_gobj); RMX_XL(func_805543EC, ftRemixWolfSpecialUTransitionGround)
static void rmxWolfUSP2TransitionGround(GObj *fighter_gobj)
{
    func_805543EC(fighter_gobj);
}
#else
extern void rmxWolfUSP2TransitionGround(GObj *fighter_gobj);
#endif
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
void rmxWolfUSPMainGround(GObj *fighter_gobj)
{
    rmxShortenMainHelper(fighter_gobj, dRmxWolfUSPButtonPressBuffer, WOLF_USP_SHORTEN_FRAME, rmxWolfUSP2TransitionGround);
}
