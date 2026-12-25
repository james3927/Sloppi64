/* SRD twin of src/remix/verified/b2_45_younglinkdsp_dropped_hurtbox_collision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 54d39aa3c93f91db2f4cf11e2ca67bb6c9cb30947d564e9a07402be3cb488b57
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-3a): strict 3000 frames IDENTICAL on a scenario-factory recording; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn sf-ylink-r1-0, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_45_younglinkdsp_dropped_hurtbox_collision.c.
 * Candidate: docs/loop/steer/new-units-3a/b2_45_younglinkdsp_dropped_hurtbox_collision.c sha1 ff4578a6414bc54c35a1bde5dbb20b4096caca96. */
/* project unit b2_45_younglinkdsp_dropped_hurtbox_collision (YoungLinkDSP): rmxYoungLinkDSPDroppedHurtboxCollision  * Hand-written from ref/smashremix/src/YoungLink/YoungLinkSpecial.asm (YoungLinkDSP.dropped_hurtbox_collision_), project 28 Nov 2026. */
/* Draft: src/remix/bulk-batch2/b2_45_younglinkdsp_dropped_hurtbox_collision.c (this file; lets byte_match.manifest_for find the manifest) */
/* REACH: Young Link; down special (Bombchu) dropped and falling (item state 4 DROPPED, slot 0x9C); an opponent attack hits the falling Bombchu */
/* Calls itLinkBombDroppedProcDamage (0x801862E0; result discarded), then YoungLinkDSP.update_direction_; returns 0. */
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


extern sb32 itLinkBombDroppedProcDamage(GObj *item_gobj); /* 0x801862E0, decomp symbol */
extern void rmxYoungLinkDSPUpdateDirection(GObj *item_gobj); /* 0x805422f0 (YoungLinkDSP.update_direction_) */

// Address:  0x80542778
sb32 rmxYoungLinkDSPDroppedHurtboxCollision(GObj *item_gobj)
{
    itLinkBombDroppedProcDamage(item_gobj);
    rmxYoungLinkDSPUpdateDirection(item_gobj);
    return 0;
}
