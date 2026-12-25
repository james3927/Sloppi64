/* SRD twin of pc/callee/rmxGoemonNSPRyoStageSetting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e0e0fbef6efb2f1fd8b571b242938e552e922e22f3e89ba5449f25f55ec7e57e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): GoemonNSP.ryo_stage_setting_ (0x80570D5C), rmxGoemonNSPRyoStageSetting from src/remix/verified/bulk060_goemonnsp_p0.c.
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
#include "rmx.h"
#ifdef PORT
#include <wp/weapon.h>
#include <wp/wpmanager.h>
#include <ft/ftremix/goemon/ftremixgoemonryo.h>
#include <ft/ftremix/goemon/ftremixryoprops.h>
#include <sys/utils.h>
extern const FTRemixGoemonRyoProperties *srdRyoPrepare(FTStruct *, WPDesc *, WPDesc *, sb32);
extern void srdRyoRotate(GObj *);
#define RYO_VARS(wp) ((FTRemixGoemonRyoVars *)&(wp)->weapon_vars)
#else
extern u8 ryo_properties_struct[];
extern u8 sparkle_effect_projectile_struct[];
extern u8 fire_ryo_properties_struct[];
extern u8 fire_effect_projectile_struct[];
extern u8 ryo_projectile_struct[];
extern GObj *wpManagerMakeWeapon(GObj *fighter_gobj, void *weapon_desc, Vec3f *pos, u32 flags);
extern s32 wpManagerGetGroupID(void);
extern void RMX_XN(func_800269C0_275C0)(s32 sfx_id);
extern f32 fcos(f32 angle);
#define RMX_G_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_G_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_G_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
void rmxGoemonNSPRyoRotation(GObj *weapon_gobj);
#endif
extern sb32 ryo_blast_zone_(GObj *); RMX_XL(ryo_blast_zone_, srdRyoBlastZone)
GObj *rmxGoemonNSPRyoStageSetting(GObj *fighter_gobj, Vec3f *pos)
{
#ifdef PORT
    WPDesc projectile, sparkle;
    const FTRemixGoemonRyoProperties *props;
#else
    u8 *props = ryo_properties_struct;
    u8 *effect_desc = sparkle_effect_projectile_struct;
#endif
    FTStruct *fp = ftGetStruct(fighter_gobj);
    GObj *ryo;
    GObj *effect;
#ifdef PORT
    WPStruct *ws;
#else
    void *ws;
#endif
    s32 id;
    f32 angle;
    f32 speed;
    /* the stale end_main_ stack word the asm's hook stores at wp+0x7C (header note): entry sp + 0x0C */
#ifdef PORT
    s32 charged = RMX_FWM(RMX_G_S32, s32, fp, 0x0B1C);
    props = srdRyoPrepare(fp, &projectile, &sparkle, charged);
    ryo = wpManagerMakeWeapon(fighter_gobj, &projectile, pos, WEAPON_FLAG_COLLPROJECT);
#else
    s32 stale = *(s32 *)((u8 *)&fighter_gobj + 0x0C);

    if (RMX_FWM(RMX_G_S32, s32, fp, 0x0B1C) != 0)
    {
        props = fire_ryo_properties_struct;
        effect_desc = fire_effect_projectile_struct;
    }
    RMX_G_S32(ryo_projectile_struct, 0x0C) = RMX_G_S32(props, 0x28); /* hitbox offset (delay slot before the call) */
    ryo = wpManagerMakeWeapon(fighter_gobj, ryo_projectile_struct, pos, 0x80000000);
#endif
    if (ryo == NULL)
    {
        return NULL;
    }
    id = wpManagerGetGroupID();
