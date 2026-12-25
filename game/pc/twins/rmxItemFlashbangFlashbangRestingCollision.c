/* SRD twin of src/remix/verified/rc_8044e630_item_flashbang_flashbang_resting_collision.c (T9-4, Item.Flashbang.flashbang_resting_collision_).
 * source-sha256-lf: f5d3d7c6b0d21b37de46b769ac77f56a032be8fd3465f99ff025034f43dd5db5
 * PC seam: itremixflashbang.c:itRemixFlashbangProcMapResting. */
/* GATE (test rig, pool base): strict 3000 frames IDENTICAL; static check clean; reviewed against the asm (independent
 * reviewer, check-in 2 Dec 2026): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm.
 * scn sf-peppy-r8-0:IDENTICAL, manifest_sha1 41c6ca7767cb50ca323bd50bca407be407a727bd.
 * Draft: src/remix/bulk-reached/rc_8044e630_item_flashbang_flashbang_resting_collision.c. */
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


// Address:  0x8044E630
s32 rmxItemFlashbangFlashbangRestingCollision(GObj *item_gobj) {
    RMX_FLASH_NO_FLOOR(item_gobj);
    return 0;
}
