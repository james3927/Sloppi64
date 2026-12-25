/* SRD twin of pc/callee/rmxItemTurnipStageSetting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: de156fcc229085faeb7b780334c67f8e4ac3af416f3299388f96a351aa832ade
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): Item.Turnip.stage_setting_ (0x80450D08), rmxItemTurnipStageSetting from src/remix/verified/rc_80450d08_item_turnip_stage_setting.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#ifdef PORT
#include <it/itmanager.h>
#include <if/ifcommon.h>
#include <sys/utils.h>
#endif
#include "rmx.h"
#ifdef PORT
GObj *rmxItemTurnipStageSetting(GObj *parent, Vec3f *pos, Vec3f *vel, u32 flags, ITDesc *desc) {
    GObj *item_gobj;
    DObj *dobj;
    MObj *mobj;
    Vec3f *pos_ptr;
    Vec3f saved_pos;
    ITStruct *ip;
#else
void *rmxItemTurnipStageSetting(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *item_gobj;
    void *dobj;
    void *mobj;
    Vec3f *pos_ptr;
    Vec3f saved_pos;
    void *ip;
#endif
    s32 rand_val;
    s32 damage;
    s16 face_idx;
#ifdef PORT
    GObj *item_gobj2;
    DObj *dobj2;
    MObj *mobj2;

    item_gobj = itManagerMakeItem(parent, desc, pos, vel, flags);
#else
    void *item_gobj2;
    void *dobj2;
    void *mobj2;

    item_gobj = RMX_CF(0x8016E174, void *(*)(s32, u32, s32, s32, s32), itManagerMakeItem)(arg0, 0x80450C38U, arg1, arg2, arg3);
#endif
    if (item_gobj != NULL) {
#ifdef PORT
        dobj = DObjGetStruct(item_gobj);
        mobj = dobj->mobj;
        mobj->texture_id_curr = 5;
        pos_ptr = &dobj->translate.vec.f;
#else
        dobj = *(void **)(RMX_AT(item_gobj, 0x74, obj));
        mobj = *(void **)(RMX_AT(dobj, 0x80, mobj));
        *(s16 *)(RMX_AT(mobj, 0x80, texture_id_curr)) = 5;

        pos_ptr = (Vec3f *)((u8 *)dobj + 0x1C);
#endif
        saved_pos = *pos_ptr;

#ifdef PORT
        ip = itGetStruct(item_gobj);
        ip->multi = 0;
        itMainClearOwnerStats(item_gobj);
        gcAddXObjForDObjFixed(dobj, 0x2E, 0);
#else
        ip = *(void **)(RMX_AT(item_gobj, 0x84, user_data.p));
        *(s16 *)(RMX_AT(ip, 0x33E, multi)) = 0;

        RMX_CF(0x8017279C, void (*)(void *), itMainClearOwnerStats)(item_gobj);
        RMX_CF(0x80008CC0, void (*)(void *, s32, s32), gcAddXObjForDObjFixed)(dobj, 0x2E, 0);
#endif

        *pos_ptr = saved_pos;

#ifdef PORT
        ip->damage_coll.hitstatus = nGMHitStatusNone;
        ip->attack_coll.attack_state = nGMAttackStateOff;
        /* Native turnip overlay stores throw_timer, refresh timer and collision flag. */
        *(s32 *)RMX_SX(ip, 0x1CC, item_vars, 0) = 0;
        *(s32 *)RMX_SX(ip, 0x1D0, item_vars, 4) = 0;
        *(s32 *)RMX_SX(ip, 0x1D4, item_vars, 8) = 0;
        ip->proc_dead = NULL;
        ip->multi = 0;
        ip->attack_coll.knockback_scale = 0x3C;
        ip->attack_coll.knockback_base = 0x19;
        ip->attack_coll.angle = 0x169;
        ip->attack_coll.fgm_id = 0x38;
        rand_val = syUtilsRandIntRange(0x3A);
#else
        *(s32 *)(RMX_AT(ip, 0x248, damage_coll.hitstatus)) = 0;
        *(s32 *)(RMX_AT(ip, 0x10C, attack_coll.attack_state)) = 0;
        *(s32 *)(RMX_AT(ip, 0x1CC, attack_coll.attack_pos[1].pos_curr.z)) = 0;
        *(s32 *)(RMX_AT(ip, 0x1D0, attack_coll.attack_pos[1].pos_prev.x)) = 0;
        *(s32 *)(RMX_AT(ip, 0x1D4, attack_coll.attack_pos[1].pos_prev.y)) = 0;
        *(s32 *)((u8 *)ip + 0x398) = 0;
        *(s16 *)(RMX_AT(ip, 0x33E, multi)) = 0;
        *(s32 *)(RMX_AT(ip, 0x140, attack_coll.knockback_scale)) = 0x3C;
        *(s32 *)(RMX_AT(ip, 0x148, attack_coll.knockback_base)) = 0x19;
        *(s32 *)(RMX_AT(ip, 0x13C, attack_coll.angle)) = 0x169;
        *(s16 *)(RMX_AT(ip, 0x156, attack_coll.fgm_id)) = 0x38;

        rand_val = RMX_CF(0x80018994, s32 (*)(s32), syUtilsRandIntRange)(0x3A);
#endif
        if (rand_val < 0x34) {
            damage = 2;
            face_idx = 6;
        } else if (rand_val >= 0x36) {
            face_idx = 3;
            damage = 6;
        } else if (rand_val == 0x35) {
            face_idx = 5;
            damage = 0xC;
        } else {
            face_idx = 4;
            damage = 0x1E;
        }

#ifdef PORT
        item_gobj2 = ip->item_gobj;
        dobj2 = DObjGetStruct(item_gobj2);
        mobj2 = dobj2->mobj;
        mobj2->texture_id_curr = face_idx;
        ip->attack_coll.damage = damage;
        /* Keep the port's itManagerMakeItem default for the unused flag.
         * The N64 branch sets bit 2 at 0x2D3. */
        dobj->rotate.vec.f.z = 0.0F;
        ip->arrow_gobj = ifCommonItemArrowMakeInterface(ip);
#else
        item_gobj2 = *(void **)(RMX_AT(ip, 4, item_gobj));
        dobj2 = *(void **)(RMX_AT(item_gobj2, 0x74, obj));
        mobj2 = *(void **)(RMX_AT(dobj2, 0x80, mobj));
        *(s16 *)(RMX_AT(mobj2, 0x80, texture_id_curr)) = face_idx;
        *(s32 *)(RMX_AT(ip, 0x110, attack_coll.damage)) = damage;
        RMX_BS(u8, ip, 0x2D3, 4, ((ip)->is_unused_item_bool = 1));
        *(f32 *)(RMX_AT(dobj, 0x38, rotate.vec.f.z)) = 0.0F;
        *(s32 *)((u8 *)ip + 0x348) = RMX_CF(0x80111EC0, s32 (*)(void *), ifCommonItemArrowMakeInterface)(ip);
#endif
    }
    return item_gobj;
}
