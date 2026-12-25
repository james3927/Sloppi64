/* SRD twin of pc/callee/rmxConkerNSPNutMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6e2f5fa0db57def05d347036def712beebf2ff42287ece08ef34add9fb734257
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerNSP.nut_main_ (0x80556E68), rmxConkerNSPNutMain from src/remix/verified/bulk020_conkernsp.c.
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
#ifdef PORT
#include <wp/weapon.h>
#include <wp/wpmain.h>
#include <ef/efmanager.h>
extern void *srd_home_nut_properties_struct(void);
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifndef PORT
extern s32 wpMainDecLifeCheckExpire(void *wp);
extern void wpMainApplyGravityClampTVel(void *wp, f32 gravity, f32 terminal_velocity);
#endif
#ifdef PORT
#undef nut_properties_struct
#define nut_properties_struct ((u8 *)srd_home_nut_properties_struct())
#else
extern u8 nut_properties_struct[];
#endif
s32 rmxConkerNSPNutMain(GObj * volatile weapon_gobj)
{
    /* Keep the object in its argument home and wp in the 0x20-byte frame. */
    WPStruct * volatile wp;
    DObj *dobj;
    f32 rotation_speed;
    f32 power_multiplier;

    wp = *(WPStruct **)RMX_AT(weapon_gobj, 0x84, user_data.p);
    if (wpMainDecLifeCheckExpire(wp) != 0)
    {
        dobj = *(DObj **)RMX_AT(weapon_gobj, 0x74, obj);
        efManagerDustExpandSmallMakeEffect((Vec3f *)RMX_AT(dobj, 0x1C, translate.vec.f), 1.0F);
        return 1;
    }

    wpMainApplyGravityClampTVel(wp,
        *(f32 *)(nut_properties_struct + 0x0C),
        *(f32 *)(nut_properties_struct + 0x04));

    dobj = *(DObj **)RMX_AT(weapon_gobj, 0x74, obj);
    rotation_speed = *(f32 *)(nut_properties_struct + 0x14);
    power_multiplier = *(f32 *)RMX_AT(wp, 0x1B4, attack_coll.attack_pos[1].pos_curr.x) * 0.5F;
    power_multiplier = power_multiplier + 1.0F;
    rotation_speed = rotation_speed * power_multiplier;
    *(f32 *)RMX_AT(dobj, 0x30, rotate.vec.f.x) = *(f32 *)RMX_AT(dobj, 0x30, rotate.vec.f.x) + rotation_speed;
    return 0;
}
