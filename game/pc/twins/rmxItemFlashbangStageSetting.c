/* SRD twin of src/remix/verified/b2_118_item_flashbang_stage_setting.c (T9-4, Item.Flashbang.flashbang_stage_setting_).
 * source-sha256-lf: 30ff3c92f0925cb6bf6e1268e299f6cf4af33d3f550f329bf8900828263c4843
 * PC seam: itremixflashbang.c:itRemixFlashbangMakeItem. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-2a): strict 3000 frames IDENTICAL; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-dsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_118_item_flashbang_stage_setting.c.
 * Candidate: docs/loop/steer/new-units-2a/b2_118_item_flashbang_stage_setting.c sha1 a975e5c9fdf387b17a3ccf3852710a202a95b05d. */
/* project unit b2_118_item_flashbang_stage_setting (Item.Flashbang): rmxItemFlashbangStageSetting
 * Draft: src/remix/bulk-batch2/b2_118_item_flashbang_stage_setting.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/items/Flashbang.asm (Item.Flashbang.flashbang_stage_setting_), project. */
/* REACH: Peppy; down special (PeppyDSP.main_ calls Item.Flashbang.flashbang_stage_setting_); when the moveset spawn trigger spawns the Flashbang grenade (item id 0x4A) */
/* a0 = fighter_gobj, a1 = item_desc (Item.Flashbang.item_info_array), a2 = pos, a3 = vel; forwards a0..a3 + flags 0 to itManagerMakeItem (0x8016E174).
 * Attrs at Item.Flashbang.flashbang_attributes.struct: +0x00 duration (u32), +0x08 max_speed (u32 word copy), +0x10 angle (f32).
 * fp offsets: +0x0C team (u8), +0x0D port (u8), +0x44 lr (s32), +0x78 coll_data (ptr at +0x78), +0xADC active item ptr, +0xB20 throw speed (s32).
 * ip offsets: +0x08 owner_gobj, +0x14 team, +0x15 player, +0x2C/+0x30/+0x34 vel x/y/z, +0x100/+0x10C/+0x110/+0x140/+0x144/+0x148 hitbox/damage/kb,
 * +0x158 flags (|=0x10), +0x1C4 owner fp, +0x1C8 max_speed, +0x1CC/+0x1D0/+0x1D4 item vars, +0x248 hurtbox, +0x2C0 duration, +0x2CE flags (|=0x80),
 * +0x354 unk=4, +0x398 blast zone proc. */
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


RMX_HOME_DECL(u8, rmxItemFlashbangAttributes); /* 0x8044E118 (Item.Flashbang.flashbang_attributes.struct) */
extern void RMX_XN(rmxItemFlashbangBlastZone)(GObj *gobj); /* 0x8044EAE8 (Item.Flashbang.flashbang_blast_zone_) */

extern f32 fcos(f32 angle); /* 0x80035CD0, decomp symbol */
extern f32 sinf(f32 angle); /* 0x800303F0, decomp symbol */

