/* SRD twin of src/remix/callee/rmxConkerUSPDescentMainAir.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0f4aa86b264e49cafb03b84e22fa7f0002432bca3e2541bdec7da8d77d3ae29b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerUSP.descent_main_air (0x8055666C), rmxConkerUSPDescentMainAir from src/remix/verified/conker_usp_descent_main_air.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH50_H_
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
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define CONKER_USP_LANDING_FSM                  0.35F   /* Landing lag factor: 0x3EB33333 */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH50_H_ */
void rmxConkerUSPDescentMainAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* If B button is released, cancel hover into free fall */
    if (!(fp->input.pl.button_hold & B_BUTTON))
    {
        ftCommonFallSpecialSetStatus(
            fighter_gobj,
            1.0F,
            FALSE,
            TRUE,
            FALSE,
            CONKER_USP_LANDING_FSM,
            FALSE);
    }
}
