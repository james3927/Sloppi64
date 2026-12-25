/* SRD twin of src/remix/callee/rmxSheikDSPRecoilMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a465dad58c5135b71b9080319be53a915144f1fa43afbc89e4a219819499261a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikDSP.recoil_main_ (0x80566C94), rmxSheikDSPRecoilMain from src/remix/verified/sheik_dsp_recoil_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikDSPAttackTransition srd_pull_rmxSheikDSPRecoilMain_rmxSheikDSPAttackTransition
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH42_H_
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
#include "rmx.h"
#define SHEIK_DSP_RECOIL_WINDOW_MIN             15.0F  /* 0x41700000: Earliest frame to accept shorten / attack input */
#define SHEIK_DSP_RECOIL_WINDOW_MAX             40.0F  /* 0x42200000: Latest frame to accept shorten / attack input */
#define B_PRESSED_MASK                          0x40   /* Bit 6 (high byte of B_BUTTON 0x4000) in button_tap byte */
extern void rmxSheikDSPAttackTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH42_H_ */
#define SHEIK_ACTION_DSP_ATTACK                 241
/* Keep both phases on BSR's per-port halfword. The N64 code tests its high byte. */
#ifdef PORT
extern u16 *srdBsrSheikDSPButtonBuffer(void);
#define sSheikDSPRecoilButtonPressBuffer (srdBsrSheikDSPButtonBuffer())
#define SHORTEN_HIGH(v) ((v) >> 8)
#define SHORTEN_PRESSED(fp, hi) ((fp)->input.pl.button_tap)
#else
static u8 sSheikDSPRecoilButtonPressBuffer[4] = { 0, 0, 0, 0 };
#define SHORTEN_HIGH(v) (v)
#define SHORTEN_PRESSED(fp, hi) (hi)
#endif
void rmxSheikDSPAttackTransition(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, SHEIK_ACTION_DSP_ATTACK, 0.0F, 1.0F, 3);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
void rmxSheikDSPRecoilMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u8 player_port = fp->player;
    u8 pressed = (fp->input.pl.button_tap >> 8) & 0xFF;
    u8 buffered = SHORTEN_HIGH(sSheikDSPRecoilButtonPressBuffer[player_port]);
    u8 effective_buttons;

    sSheikDSPRecoilButtonPressBuffer[player_port] = SHORTEN_PRESSED(fp, pressed);
    effective_buttons = pressed | buffered;

    /* Check for normal animation-end transition to falling */
    ftAnimEndCheckSetStatus(fighter_gobj, ftCommonFallSetStatus);

    /* Check shortening / recoil attack window: 15.0F < anim_frame <= 40.0F */
    if (fighter_gobj->anim_frame > SHEIK_DSP_RECOIL_WINDOW_MIN &&
        fighter_gobj->anim_frame <= SHEIK_DSP_RECOIL_WINDOW_MAX)
    {
        if (effective_buttons & B_PRESSED_MASK)
        {
            /* Invert facing direction (turn around off recoil) */
            if (fp->lr != 1)
            {
                fp->lr = 1;
            }
            else
            {
                fp->lr = -1;
            }

            /* Transition to attack phase */
            rmxSheikDSPAttackTransition(fighter_gobj);
        }
    }
}
