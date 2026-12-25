/* SRD twin of pc/units/rmxLankyDSPGroundWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 93ce344dd81b3675acb98e1dff63ec6112b749b14efba7849a44952ad5bb11e6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyDSP.ground_wait_main_ (0x80589F6C), rmxLankyDSPGroundWaitMain from src/remix/verified/lanky_dsp_ground_wait_main.c.
// Verified module SHA-256 (LF) f94ad510a2d4e273cd3ec6e84ff70b61ca999949a021fdd401a3a10063acdeef
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftfox/ftfoxfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include <math.h>
#include "rmx.h"
#define LANKY_DSP_STICK_DOWN_THRESHOLD          (-39)
#define LANKY_DSP_STICK_X_THRESHOLD             11
extern void rmxLankyDSPEndInitial(GObj *fighter_gobj);
extern void rmxLankyDSPCancelInitial(GObj *fighter_gobj, sb32 jumpsquat_flag);
extern void rmxLankyDSPTauntInitial(GObj *fighter_gobj);
extern void rmxLankyDSPJumpsquatInitial(GObj *fighter_gobj, s32 jump_type);
extern void rmxLankyDSPPlatDropInitial(GObj *fighter_gobj);
extern void rmxLankyDSPTurnInitial(GObj *fighter_gobj);
extern void rmxLankyDSPMoveInitial(GObj *fighter_gobj);
void rmxLankyDSPGroundWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 stick_y = fp->input.pl.stick_range.y;
    u16 buttons = fp->input.pl.button_tap;
    s32 jump_type;
    s8 stick_x;
    s32 abs_x;

    /* 1. Down Special end check: down stick + B button exits handstand */
    if ((stick_y < LANKY_DSP_STICK_DOWN_THRESHOLD) && (buttons & B_BUTTON))
    {
        rmxLankyDSPEndInitial(fighter_gobj);
        return;
    }

    /* 2. Cancel check: A, B, or shield (Z) button cancels handstand into DSPCancel */
    if ((buttons & (B_BUTTON | A_BUTTON)) || (buttons & fp->input.button_mask_z))
    {
        rmxLankyDSPCancelInitial(fighter_gobj, FALSE);
        return;
    }

    /* 3. Taunt check: L button initiates handstand taunt */
    if (buttons & fp->input.button_mask_l)
    {
        rmxLankyDSPTauntInitial(fighter_gobj);
        return;
    }

    /* 4. Jump check: query engine for jump input type */
    jump_type = ftCommonKneeBendGetInputTypeCommon(fp);
    if (jump_type != 0)
    {
        rmxLankyDSPJumpsquatInitial(fighter_gobj, jump_type);
        return;
    }

    /* 5. Platform drop check: platform has drop-through and stick was slammed down */
    if (fp->coll_data.floor_flags & MAP_VERTEX_COLL_PASS)
    {
        if (ftCommonPassCheckInputSuccess(fp) != FALSE)
        {
            rmxLankyDSPPlatDropInitial(fighter_gobj);
            return;
        }
    }

    /* 6. Turn and Move checks based on horizontal stick displacement */
    stick_x = fp->input.pl.stick_range.x;
    abs_x = (stick_x < 0) ? -stick_x : stick_x;

    if (abs_x >= LANKY_DSP_STICK_X_THRESHOLD)
    {
        /* Check if stick direction matches facing direction */
        if (((stick_x < 0) && (fp->lr < 0)) || ((stick_x > 0) && (fp->lr > 0)))
        {
            /* Signs match: begin forward handstand walking */
            rmxLankyDSPMoveInitial(fighter_gobj);
        }
        else
        {
            /* Signs oppose: begin handstand turn */
            rmxLankyDSPTurnInitial(fighter_gobj);
        }
    }
}
