/* SRD twin of src/remix/callee/rmxLankyDSPJumpsquatInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 98c1e7d442d1879d8da203385d5856ab9dfb075d3d20ad13bc1ee33c13542c0b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyDSP.jumpsquat_interrupt_ (0x8058A420), rmxLankyDSPJumpsquatInterrupt from src/remix/verified/lanky_dsp_jumpsquat_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH58_H_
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
#define LANKY_DSP_STICK_UP_THRESHOLD            53      /* Stick Y threshold for jumpsquat cancel */
#ifdef PORT
extern void ftRemixLankyDSPCancelSetStatus(GObj *, sb32);
static void rmxLankyDSPCancelInitial(GObj *g, sb32 jump)
{
    ftRemixLankyDSPCancelSetStatus(g, jump);
}
#else
extern void rmxLankyDSPCancelInitial(GObj *fighter_gobj, sb32 jumpsquat_flag);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH58_H_ */
void rmxLankyDSPJumpsquatInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->input.pl.stick_range.y >= LANKY_DSP_STICK_UP_THRESHOLD)
    {
        if (fp->input.pl.button_tap & (B_BUTTON | A_BUTTON))
        {
            rmxLankyDSPCancelInitial(fighter_gobj, TRUE);
        }
    }
}
