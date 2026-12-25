/* SRD twin of src/remix/verified/b2_126_item_flashbang_hitbox_collision.c (T9-4, Item.Flashbang.flashbang_hitbox_collision_).
 * source-sha256-lf: 4519ce61ee68d8eafdccf84095c40a6354de1e194a79e5319844925f0ef5eb30
 * PC seam: itremixflashbang.c:itRemixFlashbangProcDamage. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-2a): strict 3000 frames IDENTICAL; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-dsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_126_item_flashbang_hitbox_collision.c.
 * Candidate: docs/loop/steer/new-units-2a/b2_126_item_flashbang_hitbox_collision.c sha1 03194475f848d969f6df48e500ce8e219f4b8105. */
/* project unit b2_126_item_flashbang_hitbox_collision (Item.Flashbang): rmxItemFlashbangHitboxCollision
 * Draft: src/remix/bulk-batch2/b2_126_item_flashbang_hitbox_collision.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/items/Flashbang.asm (Item.Flashbang.flashbang_hitbox_collision_), project. */
/* REACH: Peppy; down special (Flashbang grenade) hitbox collision callback (proc_damage in Item.Flashbang.flashbang_item_states); an attack hitbox strikes an active Flashbang grenade (s159-peppy-roy-dsp) */
/* Ids: nGCCommonKindFighter 0x3E8, no combo port 4, refresh timer 16 (0x10), fuse clamp 4.
 * Offsets: gobj 0x00 id, 0x84 user_data (ip/fp); fp 0x0D port; ip 0x08 owner_gobj, 0x15 combo port, 0x24 lr,
 * 0x2C/0x30 vel x/y, 0x1C8 max speed, 0x1D0 hitbox refresh timer, 0x1D4 hitbox collision flag,
 * 0x298 hit damage, 0x29C hit angle, 0x2A4 hit lr, 0x2A8 attacker gobj, 0x2C0 remaining duration.
 * Floats: 4.0 = 0x40800000, 10.0 = 0x41200000 (both exact). Returns 0 (keep item). */
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#define _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_

/*
 * Derived from 2gifts/smashremix-plus-extra-3ds@d7c1ece
 * Smash Remix 2.0.1 Callback Family Translations (project batch 2, 28 Nov 2026: unplanned IN/UNSURE routines that pass triage_new.py)
 *
 * Types, structs, prototypes, and constants adhering to VetriTheRetri/ssb-decomp-re conventions.
 * Self-contained: only decomp-style types and engine prototypes (no ROM bytes).
 */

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

/* Helper macros for Remix-specific status variables in fp and ip */
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))

#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */


extern void rmxItemFlashbangBeginMain(GObj *gobj); /* 0x8044E6BC (Item.Flashbang.flashbang_begin_main_) */
RMX_HOME_DECL(u8, rmxItemFlashbangItemStates); /* 0x8044E144 (Item.Flashbang.flashbang_item_states) */
extern f32 fcos(f32 angle); /* 0x80035CD0, decomp symbol */

// Address:  0x8044E9E8
sb32 rmxItemFlashbangHitboxCollision(GObj *gobj)
{
    u8 *ip = *(u8 **)(RMX_AT(gobj, 0x84, user_data.p));
    GObj *owner;
    u8 *owner_fp;
    u32 object_type;
    s32 port;
    s32 direction;
    s32 duration;
    f32 knockback;
    f32 angle;
    f32 x_speed;
    f32 y_speed;

    rmxItemFlashbangBeginMain(gobj);
    owner = RMX_AM(RMX_FP_PTR, RMX_CAST(ITStruct, ip), 0x2A8, damage_gobj);
    RMX_AM(RMX_FP_PTR, RMX_CAST(ITStruct, ip), 0x08, owner_gobj) = owner;
    port = 4;
    if (owner != NULL)
    {
        object_type = RMX_AM(RMX_FP_U32, owner, 0x00, id);
        /* Delay-slot load of owner+0x84 runs even when object_type != 0x3E8. */
        owner_fp = *(u8 * volatile *)(RMX_AT(owner, 0x84, user_data.p));
        if (object_type == 0x3E8)
        {
            port = RMX_BYTE(owner_fp, 0x0D, FTStruct, player);
        }
    }
    RMX_BYTE(ip, 0x15, ITStruct, player) = port;
    knockback = ((f32)RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x298, damage_queue) * 4.0F) + 10.0F;
    *(f32 *)(RMX_FLASH_VAR(ip, 0x1C8)) = knockback;
    /* The asm does not reload a1 before ftCommonDamageGetKnockbackAngle; it inherits
     * Item.Flashbang.flashbang_item_states left in a1 by flashbang_begin_main_'s itMainSetStatus call. */
    angle = ftCommonDamageGetKnockbackAngle(RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x29C, damage_angle), RMX_FLASH_GA(), knockback);
    x_speed = knockback * RMX_FLASH_COS(angle);
    y_speed = knockback * sinf(angle);
    direction = (s32)(0U - RMX_AM(RMX_FP_U32, RMX_CAST(ITStruct, ip), 0x2A4, damage_lr));
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x24, lr) = direction;
    *(f32 *)(RMX_BYTES(ip, 0x2C, ITStruct, physics.vel_air.x)) = (f32)direction * x_speed;
    *(f32 *)(RMX_BYTES(ip, 0x30, ITStruct, physics.vel_air.y)) = y_speed;
    RMX_FLASH_WORD(RMX_IT_S32, ip, 0x1D0) = 16;
    RMX_FLASH_WORD(RMX_IT_S32, ip, 0x1D4) = 1;
    duration = RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x2C0, lifetime);
    if (duration >= 4)
    {
        duration = 4;
    }
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x2C0, lifetime) = duration;
    return 0;
}
