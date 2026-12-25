/* SRD twin of src/remix/verified/b2_42_younglinkdsp_begin_explosion.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 01704db1a9df59934068fc8d2ebdcd17c8050aa79c0a1c6173a817d0c7d3df5c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
/* GATE (test rig pool gate 29 Nov (steer run new-units-3a): strict 3000 frames IDENTICAL on a scenario-factory recording; static check clean (artifacts only); asm review PASS by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn sf-ylink-r2-4, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_42_younglinkdsp_begin_explosion.c.
 * Candidate: docs/loop/steer/new-units-3a/b2_42_younglinkdsp_begin_explosion.c sha1 9e2b9806b277c6b5c2b1e770496d35e3f89ec36f. */
/* project unit b2_42_younglinkdsp_begin_explosion (YoungLinkDSP): rmxYoungLinkDSPBeginExplosion  * Hand-written from ref/smashremix/src/YoungLink/YoungLinkSpecial.asm (YoungLinkDSP.begin_explosion_), project 28 Nov 2026. */
/* Draft: src/remix/bulk-batch2/b2_42_younglinkdsp_begin_explosion.c (this file; lets byte_match.manifest_for find the manifest) */
/* REACH: Young Link; down special (Bombchu) after it lands and starts moving (item state 6 MOVING); the moving Bombchu hitbox hits a fighter hurtbox or a shield (state table slots 0xC8/0xCC) */
/* Bombchu item id 0x15. Calls itLinkBombExplodeInitVars (0x80186368) with the item gobj, returns 0 (do not destroy). */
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


extern void itLinkBombExplodeInitVars(GObj *item_gobj); /* 0x80186368, decomp symbol */

// Address:  0x80542408
sb32 rmxYoungLinkDSPBeginExplosion(GObj *item_gobj)
{
    itLinkBombExplodeInitVars(item_gobj);
    return 0;
}