#ifdef PORT
    /* The driver owns the native weapon header. The N64 register spill and
     * stale o32 home slot have no counterpart in a host weapon. */
    ws = wpGetStruct(ryo);
    RYO_VARS(ws)->linked_gobj = NULL;
    ws->group_id = id;
    {
        effect = wpManagerMakeWeapon(fighter_gobj, &sparkle, pos, 0);
#else
    ws = RMX_AM(RMX_G_PTR, ryo, 0x84, user_data.p);
    /* Match PikaShared.get_thunder_playerstruct1_ (0x80165684) side effects on wp+0x78 / wp+0x7C */
    if (effect_desc != NULL)
    {
        RMX_G_S32(ws, 0x0078) = RMX_G_S32(effect_desc, 0x08);
    }
    RMX_AM(RMX_G_S32, ws, 0x007C, coll_data.cliffcatch_coll.y) = stale;
    RMX_AM(RMX_G_S32, ws, 0x01B8, attack_coll.attack_pos[1].pos_curr.y) = 0;
    RMX_AM(RMX_G_S32, ws, 0x0264, group_id) = id;
    if (effect_desc != NULL)
    {
        effect = wpManagerMakeWeapon(fighter_gobj, effect_desc, pos, 0);
#endif
        if (effect != NULL)
        {
#ifdef PORT
            WPStruct *ews = wpGetStruct(effect);
            ews->group_id = ws->group_id;
            RYO_VARS(ws)->linked_gobj = effect;
            RYO_VARS(ews)->charge_flag = 0;
            RYO_VARS(ews)->linked_gobj = ryo;
#else
            void *ews = RMX_AM(RMX_G_PTR, effect, 0x84, user_data.p);

            RMX_G_S32(ews, 0x0078) = RMX_G_S32(effect_desc, 0x08);
            RMX_AM(RMX_G_S32, ews, 0x007C, coll_data.cliffcatch_coll.y) = stale;
            RMX_AM(RMX_G_S32, ews, 0x0264, group_id) = RMX_AM(RMX_G_S32, ws, 0x0264, group_id);
            RMX_G_PTR(ws, 0x01B8) = effect;
            RMX_AM(RMX_G_S32, ews, 0x01B4, attack_coll.attack_pos[1].pos_curr.x) = 0;
            RMX_G_PTR(ews, 0x01B8) = ryo;
#endif
        }
    }
#ifdef PORT
    ws->proc_dead = ryo_blast_zone_;
    ws->lifetime = props->duration;
    RYO_VARS(ws)->charge_flag = charged;
    angle = (fp->ga == nMPKineticsGround) ? props->initial_angle_ground : props->initial_angle_air;
    if (charged != 0)
#else
    RMX_AM(RMX_G_PTR, ws, 0x0298, proc_dead) = ryo_blast_zone_;
    RMX_AM(RMX_G_S32, ws, 0x0268, lifetime) = RMX_G_S32(props, 0x00);
    RMX_AM(RMX_G_S32, ws, 0x01B4, attack_coll.attack_pos[1].pos_curr.x) = RMX_FWM(RMX_G_S32, s32, fp, 0x0B1C);
    angle = (RMX_AM(RMX_G_S32, fp, 0x014C, ga) == 0) ? RMX_G_F32(props, 0x18) : RMX_G_F32(props, 0x1C);
    if (RMX_FWM(RMX_G_S32, s32, fp, 0x0B1C) != 0)
#endif
    {
        func_800269C0_275C0(27); /* SFX_RYO_FIRE */
    }
#ifdef PORT
    speed = props->initial_speed;
    ws->physics.vel_air.x = (__cosf(angle) * speed) * (f32)fp->lr;
    ws->physics.vel_air.y = __sinf(angle) * speed;
    DObjGetStruct(ryo)->mobj->palette_id = 0.0F;
    srdRyoRotate(ryo);
#else
    speed = RMX_G_F32(props, 0x20);
    RMX_AM(RMX_G_F32, ws, 0x20, physics.vel_air.x) = (fcos(angle) * speed) * (f32)RMX_AM(RMX_G_S32, fp, 0x0044, lr);
    RMX_AM(RMX_G_F32, ws, 0x24, physics.vel_air.y) = sinf(angle) * speed;
    RMX_G_F32(RMX_G_PTR(RMX_AM(RMX_G_PTR, ryo, 0x74, obj), 0x80), 0x88) = RMX_G_F32(props, 0x2C);
    rmxGoemonNSPRyoRotation(ryo);
#endif
    return ryo;
}
