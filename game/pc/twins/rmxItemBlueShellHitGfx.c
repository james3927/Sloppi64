/* SRD twin of src/remix/verified/turbo_blueshell_hit_gfx.c (gap-blueshell, Item.BlueShell.hit_gfx_ (0x804477DC)).
 * source-sha256-lf: a3d7c7c43c18e3df7e851f8f8a1595523f40c726064075d01e20dd1acb103994
 * PC seam: itremixblueshell.c:itRemixBlueShellHitGfx (also reached through itremixflashbang.c:srdBsrFlashbangHitGfx). */
/* REACH: Peppy or Piano down special (Flashbang), Item.Flashbang.flashbang_explosion_ calls Item.BlueShell.hit_gfx_(0, gobj).
 * The console stores 4 at ip+0x351 (item_vars.shell.dust_effect_int); BSR stores ITREMIX_BLUESHELL_GFX_INTERVAL (8).
 * This twin keeps the console value. */
/* GATE (test rig, turbo-folds wave 5): strict default DELAYS=1 3000 frames IDENTICAL (REF==CAND, cutrc=0);
 * IDO 7.1 -O2 -mips2, pure C translation of Item.BlueShell.hit_gfx_ (+128 B new).
 * Writes exact 0x04 to ip+0x351 matching post-call  low byte left by lbParticleMakeGenerator (script_id=3 jump-table target).
 * scn s159-peppy-roy-dsp:IDENTICAL (u=3, 6/6 calls), sf-peppy-r2-4:IDENTICAL (u=3, 16/16 calls), sf-peppy-r8-0:IDENTICAL (u=3, 5/5 calls), sf-misc-r16-1-tg:IDENTICAL (u=3, 3/3 calls),
 * manifest_sha1 9786bca6daf61f75516855e7877936086437d643. Static check: 6 audited rows (dead 0x8/0xFF/0x4F800000, explicit 0x4 store, pos stack offsets).
 * Draft: src/remix/bulk-turbo-folds/turbo_blueshell_hit_gfx.c. */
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

void rmxItemBlueShellHitGfx(s32 unused_a0, GObj *item_gobj)
{
    u8 *ip = (u8 *)item_gobj->user_data.p;
    u8 *dobj = (u8 *)item_gobj->obj;
    Vec3f pos;
    u8 *attr;

    pos.x = *(f32 *)(RMX_BYTES(dobj, 0x1C, DObj, translate.vec.f.x));
    pos.y = *(f32 *)(RMX_BYTES(dobj, 0x20, DObj, translate.vec.f.y));
    pos.z = *(f32 *)(RMX_BYTES(dobj, 0x24, DObj, translate.vec.f.z));

    attr = *(u8 **)(RMX_BYTES(ip, 0x2D4, ITStruct, attr));
    pos.y += (f32)(*(s16 *)(RMX_BYTES(attr, 0x2E, ITAttributes, map_coll_bottom)));

    efManagerShieldBreakMakeEffect(&pos);

    *(u8 *)(RMX_BYTES(ip, 0x351, ITStruct, item_vars.shell.dust_effect_int)) = 4;
}
