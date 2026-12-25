/* SRD twin of src/remix/callee/rmxPeachNSPAirEndPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2c39f112c8f4e8f3a3b59f5d99f60a3781625261b47f08479697961b4c9ea0b4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachNSP.air_end_physics_ (0x80583E74), rmxPeachNSPAirEndPhysics from src/remix/verified/bulk204_peach.c.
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
#define RMX_PEACH_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
void rmxPeachNSPAirEndPhysics(GObj *gobj)
{
    FTStruct *fp = (FTStruct *)RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    FTAttributes *attr = RMX_AM(RMX_FP_PTR, fp, 0x9C8, attr);
#ifdef PORT
    FTAttributes friction_attr = *attr;
#else
    struct
    {
        u32 unused[0x54 / sizeof(u32)];
        u32 air_friction;
    } friction_attr;
#endif
    volatile s32 stack_pad[4]; /* 0x30-byte frame plus the 0x58-byte attribute block. */

    (void)stack_pad[0];
    ftPhysicsApplyGravityClampTVel(fp, RMX_AM(RMX_PEACH_F32, attr, 0x58, gravity), RMX_AM(RMX_PEACH_F32, attr, 0x5C, tvel_base));
#ifdef PORT
    friction_attr.air_friction = 1.0F;
#else
    friction_attr.air_friction = 0x3F800000;
#endif
    ftPhysicsApplyAirVelXFriction(fp, (FTAttributes *)&friction_attr);
}
