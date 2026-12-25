/* SRD twin of src/remix/callee/rmxSonicDSPAirChargeMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0b4432e603b6b99d6325cf96ff821e29dd789ba44dd15c7b8127c921586faa7e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.air_charge_main_ (0x80560CC8), rmxSonicDSPAirChargeMain from src/remix/verified/sonic_dsp_charge_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSonicDSPAirEndInitial from src/remix/verified/bulk137_sonicdsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicDSPChargeMainShared srd_pull_rmxSonicDSPAirChargeMain_rmxSonicDSPChargeMainShared
#endif
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicDSPAirEndInitial srd_pull_rmxSonicDSPAirChargeMain_rmxSonicDSPAirEndInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH10_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftparam.h>
#define IN_BUTTON_B     0x4000
#define IN_BUTTON_A     0x8000
#define SONIC_DSP_MAX_CHARGE_AIR           18
#define SONIC_DSP_STICK_Y_RELEASE_MAX_DOWN (-39)
#define SONIC_DSP_FGM_CHARGE               0x03D8
#define SONIC_DSP_FGM_CHARGE_CLASSIC       0x03DE
typedef struct FTSonicSpecialLwStatusVars
{
    s32 charge_level;                   /* 0x0B18: Spindash charge level */
} FTSonicSpecialLwStatusVars;
/* BSR owns Sonic.classic_table (0x80563BC0), one byte per player port. */
#ifdef PORT
extern sb32 ftRemixSonicIsClassic(s32 player);
#define SONIC_DSP_IS_CLASSIC(player) ftRemixSonicIsClassic(player)
#else
extern u8 Sonic_classic_table[4];
#define SONIC_DSP_IS_CLASSIC(player) (Sonic_classic_table[(player)] != 0)
#endif
void rmxSonicDSPChargeMainShared(GObj *fighter_gobj, s32 max_charge, void (*transition_fn)(GObj *));
void rmxSonicDSPAirEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH10_H_ */
void rmxSonicDSPChargeMainShared(GObj *fighter_gobj, s32 max_charge, void (*transition_fn)(GObj *))
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTSonicSpecialLwStatusVars *status_vars = (FTSonicSpecialLwStatusVars *)&fp->status_vars;
    s32 charge_level;

    /* 1. Check if button A or B was pressed to increment charge level (0x01BE in input.pl) */
    if ((fp->input.pl.button_tap & (IN_BUTTON_B | IN_BUTTON_A)) != 0)
    {
        u16 fgm_id;

        status_vars->charge_level += 3;

        /* Check classic costume table by player port */
        if (SONIC_DSP_IS_CLASSIC(fp->player))
        {
            fgm_id = SONIC_DSP_FGM_CHARGE_CLASSIC;
        }
        else
        {
            fgm_id = SONIC_DSP_FGM_CHARGE;
        }
        ftParamPlayLoopSFX(fp, fgm_id);
    }

    /* 2. Add extra charge supplied via motion_vars.flags.flag1 (offset 0x0180) and reset it */
    charge_level = status_vars->charge_level + fp->motion_vars.flags.flag1;
    fp->motion_vars.flags.flag1 = 0;

    /* 3. Clamp charge level to maximum */
    if (charge_level > max_charge)
    {
        charge_level = max_charge;
    }
    status_vars->charge_level = charge_level;

    /* 4. Check if movement / release condition is satisfied (motion_vars.flags.flag0 at 0x017C) */
    if (fp->motion_vars.flags.flag0 == 0)
    {
        /* Movement cannot begin yet */
        return;
    }

    if (fp->motion_vars.flags.flag0 == 1)
    {
        /* Check if player is holding Down on the Control Stick (stick_y <= -40, offset 0x01C3) */
        if (fp->input.pl.stick_range.y < SONIC_DSP_STICK_Y_RELEASE_MAX_DOWN)
        {
            return;
        }

        /* Check if player is still holding button B (0x01BC) */
        if ((fp->input.pl.button_hold & IN_BUTTON_B) != 0)
        {
            return;
        }
    }

    /* Condition met or force-released (flag0 != 1): trigger release transition */
    transition_fn(fighter_gobj);
}
void rmxSonicDSPAirChargeMain(GObj *fighter_gobj)
{
    rmxSonicDSPChargeMainShared(fighter_gobj, SONIC_DSP_MAX_CHARGE_AIR, rmxSonicDSPAirEndInitial);
}

// ---- pulled in: rmxSonicDSPAirEndInitial from src/remix/verified/bulk137_sonicdsp.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxSonicDSPAirEndInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0xFC, 0.0F, 1.0F, 0);
}
