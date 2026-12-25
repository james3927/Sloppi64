/* SRD twin of src/remix/verified/b2_122_item_flashbang_explosion.c (T9-4, Item.Flashbang.flashbang_explosion_).
 * source-sha256-lf: d6cc0889080baa21f0db9778cd667dd417992d00355763dea911054e82aba062
 * PC seam: itremixflashbang.c:itRemixFlashbangExplode. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-2a): strict 3000 frames IDENTICAL; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-dsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_122_item_flashbang_explosion.c.
 * Candidate: docs/loop/steer/new-units-2a/b2_122_item_flashbang_explosion.c sha1 2cc01ffd0db18d36b5e68ffff313a1ae0fc5dc92. */
/* project unit b2_122_item_flashbang_explosion (Item.Flashbang): rmxItemFlashbangExplosion
 * Draft: src/remix/bulk-batch2/b2_122_item_flashbang_explosion.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/items/Flashbang.asm (Item.Flashbang.flashbang_explosion_), project. */
/* REACH: Peppy (down special), Piano (down special), or any fighter (Flashbang item); Flashbang detonation (Item.Flashbang.flashbang_explosion_); runs when the flashbang explodes */
/* a0 = item GObj; gobj 0x74 DObj (+0x54 flags = 2 hidden), gobj 0x84 ip (0x2C/0x30/0x34 vel = 0, 0x248 = 0 in jal delay slot before
 * itMainClearOwnerStats, 0x156 = 1). Flash Guard toggle at Toggles.entry_flash_guard + 4 (0x80462358): when 0, stores
 * Item.Flashbang.flash_array_ (0x8044E1B0) to 0x80131A40 (screen flash ptr). Then quake 1, hide DObj, ip+0x156=1,
 * itMainRefreshAttackColl(gobj), flashbang_begin_explosion_(gobj), FGM 0x33, Item.BlueShell.hit_gfx_(0, gobj) (a1 = gobj). */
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


extern void RMX_XN(func_800269C0_275C0)(u16 id); /* 0x800269C0, decomp symbol */
extern u8 toggles_entry_flash_guard[]; /* 0x80462354 (Toggles.entry_flash_guard) */
RMX_HOME_DECL(u8, flashbang_flash_array_); /* 0x8044e1b0 (Item.Flashbang.flash_array_) */
extern void RMX_XN(flashbang_begin_explosion_)(GObj *item_gobj); /* 0x8044e7f8 (Item.Flashbang.flashbang_begin_explosion_) */
extern void blueshell_hit_gfx_(s32 unused, GObj *item_gobj); /* 0x804477dc (Item.BlueShell.hit_gfx_) */

// Address:  0x8044E750
void rmxItemFlashbangExplosion(GObj *gobj)
{
    u8 *ip;
    u8 *joint;
    volatile s32 stack_pad[4]; /* Reserve the original 0x30-byte frame with gobj in s0. */

    RMX_FLASH_PAD();
    ip = *(u8 **)(RMX_AT(gobj, 0x84, user_data.p));
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x2C, physics.vel_air.x) = 0;
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x30, physics.vel_air.y) = 0;
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x34, physics.vel_air.z) = 0;
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x248, damage_coll.hitstatus) = 0;
    itMainClearOwnerStats(gobj);
    if (RMX_FLASH_GUARD() == 0)
    {
        RMX_FLASH_PLAY();
    }
    efManagerQuakeMakeEffect(1);
    joint = *(u8 **)(RMX_AT(gobj, 0x74, obj));
    RMX_BYTE(joint, 0x54, DObj, flags) = 2;
    ip = *(u8 **)(RMX_AT(gobj, 0x84, user_data.p));
    *(u16 *)(RMX_BYTES(ip, 0x156, ITStruct, attack_coll.fgm_id)) = 1;
    itMainRefreshAttackColl(gobj);
    flashbang_begin_explosion_(gobj);
    func_800269C0_275C0(0x33);
    blueshell_hit_gfx_(0, gobj);
}
