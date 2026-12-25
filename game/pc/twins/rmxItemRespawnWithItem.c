/* SRD twin of src/remix/verified/b2_131_item_respawn_with_item.c (G-seams, Item.respawn_with_item_).
 * source-sha256-lf: ce2d3f5a657c03ce07e3985b4acca0d570c2eff88978bb288832a16b48d27e1f
 * Item.respawn_with_item_ (0x80453BC0): ftRemixStartItemRespawn delegates to the verified respawn-with-item logic. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-2a): strict 3000 frames IDENTICAL; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn k-kirby-goemon, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_131_item_respawn_with_item.c.
 * Candidate: docs/loop/steer/new-units-2a/b2_131_item_respawn_with_item.c sha1 2c9759459e7657d0ff8e62a6961085b8ad625cc1. */
/* project unit b2_131_item_respawn_with_item (Item): rmxItemRespawnWithItem
 * Draft: src/remix/bulk-batch2/b2_131_item_respawn_with_item.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/Item.asm (Item.respawn_with_item_), project. */
/* REACH: any; fighter status change via Command.change_action_ (ftMainSetStatus); runs on every action change, active when status_id == Action.Revive1 (7) and port's Item.start_with_item entry is non-zero */
/* Ids: Action.Revive1 0x7; Item.start_with_random_entry 0x13 (19).
 * Offsets: gobj 0x84 fp, fp 0xD player port (u8).
 * Calls syUtilsRandIntRange (0x80018994, Global.get_random_int_) when entry == 0x13 (maps 0 -> 1 via beql),
 * looks up item_id in Item.start_with_table_ (0x804539F8), and calls Item.create_and_assign_item_ (0x80453D50)
 * with skip_spawn_gfx = 1, skip_pickup_sfx = 1. */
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


extern s32 Item_start_with_item[]; /* 0x80453A48 (Item.start_with_item) */
extern s32 Item_start_with_table[]; /* 0x804539F8 (Item.start_with_table_) */
extern void rmxItemCreateAndAssignItem(GObj *gobj, s32 item_id, s32 skip_spawn_gfx, s32 skip_pickup_sfx); /* 0x80453D50 (Item.create_and_assign_item_) */
extern s32 syUtilsRandIntRange(s32 range); /* 0x80018994, decomp symbol */

// Address:  0x80453BC0
void rmxItemRespawnWithItem(GObj *gobj, s32 status_id)
{
    u8 *fp;
    u8 port;
    s32 item_idx;
    s32 item_id;

    if (status_id != 7)
    {
        return;
    }

    fp = *(u8 **)(RMX_AT(gobj, 0x84, user_data.p));
    port = *(u8 *)(RMX_DX(fp + 0xD, &((FTStruct *)fp)->player));
    item_idx = Item_start_with_item[port];

    if (item_idx == 0)
    {
        return;
    }

    if (item_idx == 0x13)
    {
        item_idx = syUtilsRandIntRange(0x13);

        if (item_idx == 0)
        {
            item_idx = 1;
        }
    }

    item_id = Item_start_with_table[item_idx];
    rmxItemCreateAndAssignItem(gobj, item_id, 1, 1);
}
