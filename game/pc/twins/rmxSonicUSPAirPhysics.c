/* SRD twin of src/remix/callee/rmxSonicUSPAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 31effa4f25354cad880996c4f967d3351bf6b2470f93ca4869c3210c9acdfd3b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicUSP.air_physics_ (0x80560420), rmxSonicUSPAirPhysics from src/remix/verified/sonic_usp_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH49_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH49_H_ */
void rmxSonicUSPAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if movement/aerial control flag is active */
    if (RMX_FWMA(RMX_FP_S32, s32, fp, 0x0B18, srdBsrSonicUSPMovement, 4) != 0)
    {
        /* Allow player aerial drift control and steering */
        ftPhysicsApplyAirVelDrift(fighter_gobj);
    }
}
