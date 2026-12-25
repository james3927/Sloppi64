/* SRD twin of src/remix/callee/rmxWarioNSPAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 31da3917c4b70bb0053b44c7871535103eddcb8d9c72be8f3b06f91080c8a81e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): WarioNSP.air_physics_ (0x80544FC8), rmxWarioNSPAirPhysics from src/remix/verified/bulk152_warionsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
typedef void (*RMXGravityFunc)(FTStruct *, f32, f32, FTAttributes *);
void rmxWarioNSPAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
#ifdef PORT
    FTAttributes attr_block;
    ftPhysicsApplyGravityClampTVel(fp, 2.75F, 48.0F);
    attr_block.air_friction = 2.0F;
    ftPhysicsApplyAirVelXFriction(fp, &attr_block);
#else
    FTAttributes *attr = (FTAttributes *)RMX_AM(RMX_FP_PTR, fp, 0x09C8, attr);
    u32 attr_block[0x58 / 4];

    ((RMXGravityFunc)ftPhysicsApplyGravityClampTVel)(fp, 2.75F, 48.0F, attr);

    *(f32 *)RMX_AT(attr_block, 0x54, air_friction) = 2.0F;
    ftPhysicsApplyAirVelXFriction(fp, (FTAttributes *)attr_block);
#endif
}
