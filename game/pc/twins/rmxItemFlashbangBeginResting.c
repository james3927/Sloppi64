/* SRD twin of src/remix/verified/b2_121_item_flashbang_begin_resting.c (T9-4, Item.Flashbang.flashbang_begin_resting_).
 * source-sha256-lf: 0209aee9186fb37a6e1c359f7f7bf803beab031e819755980a66737bae884f3c
 * PC seam: itremixflashbang.c:itRemixFlashbangSetResting. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-2a): strict 3000 frames IDENTICAL; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-dsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_121_item_flashbang_begin_resting.c.
 * Candidate: docs/loop/steer/new-units-2a/b2_121_item_flashbang_begin_resting.c sha1 0cf67af431693f16192a03f4b35ace3a988868d4. */
/* project unit b2_121_item_flashbang_begin_resting (Item.Flashbang): rmxItemFlashbangBeginResting
 * Draft: src/remix/bulk-batch2/b2_121_item_flashbang_begin_resting.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/items/Flashbang.asm (Item.Flashbang.flashbang_begin_resting_), project. */
/* REACH: Peppy; down special (Flashbang) aerial collision (Item.Flashbang.flashbang_collision_); hits ground with |vel_y| < 5.0 */
/* Offsets: item_gobj 0x84 ip (ITStruct *); ip 0x30/0x34 vel_air y/z, 0x2CE bitfield (&= 0xCF clears times_landed bits 4-5). State 1 = resting. */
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


RMX_HOME_DECL(u8, flashbang_item_states); /* 0x8044E144 (Item.Flashbang.flashbang_item_states) */

// Address:  0x8044E700
void rmxItemFlashbangBeginResting(GObj *item_gobj)
{
    ITStruct *ip = *(ITStruct **)(RMX_AT(item_gobj, 0x84, user_data.p));

    RMX_FLASH_LANDED(ip);
    RMX_AM(RMX_IT_S32, ip, 0x30, physics.vel_air.y) = 0;
    RMX_AM(RMX_IT_S32, ip, 0x34, physics.vel_air.z) = 0;
    itMapSetGround(ip);
    itLinkBombCommonSetHitStatusNormal(item_gobj);
    itMainSetStatus(item_gobj, (ITStatusDesc *)RMX_HOME_PTR(u8, flashbang_item_states), 1);
}
