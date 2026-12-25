/* SRD twin of src/remix/callee/rmxSheikDSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fd9857d995cdf8acde565dbc1e18baaab1ad7d2a3943a049af3351279397afc2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikDSP.main_ (0x805667E4), rmxSheikDSPMain from src/remix/verified/wolf_sheik_shorten_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSheikDSPAttackTransition from src/remix/verified/sheik_dsp_recoil_main.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikDSPAttackTransition srd_pull_rmxSheikDSPMain_rmxSheikDSPAttackTransition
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
#define SHEIK_DSP_SHORTEN_FRAME      10.0F    /* lui 0x4120 */
void rmxSheikDSPAttackTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH15_H_ */
/* Keep both phases on BSR's per-port halfword. The N64 code tests its high byte. */
#ifdef PORT
typedef u16 ShortenButtons;
extern u16 *srdBsrSheikDSPButtonBuffer(void);
#define dRmxSheikDSPButtonPressBuffer (srdBsrSheikDSPButtonBuffer())
#define SHORTEN_HIGH(v) ((v) >> 8)
#define SHORTEN_PRESSED(fp, hi) ((fp)->input.pl.button_tap)
#else
typedef u8 ShortenButtons;
u8 dRmxSheikDSPButtonPressBuffer[4] = { 0, 0, 0, 0 };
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
void rmxSheikDSPMain(GObj *fighter_gobj)
{
    rmxShortenMainHelper(fighter_gobj, dRmxSheikDSPButtonPressBuffer, SHEIK_DSP_SHORTEN_FRAME, rmxSheikDSPAttackTransition);
}

// ---- pulled in: rmxSheikDSPAttackTransition from src/remix/verified/sheik_dsp_recoil_main.c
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
#define SHEIK_ACTION_DSP_ATTACK                 241
void rmxSheikDSPAttackTransition(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, SHEIK_ACTION_DSP_ATTACK, 0.0F, 1.0F, 3);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
