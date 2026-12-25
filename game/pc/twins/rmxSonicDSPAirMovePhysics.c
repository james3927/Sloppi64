/* SRD twin of src/remix/callee/rmxSonicDSPAirMovePhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3989128144ccae4b082b7bdd7b57a269fa850f0a0f53212527d334f99789a71d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.air_move_physics_ (0x805611A8), rmxSonicDSPAirMovePhysics from src/remix/verified/bs_006_sonicdsp_air_move_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxSonicDSPAirMovePhysics(GObj *gobj)
{
    FTStruct *fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));
#ifdef PORT
    FTAttributes attr = *fp->attr;
#else
    f32 attr[22]; /* only 0x54 (air_friction) is read */
#endif

    (void)*(volatile u32 *)RMX_AT(fp, 0x9C8, attr); /* fp->attr: loaded, unused */
    ftPhysicsApplyGravityClampTVel(fp, 2.25F, 50.0F);
#ifdef PORT
    attr.air_friction = 3.0F;
#else
    attr[21] = 3.0F;
#endif
#ifdef PORT
    ftPhysicsApplyAirVelXFriction(fp, &attr);
#else
    ftPhysicsApplyAirVelXFriction(fp, (FTAttributes *)attr);
#endif
}
