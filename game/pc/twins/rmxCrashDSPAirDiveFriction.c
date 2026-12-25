/* SRD twin of pc/callee/rmxCrashDSPAirDiveFriction.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 43d8c838874c9b726e0cb8e03e01e0c1a539a27e77320e8b91e0da99055ffa31
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashDSP.air_dive_friction_ (0x80580F90), rmxCrashDSPAirDiveFriction from src/remix/verified/crash_dsp_dive_physics.c.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH59_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define CRASH_DIVE_AIR_FRICTION                 1.75F       /* 0x3FE00000: Custom aerial friction */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH59_H_ */
void rmxCrashDSPAirDiveFriction(FTStruct *fp)
{
    FTAttributes temp_attr;

    /* Fake attribute struct on the stack for custom air friction */
    temp_attr.air_friction = CRASH_DIVE_AIR_FRICTION;
    ftPhysicsApplyAirVelXFriction(fp, &temp_attr);
}
