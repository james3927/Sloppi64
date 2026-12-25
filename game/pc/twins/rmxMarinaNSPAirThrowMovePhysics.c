/* SRD twin of src/remix/callee/rmxMarinaNSPAirThrowMovePhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 23d1d6a7b4de4030d67f66d75761ce13706763cfdccf009633f123be43ba9e7e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaNSP.air_throw_move_physics_ (0x80568EFC), rmxMarinaNSPAirThrowMovePhysics from src/remix/verified/bulk087_marinansp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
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
void rmxMarinaNSPAirThrowMovePhysics(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    FTAttributes *attr = (FTAttributes *)RMX_AM(RMX_FP_PTR, fp, 0x09C8, attr);

    RMX_CF(0x800D8D68, void (*)(FTStruct *, f32, f32), ftPhysicsApplyGravityClampTVel)(fp, 2.0F, *(f32 *)RMX_AT(attr, 0x5C, tvel_base));
    if (RMX_CF(0x800D8FA8, s32 (*)(FTStruct *, FTAttributes *), ftPhysicsCheckClampAirVelXDecMax)(fp, attr) == 0) {
        RMX_CF(0x800D9044, void (*)(FTStruct *, FTAttributes *), ftPhysicsClampAirVelXStickDefault)(fp, attr);
        RMX_CF(0x800D9074, void (*)(FTStruct *, FTAttributes *), ftPhysicsApplyAirVelXFriction)(fp, attr);
    }
}
