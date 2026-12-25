/* SRD twin of src/remix/verified/b2_127_item_flashbang_blast_zone.c (T9-4, Item.Flashbang.flashbang_blast_zone_).
 * source-sha256-lf: e4c42bb55df167263b1a7f16cecb2cc2d6637bdb564081d5121e272b4ec9d085
 * PC seam: itremixflashbang.c:itRemixFlashbangProcDead. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-5b): strict 3000 frames IDENTICAL on an existing rec/ recording found by the reach index; static check clean; asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn sc4-f33-1, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_127_item_flashbang_blast_zone.c.
 * Candidate: docs/loop/steer/new-units-5b/b2_127_item_flashbang_blast_zone.c sha1 da96664acd1f2eebd110c2b57b03154b7e1d9e98. */
/* project unit b2_127_item_flashbang_blast_zone (Item.Flashbang): rmxItemFlashbangBlastZone
 * Draft: src/remix/bulk-batch2/b2_127_item_flashbang_blast_zone.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/items/Flashbang.asm (Item.Flashbang.flashbang_blast_zone_), project. */
/* REACH: Peppy; down special flashbang (Item.Flashbang.flashbang_stage_setting_ installs it at ip 0x398 proc_dead); the thrown flashbang crosses a blast zone (or hits Marina's custom reflector) */
/* Offsets: item_gobj 0x84 ip (ITStruct *); ip 0x1C4 owner fp (FTStruct *), saved by flashbang_stage_setting_; fp 0xADC active flashbang slot (cleared to 0 to restock).
 * Caller itProcessProcItemMain (0x8016F890) loads proc_dead (0x8044EAE8, nonzero) into v0 before jalr v0 and checks beqz v0 after; the asm leaves v0 untouched (nonzero), so returning 1 preserves item destruction and matches sb32 (*proc_dead)(GObj *). Reflect.asm:701 ignores v0. */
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


// Address:  0x8044EAE8
sb32 rmxItemFlashbangBlastZone(GObj *item_gobj)
{
    u8 *ip = *(u8 **)(RMX_AT(item_gobj, 0x84, user_data.p));
    u8 *fp = *(u8 **)(RMX_FLASH_VAR(ip, 0x1C4));

    RMX_FLASH_CLEAR(fp);
    return 1;
}
