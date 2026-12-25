/* SRD twin of src/remix/callee/rmxEbiDSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ca23f19c832c84dc958b0a6808e303fa537e9673a6dbff436916b08eb57872f3
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiDSP.physics_ (0x8057BB3C), rmxEbiDSPPhysics from src/remix/verified/ebi_dsp_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirby.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ef/efmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define EBI_DSP_BEGIN                           1
#define EBI_DSP_MOVE                            2
#define EBI_DSP_Y_SPEED                         -100.0F
void rmxEbiDSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Horizontal steering / air physics update */
    /* fp->motion_vars.flags.flag1 (offset 0x0180): non-zero enables analog drift */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        ftPhysicsApplyAirVelDrift(fighter_gobj);
    }
    else
    {
        ftPhysicsApplyAirVelFriction(fighter_gobj);
    }

    /* 2. Vertical velocity enforcement */
    if (fp->motion_vars.flags.flag2 == EBI_DSP_BEGIN)
    {
        /* Prevent downward falling during stall/startup phase */
        if (fp->physics.vel_air.y < 0.0F)
        {
            fp->physics.vel_air.y = 0.0F;
        }
    }
    else if (fp->motion_vars.flags.flag2 == EBI_DSP_MOVE)
    {
        /* Force terminal downward plunge speed */
        fp->physics.vel_air.y = EBI_DSP_Y_SPEED; /* -100.0F / 0xC2C80000 */
    }
}
