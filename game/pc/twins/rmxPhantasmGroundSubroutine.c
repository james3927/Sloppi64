/* SRD twin of src/remix/callee/rmxPhantasmGroundSubroutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 109b77521f39184706525d2d3c1df4f032eda0544ee32fb028ddd6830c2a5a3d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): Phantasm.ground_subroutine_ (0x8053F1D0), rmxPhantasmGroundSubroutine from src/remix/verified/phantasm_ground_subroutine.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH30_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include "rmx.h"
#define PHANTASM_PHASE_MOVE                 2    /* MOVE (0x2) */
#define PHANTASM_PHASE_END_MOVE             3    /* END_MOVE (0x3) */
#define PHANTASM_GROUND_X_SPEED             460.0F /* 0x43E6: float 460.0 */
#define PHANTASM_GROUND_X_SPEED_END         60.0F  /* 0x4270: float 60.0 */
#define PHANTASM_B_PRESSED                  0x40   /* High byte bitmask for B button press (0x4000 >> 8) */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH30_H_ */
#ifdef PORT
/* BSR shares one u16 slot per player between ground and air. The N64 routine
 * buffers and compares just the high byte containing the B button. */
extern u16 *srdBsrFalcoButtonBuffer(void);
#else
u8 dRmxPhantasmButtonPressBuffer[4] = { 0, 0, 0, 0 };
#endif
void rmxPhantasmGroundSubroutine(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u8 player_port;
    u8 button_tap_hi;
    u8 buffered_buttons;
    u8 effective_buttons;

    /* Read player port index (0-3) */
    player_port = fp->player;

    /* Extract high byte of button_tap (offset 0x01BE) */
    button_tap_hi = (fp->input.pl.button_tap >> 8) & 0xFF;

    /* Update single-frame input buffer */
#ifdef PORT
    buffered_buttons = srdBsrFalcoButtonBuffer()[player_port] >> 8;
    srdBsrFalcoButtonBuffer()[player_port] = fp->input.pl.button_tap;
#else
    buffered_buttons = dRmxPhantasmButtonPressBuffer[player_port];
    dRmxPhantasmButtonPressBuffer[player_port] = button_tap_hi;
#endif
    effective_buttons = button_tap_hi | buffered_buttons;

    /* Phase 2: Active ground dash */
    if (fp->motion_vars.flags.flag2 == PHANTASM_PHASE_MOVE)
    {
        fp->physics.vel_ground.x = PHANTASM_GROUND_X_SPEED;

        /* Check for shorten input (B button press) */
        if (effective_buttons & PHANTASM_B_PRESSED)
        {
            fp->motion_vars.flags.flag2 = PHANTASM_PHASE_END_MOVE;
            goto end_move;
        }

        return;
    }

    /* Phase 3: Natural or shortened end of dash */
    if (fp->motion_vars.flags.flag2 != PHANTASM_PHASE_END_MOVE)
    {
        return;
    }

end_move:
    /* Decelerate to 60.0F */
    fp->physics.vel_ground.x = PHANTASM_GROUND_X_SPEED_END;

    /* Reset moveset phase */
    fp->motion_vars.flags.flag2 = 0;

    /* Disable color overlay bit (clear MSB at offset 0x0A88) */
    RMX_BC(u32, fp, 0x0A88, 0x80000000, fp->colanim.is_use_color1 = 0);

    /* Clear active hitboxes */
    ftParamClearAttackCollAll(fighter_gobj);
}
