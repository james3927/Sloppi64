/* SRD twin of src/remix/verified/b2_124_item_flashbang_detect_collision.c (T9-4, Item.Flashbang.flashbang_detect_collision_).
 * N64 entry (0x8044E87C).
 * source-sha256-lf: e8421516db101160241bf3ab33656369e993829a0e8716164c8b77fbf0347c33
 * PC seam: itremixflashbang.c:itRemixFlashbangDetectCollision. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-2a): strict 3000 frames IDENTICAL; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-peppy-roy-dsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_124_item_flashbang_detect_collision.c.
 * Candidate: docs/loop/steer/new-units-2a/b2_124_item_flashbang_detect_collision.c sha1 02433f76558d4db8e81243b6aaf4a3813ac447ee. */
/* project unit b2_124_item_flashbang_detect_collision (Item.Flashbang): rmxItemFlashbangDetectCollision
 * Draft: src/remix/bulk-batch2/b2_124_item_flashbang_detect_collision.c (this file; lets byte_match.manifest_for find the manifest)
 * Hand-written from ref/smashremix/src/items/Flashbang.asm (Item.Flashbang.flashbang_detect_collision_), project. */
/* REACH: Peppy; down special (flashbang throw, Item.Flashbang.flashbang_collision_ via mpProcessUpdateMain); every frame while the flashbang is in state 0 (aerial/main) */
/* Copies itMapProcAllCheckCollisionFlag (0x801736B4) with the floor-landing side effects removed.
 * Offsets: coll_data 0x56 mask_curr (u16), 0x5A mask_stat (u16). Flag: 0x400 MAP_FLAG_CEIL.
 * Copied prologue loads ip (a1+0x84) and joint (a1+0x74) into dead stack locals; a1 (item_gobj) is unused. */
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


// Address:  0x8044E87C
sb32 rmxItemFlashbangDetectCollision(MPCollData *coll_data, GObj *item_gobj, u32 coll_flags)
{
    if (mpProcessCheckTestLWallCollisionAdjNew(coll_data) != 0)
    {
        mpProcessRunLWallCollisionAdjNew(coll_data);
    }
    if (mpProcessCheckTestRWallCollisionAdjNew(coll_data) != 0)
    {
        mpProcessRunRWallCollisionAdjNew(coll_data);
    }
    if (mpProcessCheckTestCeilCollisionAdjNew(coll_data) != 0)
    {
        mpProcessRunCeilCollisionAdjNew(coll_data);

        if ((*(u16 *)(RMX_AT(coll_data, 0x5A, mask_stat)) & 0x400) != 0)
        {
            mpProcessRunCeilEdgeAdjust(coll_data);
        }
    }
    if (mpProcessRunFloorCollisionAdjNewNULL(coll_data) != 0)
    {
        mpProcessSetLandingFloor(coll_data);
    }
    if ((*(u16 *)(RMX_AT(coll_data, 0x56, mask_curr)) & coll_flags) != 0)
    {
        return 1;
    }
    return 0;
}
