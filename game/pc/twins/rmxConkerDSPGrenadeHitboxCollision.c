/* SRD twin of src/remix/callee/rmxConkerDSPGrenadeHitboxCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 96db3c308d536a33a4377f846eb21faea1e5f60183489688757b8c845989ffc8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): ConkerDSP.grenade_hitbox_collision_ (0x80557990), rmxConkerDSPGrenadeHitboxCollision from src/remix/verified/bulk164_conkerdsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxConkerDSPGrenadeBeginMain from src/remix/verified/bulk200_conker.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxConkerDSPGrenadeBeginMain srd_pull_rmxConkerDSPGrenadeHitboxCollision_rmxConkerDSPGrenadeBeginMain
#endif
#ifdef PORT  /* common.h declares fcos and friends; IDO took them undeclared */
#include <common.h>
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
#include <stddef.h>
#include <it/itremix/itremixconkergrenadevars.h>
#include <it/itmap.h>
#include <it/itfighter/itlinkbomb.h>
#else
extern f32 fcos(f32 angle);
extern f32 sinf(f32 angle);
#endif
#include "rmx.h"
void rmxConkerDSPGrenadeBeginMain(GObj *volatile gobj);
s32 rmxConkerDSPGrenadeHitboxCollision(GObj *gobj)
{
    ITStruct *ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    GObj *owner;
    u8 *owner_fp;
    u32 object_type;
    s32 port;
    s32 direction;
    s32 duration;
    volatile f32 knockback;
    volatile f32 angle;
    volatile f32 x_speed;
    f32 y_speed;
    volatile s32 stack_pad[4]; /* Local reserve for the original 0x50-byte frame. */

    rmxConkerDSPGrenadeBeginMain(gobj);
    owner = RMX_AM(RMX_FP_PTR, ip, 0x2A8, damage_gobj);
    RMX_AM(RMX_FP_PTR, ip, 0x08, owner_gobj) = owner;
    port = 4;
    if (owner != NULL)
    {
        object_type = RMX_AM(RMX_FP_U32, owner, 0x00, id);
        /* The load executes in the bne delay slot even for a nonfighter owner. */
        owner_fp = *(u8 * volatile *)RMX_AT(owner, 0x84, user_data.p);
        if (object_type == 0x3E8)
        {
            port = RMX_BYTE(owner_fp, 0x0D, FTStruct, player);
        }
    }
    *(u8 *)(RMX_AT(ip, 0x15, player)) = port;
    knockback = ((f32)RMX_AM(RMX_FP_S32, ip, 0x298, damage_queue) * 4.0F) + 10.0F;
    *(f32 *)RMX_SX(ip, 0x1C8, item_vars, offsetof(ITRemixConkerGrenadeVars, max_speed)) = knockback;
    /* a2 carries knockback. The ROM inherits a1 from BeginMain's status call;
     * using its nonzero truth value here needs confirmation on the gate VM. */
#ifdef PORT
    /* The inherited table pointer differs from nMPKineticsAir, selecting the ground branch. */
    angle = ftCommonDamageGetKnockbackAngle(ip->damage_angle, nMPKineticsGround, knockback);
    x_speed = knockback * __cosf(angle);
    y_speed = knockback * __sinf(angle);
#else
    angle = ftCommonDamageGetKnockbackAngle(RMX_AM(RMX_FP_S32, ip, 0x29C, damage_angle), 1, knockback);
    x_speed = knockback * fcos(angle);
    y_speed = knockback * sinf(angle);
#endif
    direction = (s32)(0U - RMX_AM(RMX_FP_U32, ip, 0x2A4, damage_lr));
    RMX_AM(RMX_FP_S32, ip, 0x24, lr) = direction;
    *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) = (f32)direction * x_speed;
    *(f32 *)RMX_AT(ip, 0x30, physics.vel_air.y) = y_speed;
    *(s32 *)RMX_SX(ip, 0x1D0, item_vars, offsetof(ITRemixConkerGrenadeVars, hitbox_refresh_timer)) = 16;
    *(s32 *)RMX_SX(ip, 0x1D4, item_vars, offsetof(ITRemixConkerGrenadeVars, is_hit_collide)) = 1;
    duration = (s32)(RMX_AM(RMX_FP_U32, ip, 0x2C0, lifetime) - (RMX_AM(RMX_FP_U32, ip, 0x298, damage_queue) << 1));
    if (duration < 20)
    {
        duration = 20;
    }
    RMX_AM(RMX_FP_S32, ip, 0x2C0, lifetime) = duration;
    return 0;
}

// ---- pulled in: rmxConkerDSPGrenadeBeginMain from src/remix/verified/bulk200_conker.c
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#ifdef PORT
extern ITStatusDesc *srdBsrConkerGrenadeStates(void);
#define grenade_item_states srdBsrConkerGrenadeStates()
#else
extern ITStatusDesc grenade_item_states[];
#endif
void rmxConkerDSPGrenadeBeginMain(GObj *volatile gobj)
{
    ITStruct *ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);

    /* The volatile parameter keeps gobj in its home slot for the 0x18 frame. */
    RMX_AM(RMX_IT_S32, ip, 0x10C, attack_coll.attack_state) = 1;
    itMapSetAir(ip);
    itLinkBombCommonSetHitStatusNormal(gobj);
    itMainSetStatus(gobj, grenade_item_states, 0);
}