// Address:  0x8044E1C8
GObj *rmxItemFlashbangStageSetting(GObj *fighter_gobj, void *item_desc, Vec3f *pos, Vec3f *vel)
{
    GObj *item;
    u8 *ip;
    u8 *joint;
    u8 *fp;
    f32 angle;
    f32 trig;
    f32 speed;
    f32 direction;

    item = itManagerMakeItem(fighter_gobj, item_desc, pos, vel, 0);
    if (item == NULL)
    {
        return item;
    }

    ip = RMX_AM(RMX_FP_PTR, item, 0x84, user_data.p);
    joint = RMX_AM(RMX_FP_PTR, item, 0x74, obj);
    gcAddXObjForDObjFixed((DObj *)joint, 0x2E, 0);
    gcAddXObjForDObjFixed((DObj *)RMX_AM(RMX_FP_PTR, RMX_CAST(DObj, joint), 0x10, child), 0x2E, 0);

    RMX_FLASH_REHIT(ip);
    RMX_AM(RMX_FP_U32, RMX_CAST(ITStruct, ip), 0x2C0, lifetime) = RMX_FP_U32(RMX_HOME_PTR(u8, rmxItemFlashbangAttributes), 0x00);
    RMX_FLASH_WORD(RMX_FP_S32, ip, 0x354) = 4;
    angle = *(f32 *)(RMX_HOME_PTR(u8, rmxItemFlashbangAttributes) + 0x10);
    trig = RMX_FLASH_COS(angle);

    fp = RMX_AM(RMX_FP_PTR, fighter_gobj, 0x84, user_data.p);
    direction = (f32)RMX_AM(RMX_FP_S32, RMX_CAST(FTStruct, fp), 0x44, lr);
    speed = (f32)RMX_FWM(RMX_FP_S32, s32, RMX_CAST(FTStruct, fp), 0xB20);
    *(f32 *)(RMX_BYTES(ip, 0x2C, ITStruct, physics.vel_air.x)) = (speed * trig) * direction;

    trig = sinf(angle);

    RMX_AM(RMX_FP_PTR, RMX_CAST(ITStruct, ip), 0x08, owner_gobj) = fighter_gobj;
    fp = RMX_AM(RMX_FP_PTR, fighter_gobj, 0x84, user_data.p);
    RMX_BYTE(ip, 0x14, ITStruct, team) = RMX_BYTE(fp, 0x0C, FTStruct, team);
    RMX_BYTE(ip, 0x15, ITStruct, player) = RMX_BYTE(fp, 0x0D, FTStruct, player);
    RMX_FLASH_ACTIVE(fp, ip);
    RMX_FLASH_WORD(RMX_FP_PTR, ip, 0x1C4) = fp;
    speed = (f32)RMX_FWM(RMX_FP_S32, s32, RMX_CAST(FTStruct, fp), 0xB20);
    *(f32 *)(RMX_BYTES(ip, 0x30, ITStruct, physics.vel_air.y)) = speed * trig;
    RMX_AM(RMX_FP_U32, RMX_CAST(ITStruct, ip), 0x34, physics.vel_air.z) = 0;
    RMX_AM(RMX_FP_S32, RMX_CAST(ITStruct, ip), 0x248, damage_coll.hitstatus) = 1;
    RMX_AM(RMX_FP_S32, RMX_CAST(ITStruct, ip), 0x10C, attack_coll.attack_state) = 1;
    RMX_AM(RMX_FP_S32, RMX_CAST(ITStruct, ip), 0x110, attack_coll.damage) = 1;
    RMX_FLASH_DAMAGE_ALL(ip);
    RMX_FLASH_WORD(RMX_FP_U32, ip, 0x1C8) = RMX_FP_U32(RMX_HOME_PTR(u8, rmxItemFlashbangAttributes), 0x08);
    RMX_FLASH_WORD(RMX_FP_U32, ip, 0x1CC) = 0;
    RMX_FLASH_WORD(RMX_FP_S32, ip, 0x1D0) = 0;
    RMX_FLASH_WORD(RMX_FP_S32, ip, 0x1D4) = 0;
    RMX_FLASH_DEAD(ip);
    RMX_AM(RMX_FP_U32, RMX_CAST(ITStruct, ip), 0x100, coll_data.cliff_id) = 0;
    RMX_AM(RMX_FP_S32, RMX_CAST(ITStruct, ip), 0x140, attack_coll.knockback_scale) = 0;
    RMX_AM(RMX_FP_S32, RMX_CAST(ITStruct, ip), 0x144, attack_coll.knockback_weight) = 0;
    RMX_AM(RMX_FP_S32, RMX_CAST(ITStruct, ip), 0x148, attack_coll.knockback_base) = 1;

    fp = RMX_AM(RMX_FP_PTR, fighter_gobj, 0x84, user_data.p);
    mpCommonRunItemCollisionDefault(item, (Vec3f *)RMX_AM(RMX_FP_PTR, RMX_CAST(FTStruct, fp), 0x78, coll_data.p_translate), (MPCollData *)(RMX_BYTES(fp, 0x78, FTStruct, coll_data)));
    return item;
}
