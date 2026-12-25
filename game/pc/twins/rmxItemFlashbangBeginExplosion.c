/* SRD twin of src/remix/verified/b2_123_item_flashbang_begin_explosion.c (T9-4, Item.Flashbang.flashbang_begin_explosion_).
 * source-sha256-lf: 625c89c090f88768d8a044ab1ffc2b587bff83c0c8f54d470e10d1b08eeb2283
 * PC seam: itremixflashbang.c:itRemixFlashbangSetExplosion. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-2a): strict 3000 frames IDENTICAL; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-dsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_123_item_flashbang_begin_explosion.c.
 * Candidate: docs/loop/steer/new-units-2a/b2_123_item_flashbang_begin_explosion.c sha1 bdef02f766a343e885acc6365bbd34e98484cff5. */
/* project unit b2_123_item_flashbang_begin_explosion (Item.Flashbang): rmxItemFlashbangBeginExplosion
 * Draft: src/remix/bulk-batch2/b2_123_item_flashbang_begin_explosion.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/items/Flashbang.asm (Item.Flashbang.flashbang_begin_explosion_), project. */
/* REACH: Peppy (or Piano / any fighter with Flashbang item); down special Flashbang grenade (Item.Flashbang.flashbang_explosion_); the flashbang explodes and enters state 2 */
/* Offsets: gobj 0x84 ip; ip 0x110 damage (7), 0x114 stale (1.0 = 0x3F800000), 0x11C element (0xC), 0x138 hitbox size (350.0 = 0x43AF0000),
 * 0x140 kbg (70 / 0x46), 0x148 bkb (50 / 0x32), 0x156 hit fgm (0x2B7), 0x33E explosion timer (0), 0x340 flags (&= 0xFF0F -> 0x0F).
 * State 2 in Item.Flashbang.flashbang_item_states (0x8044E144) via itMainSetStatus (0x80172EC8). */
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


extern void rmxItemFlashbangExplosionHitboxes(GObj *item_gobj); /* 0x8044E6A8 (Item.Flashbang.flashbang_explosion_hitboxes_) */
RMX_HOME_DECL(u8, dItemFlashbangItemStates); /* 0x8044E144 (Item.Flashbang.flashbang_item_states) */

// Address:  0x8044E7F8
void rmxItemFlashbangBeginExplosion(GObj * volatile gobj)
{
    u8 *ip = *(u8 **)(RMX_AT(gobj, 0x84, user_data.p));

    /* Home gobj in its argument slot (0x18(sp)), retaining the original 0x18-byte frame. */
    RMX_FLASH_EVENT(ip);
    *(u16 *)(RMX_BYTES(ip, 0x33E, ITStruct, multi)) = 0;
    *(u32 *)(RMX_BYTES(ip, 0x114, ITStruct, attack_coll.throw_mul)) = 0x3F800000U;
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x140, attack_coll.knockback_scale) = 70;
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x148, attack_coll.knockback_base) = 50;
    rmxItemFlashbangExplosionHitboxes(gobj);
    itMainSetStatus(gobj, (ITStatusDesc *)RMX_HOME_PTR(u8, dItemFlashbangItemStates), 2);
    ip = *(u8 **)(RMX_AT(gobj, 0x84, user_data.p));
    *(u16 *)(RMX_BYTES(ip, 0x156, ITStruct, attack_coll.fgm_id)) = 0x2B7;
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x11C, attack_coll.element) = 0xC;
    *(u32 *)(RMX_BYTES(ip, 0x138, ITStruct, attack_coll.size)) = 0x43AF0000U;
    RMX_AM(RMX_IT_S32, RMX_CAST(ITStruct, ip), 0x110, attack_coll.damage) = 7;
}
