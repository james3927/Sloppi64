/* SRD twin of pc/units/rmxLankyDSPMoveMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1607fa34102007dd8c7d27e79a39422feecc079f4279512b331cff63e535a862
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyDSP.move_main_ (0x8058A108), rmxLankyDSPMoveMain from src/remix/verified/lanky_dsp_move_main.c.
// Verified module SHA-256 (LF) 884383a17aea1de6915291bfdaeeec7dc833607ead366512cfe79a07238a7150
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH60_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <sys/objanim.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include <math.h>
#include "rmx.h"
#define LANKY_DSP_STICK_DOWN_THRESHOLD          (-39)
#define LANKY_DSP_STICK_TURN_DEADZONE           11
#define LANKY_DSP_FSM_VEL_SCALE                 0.0234375F     /* 0x3CC00000: ground x velocity multiplier */
#define LANKY_DSP_FSM_BASE_SPEED                0.10009765625F /* 0x3DCD0000: base animation speed offset */
extern void rmxLankyDSPWaitInitial(GObj *fighter_gobj);
extern void rmxLankyDSPTurnInitial(GObj *fighter_gobj);
extern void rmxLankyDSPTauntInitial(GObj *fighter_gobj);
extern void rmxLankyDSPJumpsquatInitial(GObj *fighter_gobj, s32 jump_type);
extern void rmxLankyDSPPlatDropInitial(GObj *fighter_gobj);
extern void rmxLankyDSPCancelInitial(GObj *fighter_gobj, sb32 jumpsquat_flag);
extern void rmxLankyDSPEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH60_H_ */
void rmxLankyDSPMoveMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 fsm;
    s32 jump_type;
    s32 stick_x;
    s32 abs_x;

    /* 1. Scale animation playback speed based on ground horizontal velocity */
    fsm = (fp->physics.vel_ground.x * LANKY_DSP_FSM_VEL_SCALE) + LANKY_DSP_FSM_BASE_SPEED;
    gcSetAnimSpeed(fighter_gobj, fsm);

    /* 2. Dismount check: down stick (< -39) and B button */
    if (fp->input.pl.stick_range.y < LANKY_DSP_STICK_DOWN_THRESHOLD)
    {
        if (fp->input.pl.button_tap & B_BUTTON)
        {
            rmxLankyDSPEndInitial(fighter_gobj);
            return;
        }
    }

    /* 3. Action cancel check: A, B, or shield (Z) button */
    if ((fp->input.pl.button_tap & (B_BUTTON | A_BUTTON)) ||
        (fp->input.button_mask_z & fp->input.pl.button_tap))
    {
        rmxLankyDSPCancelInitial(fighter_gobj, FALSE);
        return;
    }

    /* 4. Taunt check: L button */
    if (fp->input.button_mask_l & fp->input.pl.button_tap)
    {
        rmxLankyDSPTauntInitial(fighter_gobj);
        return;
    }

    /* 5. Jump check */
    jump_type = ftCommonKneeBendGetInputTypeCommon(fp);
    if (jump_type != 0)
    {
        rmxLankyDSPJumpsquatInitial(fighter_gobj, jump_type);
        return;
    }

    /* 6. Platform drop check: passable platform and stick slammed down */
    if (fp->coll_data.floor_flags & MAP_VERTEX_COLL_PASS)
    {
        if (ftCommonPassCheckInputSuccess(fp) != FALSE)
        {
            rmxLankyDSPPlatDropInitial(fighter_gobj);
            return;
        }
    }

    /* 7. Turn or Wait check based on stick deflection */
    stick_x = (s32)fp->input.pl.stick_range.x;
    abs_x = (stick_x < 0) ? -stick_x : stick_x;

    if (abs_x >= LANKY_DSP_STICK_TURN_DEADZONE)
    {
        /* Check if stick direction opposes facing direction */
        if (((stick_x < 0) && (fp->lr > 0)) || ((stick_x > 0) && (fp->lr < 0)))
        {
            /* Signs oppose: begin handstand turn */
            rmxLankyDSPTurnInitial(fighter_gobj);
            return;
        }
    }
    else
    {
        /* Stick within deadzone (< 11); if stopped, transition to wait */
        if (fp->physics.vel_air.x == 0.0F)
        {
            rmxLankyDSPWaitInitial(fighter_gobj);
            return;
        }
    }
}
