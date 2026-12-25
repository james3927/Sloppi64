/* SRD twin of pc/units/rmxSonicUSPSpringStageSetting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: cdc72a604d11168c19eebeefa02e8ad0a3f8c9134868df16ece1eafee2bb9708
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicUSP.spring_stage_setting_ (0x8056049C), rmxSonicUSPSpringStageSetting from src/remix/verified/mvp_sonic_spring_stage_setting.c.
// Verified module SHA-256 (LF) 60b4a0b646d1ab290fd77115cd2897e30be342701fb12d9f8d37683451094f08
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#include "rmx_sonic_spring.h"
#include "rmx.h"
#ifndef PORT
extern GObj *wpManagerMakeWeapon(GObj *parent_gobj, void *wp_desc, Vec3f *spawn_pos, u32 flags);
extern void wpMainVelSetModelPitch(GObj *weapon_gobj);
#endif
GObj *rmxSonicUSPSpringStageSetting(GObj *fighter_gobj, Vec3f *spawn_pos)
{
    u8 *fp = (u8 *)fighter_gobj->user_data.p;
    u8 *attr = (u8 *)RMX_RA(0x80560AF0);
    RMX_SPRING_DESC(0x80560AB0);
    GObj *weapon_gobj;
    u8 *wp;
    u8 classic_flag;
    u8 *dobj;
    u8 *mobj;
    s8 prev_ground_flag;
    u32 stored_flag;
    s32 ground_line_id;
    u32 sfx;

    RMX_SPRING_OFFSET(wp_desc) = *(u32 *)(attr + 0x28);
    weapon_gobj = RMX_SPRING_MAKE(fighter_gobj, wp_desc, spawn_pos, 0x80000000U);
    if (weapon_gobj == NULL)
    {
        return NULL;
    }

    wp = (u8 *)weapon_gobj->user_data.p;
    /* Replicate PikaShared.get_thunder_playerstruct1_ hook quirk (sp_wp+0xDC == 0 in original -0x50 frame). */
    RMX_SPRING_HOOK(wp);
    *(u32 *)RMX_SPRING_AT(wp, 0x268, WPStruct, lifetime) = *(u32 *)attr;

    classic_flag = RMX_SPRING_CLASSIC(fp);
    dobj = *(u8 **)(RMX_AT(weapon_gobj, 0x74, obj));
    mobj = *(u8 **)RMX_SPRING_AT(dobj, 0x80, DObj, mobj);
    *(u16 *)RMX_SPRING_AT(mobj, 0x80, MObj, texture_id_curr) = (classic_flag != 0) ? 3 : 1;
    *(f32 *)RMX_SPRING_AT(mobj, 0x88, MObj, palette_id) = (classic_flag != 0) ? 3.0F : 1.0F;

    prev_ground_flag = RMX_SPRING_PREV(fp);
    stored_flag = RMX_SPRING_AIR(fp);
    RMX_SPRING_SLOT(fp) = weapon_gobj;
    RMX_SPRING_ENABLED(weapon_gobj) = 0;
    *(u32 *)RMX_SPRING_AT(wp, 0x150, WPStruct, attack_coll.attack_count) = 0;

    if (stored_flag == 0)
    {
        ground_line_id = *(s32 *)RMX_SPRING_AT(fp, 0xEC, FTStruct, coll_data.floor_line_id);
        if ((s32)prev_ground_flag != ground_line_id)
        {
            stored_flag = 1;
        }
        else if (ground_line_id >= 0)
        {
            *(s32 *)RMX_SPRING_AT(wp, 0xA0, WPStruct, coll_data.floor_line_id) = ground_line_id;
        }
        else
        {
            stored_flag = 1;
        }
    }
    *(u32 *)RMX_SPRING_AT(wp, 0xFC, WPStruct, ga) = stored_flag;

    sfx = (classic_flag != 0) ? 0x3DFU : 0x3D7U;
    RMX_SPRING_SOUND(weapon_gobj) = sfx;
    RMX_SPRING_PLAY(sfx);

    wpMainVelSetModelPitch(weapon_gobj);
    return weapon_gobj;
}
