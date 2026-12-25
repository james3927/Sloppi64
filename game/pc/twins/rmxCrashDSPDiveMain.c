/* SRD twin of src/remix/callee/rmxCrashDSPDiveMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0642282d15ccf2d27ddb82d58bb363efacd668d4133e11f9f6b255a9ddb15b05
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.dive_main_ (0x80580DA8), rmxCrashDSPDiveMain from src/remix/verified/crash_dsp_dive_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH51_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define CRASH_DSP_DIVE_Y_SPEED                  (-100.0F)   /* Vertical dive speed: 0xC2C80000 */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH51_H_ */
void rmxCrashDSPDiveMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if temp variable 2 has been signaled by the animation/script */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        /* Ignore current floor surface line so fighter plunges through semi-solid platforms */
        fp->coll_data.ignore_line_id = fp->coll_data.floor_line_id;

        /* Set aerial kinetic state */
        mpCommonSetFighterAir(fp);

        /* Set vertical downward plunge speed (-100.0F) */
        fp->physics.vel_air.y = CRASH_DSP_DIVE_Y_SPEED;
    }
}
