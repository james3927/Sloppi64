/* SRD twin of pc/callee/rmxConkerDSPGrenadeStageSetting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 15d26b30991e005a173d1224963794cc0352c3c32622015794fecf522dbddd51
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_stage_setting_ (0x805571B8), rmxConkerDSPGrenadeStageSetting from src/remix/verified/bulk164_conkerdsp.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
#define fcos __cosf
#else
extern f32 fcos(f32 angle);
extern f32 sinf(f32 angle);
#endif
#ifdef PORT
extern sb32 itRemixConkerGrenadeProcDead(GObj *);
extern GObj *srdBsrConkerCreate(GObj *, ITDesc *, Vec3f *, Vec3f *, u32);
#define itManagerMakeItem srdBsrConkerCreate
#else
extern void rmxConkerDSPGrenadeBlastZone(GObj *gobj);
#endif
extern u8 grenade_attributes_struct[];
#ifdef PORT
#include <stddef.h>
#include <it/itremix/itremixconkergrenadevars.h>
#include <sys/objman.h>
#endif
#include "rmx.h"
#ifdef PORT
GObj *rmxConkerDSPGrenadeStageSetting(GObj *gobj, ITDesc *kind, Vec3f *pos, Vec3f *vel)
#else
GObj *rmxConkerDSPGrenadeStageSetting(GObj *gobj, s32 kind, Vec3f *pos, Vec3f *vel)
#endif
{
    GObj *item;
    ITStruct *ip;
    DObj *joint;
    FTStruct *fp;
    f32 angle;
    f32 trig;
    f32 speed;
    f32 direction;
    volatile s32 stack_pad[4]; /* Local reserve for the original 0x60-byte frame. */

    /* The fifth argument is the zero stored at 0x10(sp). */
    item = itManagerMakeItem(gobj, kind, pos, vel, 0);
    if (item == NULL)
    {
        return item;
    }

    ip = RMX_AM(RMX_FP_PTR, item, 0x84, user_data.p);
    joint = RMX_AM(RMX_FP_PTR, item, 0x74, obj);
    gcAddXObjForDObjFixed((DObj *)joint, 0x2E, 0);
    gcAddXObjForDObjFixed((DObj *)RMX_AM(RMX_FP_PTR, joint, 0x10, child), 0x2E, 0);

    RMX_BS(u8, ip, 0x158, 0x10, (ip->attack_coll.can_rehit_shield = 1));
    RMX_AM(RMX_FP_U32, ip, 0x2C0, lifetime) = *(u32 *)(grenade_attributes_struct + 0x00);
    *(s32 *)RMX_SX(ip, 0x354, item_vars, offsetof(ITRemixConkerGrenadeVars, unk_0x354)) = 4;
    angle = *(f32 *)(grenade_attributes_struct + 0x10);
    trig = fcos(angle);
    fp = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    direction = (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
    speed = (f32)RMX_FWMO(RMX_FP_S32, s32, fp, 0xB20, 0x0B18);
    *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) = (speed * trig) * direction;

    trig = sinf(angle);
    RMX_AM(RMX_FP_PTR, ip, 0x08, owner_gobj) = gobj;
    fp = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    RMX_IX(ip, 0x14, team, 0) = RMX_IX(fp, 0x0C, team, 0);
    RMX_IX(ip, 0x15, player, 0) = RMX_IX(fp, 0x0D, player, 0);
#ifdef PORT
    /* BSR keeps the active GObj, Remix its item struct. */
    *(GObj **)&fp->passive_vars = item;
#else
    RMX_AM(RMX_FP_PTR, fp, 0xADC, passive_vars.link.boomerang_gobj) = ip;
#endif
    *(FTStruct **)RMX_SX(ip, 0x1C4, item_vars, offsetof(ITRemixConkerGrenadeVars, fp)) = fp;
    speed = (f32)RMX_FWMO(RMX_FP_S32, s32, fp, 0xB20, 0x0B18);
    *(f32 *)RMX_AT(ip, 0x30, physics.vel_air.y) = speed * trig;
    RMX_AM(RMX_FP_U32, ip, 0x34, physics.vel_air.z) = 0;
    RMX_AM(RMX_FP_S32, ip, 0x248, damage_coll.hitstatus) = 1;
    RMX_AM(RMX_FP_S32, ip, 0x10C, attack_coll.attack_state) = 1;
    RMX_BS(u16, ip, 0x2CE, 0x80, (ip->is_damage_all = 1));
    *(u32 *)RMX_SX(ip, 0x1C8, item_vars, offsetof(ITRemixConkerGrenadeVars, max_speed)) = *(u32 *)(grenade_attributes_struct + 0x08);
    *(u32 *)RMX_SX(ip, 0x1CC, item_vars, offsetof(ITRemixConkerGrenadeVars, rotation_direction)) = 0;
    *(s32 *)RMX_SX(ip, 0x1D0, item_vars, offsetof(ITRemixConkerGrenadeVars, hitbox_refresh_timer)) = 0;
    *(s32 *)RMX_SX(ip, 0x1D4, item_vars, offsetof(ITRemixConkerGrenadeVars, is_hit_collide)) = 0;
#ifdef PORT
    /* The host callback also signals destruction after the clear. */
    ip->proc_dead = itRemixConkerGrenadeProcDead;
#else
    *(void (**)(GObj *))RMX_AT(ip, 0x398, proc_dead) = rmxConkerDSPGrenadeBlastZone;
#endif
    RMX_AM(RMX_FP_U32, ip, 0x100, coll_data.cliff_id) = 0;

    fp = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
#ifdef PORT
    mpCommonRunItemCollisionDefault(item, fp->coll_data.p_translate, &fp->coll_data);
#else
    mpCommonRunItemCollisionDefault(item, RMX_AM(RMX_FP_PTR, fp, 0x78, coll_data.p_translate), (Vec3f *)RMX_AT(fp, 0x78, coll_data));
#endif
    return item;
}
