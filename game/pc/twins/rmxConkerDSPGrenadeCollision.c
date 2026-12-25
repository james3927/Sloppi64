/* SRD twin of pc/callee/rmxConkerDSPGrenadeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: aa7e51f23c2cd241f64e8b4cd5ec3ce730d3454f7221e58675f3ea5cd698a141
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_collision_ (0x80557584), rmxConkerDSPGrenadeCollision from src/remix/verified/bulk200_conker.c.
#ifndef PORT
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
extern sb32 grenade_detect_collision_(MPCollData *coll_data, GObj *gobj, u32 flags); RMX_XL(grenade_detect_collision_, itRemixConkerGrenadeDetectCollision)
extern void rmxConkerDSPGrenadeBeginResting(GObj *volatile gobj);
extern u8 grenade_attributes_struct[];
#ifdef PORT
#include <it/itmap.h>
#include <mp/mpprocess.h>
#endif
s32 rmxConkerDSPGrenadeCollision(GObj *gobj)
{
    u8 *attributes = grenade_attributes_struct;
    ITStruct *ip;
    volatile s32 collision_result;
    volatile s32 frame_pad[8];
    f32 vel_y;

    /* Reserve local space toward the original 0x58-byte frame.  The object
     * and attributes remain live across the collision call, as in s0/s1. */
#ifndef PORT
    (void)frame_pad[0];
#endif
    ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    collision_result = mpProcessUpdateMain((MPCollData *)RMX_AT(ip, 0x38, coll_data),
        grenade_detect_collision_, gobj, 0x0C21);
    itMapCheckCollideAllRebound(gobj, 0x0C21,
        *(f32 *)(attributes + 0x0C), NULL);

    ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    if (collision_result != 0)
    {
        if ((*(u16 *)(RMX_AT(ip, 0x92, coll_data.mask_stat)) & 0x0800) != 0)
        {
            /* 5.0F is exactly 0x40A00000.  Unordered comparisons skip rest. */
            vel_y = *(f32 *)(RMX_AT(ip, 0x30, physics.vel_air.y));
            if (ABSF(vel_y) < 5.0F)
            {
                rmxConkerDSPGrenadeBeginResting(gobj);
            }
        }
    }
    return 0;
}
