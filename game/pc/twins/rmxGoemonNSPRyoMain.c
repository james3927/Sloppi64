/* SRD twin of pc/callee/rmxGoemonNSPRyoMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3f71e508b5d035cbc5cdcd921f5a239ffd84fb3af68a196f94f87ad69b1a3128
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.ryo_main_ (0x80570F2C), rmxGoemonNSPRyoMain from src/remix/verified/bulk060_goemonnsp_p1.c.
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
#include <wp/wpmain.h>
#include <ef/efmanager.h>
#define RYO_EXPIRED wpMainDecLifeCheckExpire
#define RYO_SPARK(pos) efManagerSparkleWhiteMakeEffect((Vec3f *)(pos))
#define RYO_FGM func_800269C0_275C0
#define RYO_DUST(pos, scale) efManagerDustExpandSmallMakeEffect((Vec3f *)(pos), scale)
#define RYO_GRAVITY wpMainApplyGravityClampTVel
#include <ft/ftremix/goemon/ftremixgoemonryo.h>
#define RYO_VARS(wp) ((FTRemixGoemonRyoVars *)&((WPStruct *)(wp))->weapon_vars)
#else
#define RYO_VARS(wp) (wp)
#define RYO_EXPIRED RMX_CALL(0x80167FE8, s32(*)(void *))
#define RYO_SPARK RMX_CALL(0x80100480, void (*)(f32 *))
#define RYO_FGM RMX_CALL(0x800269C0, void (*)(s32))
#define RYO_DUST RMX_CALL(0x800FF648, void (*)(f32 *, f32))
#define RYO_GRAVITY RMX_CALL(0x80168088, void (*)(void *, f32, f32))
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
/* Native words of the two 0x30-byte image records. Only scalar slots are read. */
#ifdef PORT
extern void *srd_home_ryo_properties_struct(void);
extern void *srd_home_fire_ryo_properties_struct(void);
#define RYO_PROPS ((u8 *)srd_home_ryo_properties_struct())
#define RYO_FIRE_PROPS ((u8 *)srd_home_fire_ryo_properties_struct())
#else
#define RYO_PROPS ryo_properties_struct
#define RYO_FIRE_PROPS fire_ryo_properties_struct
extern u8 ryo_properties_struct[];
extern u8 fire_ryo_properties_struct[];
#endif
#define RMX_G_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_G_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_G_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
s32 rmxGoemonNSPRyoMain(GObj *weapon_gobj)
{
    void *ws = RMX_AM(RMX_G_PTR, (GObj *)weapon_gobj, 0x84, user_data.p);
    u8 *props = RYO_PROPS;
    void *joint;

    if (RMX_AM(RMX_G_S32, RYO_VARS(ws), 0x01B4, charge_flag) != 0)
    {
        props = RYO_FIRE_PROPS;
    }
    if (RYO_EXPIRED(ws) != 0)
    {
        void *effect = RMX_AM(RMX_G_PTR, RYO_VARS(ws), 0x01B8, linked_gobj);

        if (effect != NULL)
        {
            RMX_AM(RMX_G_S32, RYO_VARS(RMX_AM(RMX_G_PTR, (GObj *)effect, 0x84, user_data.p)), 0x01B4, charge_flag) = 1;
        }
        {
            f32 *pos = (f32 *)RMX_AT((DObj *)RMX_AM(RMX_G_PTR, (GObj *)weapon_gobj, 0x74, obj), 0x1C, translate.vec.f);

            if (RMX_AM(RMX_G_S32, RYO_VARS(ws), 0x01B4, charge_flag) != 0)
            {
                RYO_SPARK(pos);
                RYO_FGM(0);
            }
            else
            {
                RYO_DUST(pos, 1.0F);
            }
        }
        return 1;
    }
    RYO_GRAVITY(ws, RMX_G_F32(props, 0x0C), RMX_G_F32(props, 0x04));
    joint = RMX_AM(RMX_G_PTR, (GObj *)weapon_gobj, 0x74, obj);
    RMX_AM(RMX_G_F32, (DObj *)joint, 0x34, rotate.vec.f.y) = RMX_AM(RMX_G_F32, (DObj *)joint, 0x34, rotate.vec.f.y) - RMX_G_F32(props, 0x14);
    return 0;
}
