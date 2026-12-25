/* SRD twin of src/remix/verified/b2_125_item_flashbang_hurtbox_collision.c (T9-4, Item.Flashbang.flashbang_hurtbox_collision_).
 * source-sha256-lf: fdd874e4812654dca092f07235fe04660a1b2e91c3554aa768ee1b79c6ad2088
 * PC seam: itremixflashbang.c:itRemixFlashbangProcHurtbox. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-5b): strict 3000 frames IDENTICAL on an existing rec/ recording found by the reach index; static check clean; asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn sc4-f33-1, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_125_item_flashbang_hurtbox_collision.c.
 * Candidate: docs/loop/steer/new-units-5b/b2_125_item_flashbang_hurtbox_collision.c sha1 c4a9ddd7f08c211da7fc3a864f624402e492fa52. */
/* project unit b2_125_item_flashbang_hurtbox_collision (Item.Flashbang): rmxItemFlashbangHurtboxCollision
 * Draft: src/remix/bulk-batch2/b2_125_item_flashbang_hurtbox_collision.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/items/Flashbang.asm (Item.Flashbang.flashbang_hurtbox_collision_), project. */
/* REACH: any; Flashbang item (items/Flashbang.asm) active/thrown or resting (proc_hit callback); the Flashbang hitbox collides with a fighter hurtbox */
/* Offsets: gobj 0x84 ip (ITStruct); ip 0x2C/0x30 vel x/y, 0x10C hitbox active state, 0x1D0 hitbox refresh timer,
 * 0x1D4 hit-by-attack flag (cleared unconditionally in bnez delay slot), 0x2C0 fuse duration (clamped >= 12).
 * Floats: 0.5 = 0x3F000000, 5.0 = 0x40A00000 (both exact). cvt.w.s rounds speed (>= 0) to nearest even. */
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


extern void rmxItemFlashbangBeginMain(GObj *item_gobj); /* 0x8044e6bc (Item.Flashbang.flashbang_begin_main_) */

// Address:  0x8044e948
sb32 rmxItemFlashbangHurtboxCollision(GObj *item_gobj)
{
    u8 *ip;
    f32 vx;
    f32 vy;
    f32 speed;
    f32 new_vy;
    f32 frac;
    s32 hit_flag;
    s32 spd_i;
    u32 dec;
    s32 duration;

    rmxItemFlashbangBeginMain(item_gobj);
    ip = *(u8 **)(RMX_AT(item_gobj, 0x84, user_data.p));
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x10C, attack_coll.attack_state) = 0;

    vx = *(f32 *)(RMX_BYTES(ip, 0x2C, ITStruct, physics.vel_air.x));
    vy = *(f32 *)(RMX_BYTES(ip, 0x30, ITStruct, physics.vel_air.y));
    speed = sqrtf((vx * vx) + (vy * vy));
    new_vy = (speed * 0.5F) + 5.0F;

    hit_flag = RMX_FLASH_WORD(RMX_IT_S32, ip, 0x1D4);
    RMX_FLASH_WORD(RMX_IT_S32, ip, 0x1D4) = 0;
    if (hit_flag == 0)
    {
        RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x2C, physics.vel_air.x) = 0;
        *(f32 *)(RMX_BYTES(ip, 0x30, ITStruct, physics.vel_air.y)) = new_vy;
    }

    RMX_FLASH_WORD(RMX_IT_S32, ip, 0x1D0) = 0;

    /* cvt.w.s, round to nearest even (speed >= 0.0F) */
    spd_i = (s32)speed;
    frac = speed - (f32)spd_i;
    if (frac > 0.5F)
    {
        spd_i++;
    }
    else if (frac == 0.5F)
    {
        spd_i += (spd_i & 1);
    }

    dec = (u32)spd_i + ((u32)spd_i >> 1);
    duration = (s32)((u32)RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x2C0, lifetime) - dec);
    if (duration < 12)
    {
        duration = 12;
    }
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x2C0, lifetime) = duration;
    return 0;
}
