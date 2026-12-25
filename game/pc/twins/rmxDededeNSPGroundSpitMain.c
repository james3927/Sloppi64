/* SRD twin of src/remix/callee/rmxDededeNSPGroundSpitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 85197d964e16789313a4f9de00226a8e0a5ea3403fd05f844061b5b90ba2f034
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeNSP.ground_spit_main_ (0x8056D870), rmxDededeNSPGroundSpitMain from src/remix/verified/dedede_peppy_nsp_dsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH7_H_
#include <ft/fighter.h>
#include "rmx.h"
extern void ftAnimEndSetFall(GObj *fighter_gobj);
void rmxDededeNSPSpitShootCheck(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH7_H_ */
void rmxDededeNSPGroundSpitMain(GObj *fighter_gobj)
{
    rmxDededeNSPSpitShootCheck(fighter_gobj);
    ftAnimEndSetFall(fighter_gobj);
}
