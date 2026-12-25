/* SRD twin of src/remix/callee/rmxBowserDSPAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 15f941cb24f6c31bc8919937d5dda3ea66921832382305e846c6dc2ee07a55de
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserDSP.air_physics_ (0x8054E73C), rmxBowserDSPAirPhysics from src/remix/verified/bowser_dsp_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH26_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH26_H_ */
void rmxBowserDSPAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    DObj *topn_joint = fp->joints[nFTPartsJointTopN];

    /* Enforce isotropic TopN scale by copying Z scale into Y and X */
    topn_joint->scale.vec.f.y = topn_joint->scale.vec.f.z;
    topn_joint->scale.vec.f.x = topn_joint->scale.vec.f.z;

    /* Apply animation translation delta to aerial Y and Z velocities */
    ftPhysicsApplyAirVelTransNYZ(fighter_gobj);
}
