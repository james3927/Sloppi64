/* SRD twin of pc/callee/rmxGoemonNSPRyoRotation.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4c92af600eb338ecce38b814f2baa9bb67ef08baeb0c7e24257c4dad3e2bbb1f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.ryo_rotation_ (0x80570EEC), rmxGoemonNSPRyoRotation from src/remix/verified/bulk060_goemonnsp_p0.c.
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
#include <wp/weapon.h>
#ifdef PORT
#include <ft/ftremix/goemon/ftremixgoemonryo.h>
#define RYO_VARS(wp) ((FTRemixGoemonRyoVars *)&((WPStruct *)(wp))->weapon_vars)
#else
#define RYO_VARS(wp) (wp)
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_G_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_G_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
void rmxGoemonNSPRyoRotation(GObj *weapon_gobj)
{
    void *ws = RMX_AM(RMX_G_PTR, (GObj *)weapon_gobj, 0x84, user_data.p);
    void *effect = RMX_AM(RMX_G_PTR, RYO_VARS(ws), 0x01B8, linked_gobj);
    u32 angle = 0x3FC90FDB; /* 1.5708 rad */
    u32 sign = (u32)RMX_AM(RMX_G_S32, (WPStruct *)ws, 0x0020, physics.vel_air.x) & 0x80000000;
    u32 rot = sign | angle;
    void *joint = RMX_AM(RMX_G_PTR, (GObj *)weapon_gobj, 0x74, obj);

    if (effect != NULL)
    {
        RMX_AM(RMX_G_S32, (DObj *)RMX_AM(RMX_G_PTR, (GObj *)effect, 0x74, obj), 0x34, rotate.vec.f.y) = (s32)rot;
    }
    RMX_AM(RMX_G_S32, (DObj *)joint, 0x30, rotate.vec.f.x) = (s32)rot;   /* x rotation = 90 degrees | direction */
    RMX_AM(RMX_G_S32, (DObj *)joint, 0x34, rotate.vec.f.y) = 0;          /* y rotation = 0 */
    RMX_AM(RMX_G_S32, (DObj *)joint, 0x38, rotate.vec.f.z) = (s32)angle; /* z rotation = 90 degrees */
}
