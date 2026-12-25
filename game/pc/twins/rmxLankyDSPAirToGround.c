/* SRD twin of pc/units/rmxLankyDSPAirToGround.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ad76a5523acce7c370ada4b5167e9f9383eb2796723c71ad58c45fb0d5237b21
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyDSP.air_to_ground_ (0x8058A72C), rmxLankyDSPAirToGround from src/remix/verified/bulk072_lankydsp.c.
// Verified module SHA-256 (LF) b408d6b94fb79effb09c3e01da9b1233e77d1c85768b727dae59cfcc23315714
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void rmxLankyDSPLandingInitial(GObj *fighter_gobj);
void rmxLankyDSPAirToGround(GObj *fighter_gobj)
{
    mpCommonSetFighterGround(ftGetStruct(fighter_gobj));
    rmxLankyDSPLandingInitial(fighter_gobj);
}
