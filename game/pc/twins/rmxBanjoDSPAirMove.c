/* SRD twin of src/remix/callee/rmxBanjoDSPAirMove.c (callee twin, written by make_callee.py).
 * source-sha256-lf: be614c7c5feb08390ecb68b36f5917b9c142ee655c7178ed5550724f88a042ad
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoDSP.air_move_ (0x80579104), rmxBanjoDSPAirMove from src/remix/verified/banjo_dsp_air_move.c.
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
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define BANJO_DSP_BEGIN                         1
#define BANJO_DSP_DECEL_Y                       0.75F
#define BANJO_DSP_DECEL_X                       0.875F
#ifdef PORT
void rmxBanjoDSPAirMove(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
#else
void rmxBanjoDSPAirMove(GObj *unused_a0, s32 unused_a1, FTStruct *fp)
{
#endif

    /* Check moveset phase from motion flag 2 (temp variable 3) */
    if (fp->motion_vars.flags.flag2 == BANJO_DSP_BEGIN)
    {
        /* In initial startup phase (BEGIN == 1): dampen vertical velocity by 0.75 */
        fp->physics.vel_air.y *= BANJO_DSP_DECEL_Y;
    }
    else
    {
        /* In sustained firing / loop phase: dampen horizontal velocity by 0.875 */
        fp->physics.vel_air.x *= BANJO_DSP_DECEL_X;
    }
}
