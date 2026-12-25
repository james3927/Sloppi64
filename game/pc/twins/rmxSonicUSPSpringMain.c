/* SRD twin of pc/units/rmxSonicUSPSpringMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a6798b0948b323db1db2e71f3402092cad74ae4e1ff9ef2e781a97a7e0dd6592
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicUSP.spring_main_ (0x805605C4), rmxSonicUSPSpringMain from src/remix/verified/bulk143_sonicusp.c.
// Verified module SHA-256 (LF) 8df3154ae3bef7a39036c72f83a14b9c6d10c629890361be25e7f5265b004997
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#include "rmx_sonic_spring.h"
#include "rmx.h"
#ifndef PORT
extern s32 rmxSonicUSPCheckSpringBounce(GObj *weapon_gobj);
#endif
#define RMX_W_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_W_S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define RMX_W_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define RMX_W_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_W_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
s32 rmxSonicUSPSpringMain(GObj *weapon_gobj)
{
    void *ws = RMX_AM(RMX_W_PTR, weapon_gobj, 0x0084, user_data.p);
    u8 *props;
    u32 count;
    f32 gravity;
    f32 rot_add;
    s32 do_rotation;

    if (RMX_SPRING_EXPIRED(ws) != 0)
    {
        RMX_SPRING_SMOKE(weapon_gobj);
        return 1;
    }
    props = (u8 *)RMX_RA(0x80560AF0);
    count = (u32)RMX_SPRING_FIELD(RMX_W_S32, ws, 0x0268, WPStruct, lifetime); /* t7 after the decrement */
    rot_add = 0.0F;
    gravity = 0.0F;
    do_rotation = 1;
    if (count < (u32)RMX_W_S32(props, 0x0000) - 4)
    {
        gravity = RMX_W_F32(props, 0x000C);
        RMX_SPRING_FIELD(RMX_W_S32, ws, 0x0150, WPStruct, attack_coll.attack_count) = 1; /* hitbox on in the air */
        if (RMX_SPRING_FIELD(RMX_W_S32, ws, 0x00FC, WPStruct, ga) != 0)
        {
            rot_add = RMX_W_F32(props, 0x0014);
        }
        else
        {
            void *joint = RMX_AM(RMX_W_PTR, weapon_gobj, 0x0074, obj);
            void *image;
            s32 idx;

            RMX_SPRING_FIELD(RMX_W_S32, joint, 0x0030, DObj, rotate.vec.f.x) = 0;
            RMX_SPRING_FIELD(RMX_W_S32, ws, 0x0150, WPStruct, attack_coll.attack_count) = 0;
            RMX_SPRING_RECORDS(ws);
            RMX_SPRING_ENABLED(weapon_gobj) = 1;
            image = RMX_SPRING_FIELD(RMX_W_PTR, joint, 0x0080, DObj, mobj);
            idx = RMX_SPRING_FIELD(RMX_W_S16, image, 0x0080, MObj, texture_id_curr);
            if ((idx & 1) != 0)
            {
                idx = idx - 1;
                RMX_SPRING_FIELD(RMX_W_S16, image, 0x0080, MObj, texture_id_curr) = (s16)idx;
                RMX_SPRING_FIELD(RMX_W_F32, image, 0x0088, MObj, palette_id) = (f32)idx;
                RMX_SPRING_ENABLED(weapon_gobj) = 0;
            }
            do_rotation = 0;
        }
    }
    if (do_rotation != 0)
    {
        void *joint = RMX_AM(RMX_W_PTR, weapon_gobj, 0x0074, obj);

        RMX_SPRING_FIELD(RMX_W_F32, joint, 0x0030, DObj, rotate.vec.f.x) = RMX_SPRING_FIELD(RMX_W_F32, joint, 0x0030, DObj, rotate.vec.f.x) + rot_add;
    }
    RMX_SPRING_GRAVITY(ws, gravity, RMX_W_F32(props, 0x0004));
    if (RMX_SPRING_ENABLED(weapon_gobj) != 0)
    {
        RMX_SPRING_BOUNCE(weapon_gobj);
    }
    return 0;
}
