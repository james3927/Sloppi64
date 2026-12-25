/* SRD twin of src/remix/verified/b2_120_item_flashbang_begin_main.c (T9-4, Item.Flashbang.flashbang_begin_main_).
 * source-sha256-lf: ed909433db88a4ae1cf780bc3ca0b58dfbab05f67a4b4bc793f7445b7e5d841e
 * PC seam: itremixflashbang.c:itRemixFlashbangSetAir. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-2a): strict 3000 frames IDENTICAL; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-dsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_120_item_flashbang_begin_main.c.
 * Candidate: docs/loop/steer/new-units-2a/b2_120_item_flashbang_begin_main.c sha1 3a9a2707623ff41f5cdd3ac1fa3dbd42ec7032d7. */
/* project unit b2_120_item_flashbang_begin_main (Item.Flashbang): rmxItemFlashbangBeginMain
 * Draft: src/remix/bulk-batch2/b2_120_item_flashbang_begin_main.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/items/Flashbang.asm (Item.Flashbang.flashbang_begin_main_), project. */
/* REACH: Peppy; down special (Flashbang grenade, Item.Flashbang); flashbang enters main/aerial state (e.g. falls off a ledge from resting, or struck via hurtbox/hitbox collision) */
/* Identical to ConkerDSP.grenade_begin_main_ (0x805576BC) except for the state table address.
 * Offsets: gobj 0x84 ip (ITStruct *); ip 0x10C hitbox/attack_state (set to 1 in the jal delay slot before itMapSetAir).
 * Calls: itMapSetAir (0x80173F78), itLinkBombCommonSetHitStatusNormal (0x80185CD4),
 * itMainSetStatus (0x80172EC8, state 0 of Item.Flashbang.flashbang_item_states @ 0x8044E144). */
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


RMX_HOME_DECL(u8, rmxItemFlashbangItemStates); /* 0x8044E144 (Item.Flashbang.flashbang_item_states) */

// Address:  0x8044E6BC
void rmxItemFlashbangBeginMain(GObj *volatile gobj)
{
    ITStruct *ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);

    /* Volatile parameter keeps gobj in its o32 home slot (0x18(sp)) for the 0x18 frame. */
    RMX_AM(RMX_IT_S32, ip, 0x10C, attack_coll.attack_state) = 1;
    itMapSetAir(ip);
    itLinkBombCommonSetHitStatusNormal(gobj);
    itMainSetStatus(gobj, (ITStatusDesc *)RMX_HOME_PTR(u8, rmxItemFlashbangItemStates), 0);
}
