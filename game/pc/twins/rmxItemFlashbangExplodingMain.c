/* SRD twin of src/remix/verified/b2_119_item_flashbang_exploding_main.c (T9-4, Item.Flashbang.flashbang_exploding_main_).
 * source-sha256-lf: 587ccbe684d872fc9be30467cfa313d5d871814554212498d6e0c4e6224890c3
 * PC seam: itremixflashbang.c:itRemixFlashbangProcExploding. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-2a): strict 3000 frames IDENTICAL; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-dsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_119_item_flashbang_exploding_main.c.
 * Candidate: docs/loop/steer/new-units-2a/b2_119_item_flashbang_exploding_main.c sha1 95277d4312b759b41535044be849e451bf4bf64c. */
/* project unit b2_119_item_flashbang_exploding_main (Item.Flashbang): rmxItemFlashbangExplodingMain
 * Draft: src/remix/bulk-batch2/b2_119_item_flashbang_exploding_main.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/items/Flashbang.asm (Item.Flashbang.flashbang_exploding_main_), project. */
/* REACH: Peppy; down special (Item.Flashbang, proc_update in flashbang_item_states exploding state); flashbang detonates and runs its exploding state */
/* Offsets: gobj 0x84 ip (ITStruct *); ip 0x33E explosion timer (u16, ip->multi), 0x1C4 owner fp (FTStruct *); fp 0xADC active flashbang slot (cleared when timer == 1). */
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


extern void rmxItemFlashbangExplosionHitboxes(GObj *gobj); /* 0x8044E6A8 (Item.Flashbang.flashbang_explosion_hitboxes_) */

// Address:  0x8044E658
sb32 rmxItemFlashbangExplodingMain(GObj *gobj)
{
    u8 *ip = *(u8 **)(RMX_AT(gobj, 0x84, user_data.p));
    u8 *fp;
    s32 timer;

    rmxItemFlashbangExplosionHitboxes(gobj);
    timer = *(u16 *)(RMX_BYTES(ip, 0x33E, ITStruct, multi)) + 1;
    *(u16 *)(RMX_BYTES(ip, 0x33E, ITStruct, multi)) = timer;
    if (timer == 1)
    {
        fp = *(u8 **)(RMX_FLASH_VAR(ip, 0x1C4));
        RMX_FLASH_CLEAR(fp);
        return 1;
    }
    return 0;
}
