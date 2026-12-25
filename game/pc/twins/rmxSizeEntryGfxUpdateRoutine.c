/* SRD twin of src/remix/verified/mvp_size_entry_gfx_update.c (T9-4, Size.entry.gfx_.update_routine_).
 * source-sha256-lf: 8078d772777eb05d788f2126b3c3e4c4f6984922938288136316d900a26d9d0b
 * PC seam: ftremixsizeentrygfx.c:ftRemixSizeEntryGroundGfxProcUpdate. */
/* GATE (test rig, MVP 75% push wave 2): strict default DELAYS=1 3000 frames IDENTICAL (REF==CAND, cutrc=0);
 * IDO 7.1 -O2 -mips2, pure C translation of Size.entry.gfx_.update_routine_ (128 B).
 * scn s159-dsamus-roy-rnd:IDENTICAL (union 4, 120/120 calls), s159-peppy-roy-rnd:IDENTICAL (union 3, 120/120 calls),
 * manifest_sha1 adfdee7cc3ef688a52f53409e6113017b2bd9f0f. Static check: CLEAN (0 rows).
 * Draft: src/remix/bulk-binb-folds/mvp_size_entry_gfx_update.c. */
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


extern void efManagerNoStructProcUpdate(GObj *effect_gobj);

void rmxSizeEntryGfxUpdateRoutine(GObj *effect_gobj)
{
    u8 *dobj;
    u8 *fp;
    u32 fkind;
    u32 port;
    f32 mult;
    f32 pos_z;

    RMX_ENTRY_ANIM(effect_gobj);

    dobj = *(u8 **)(RMX_AT(effect_gobj, 0x74, obj));
    fp = RMX_DOBJ_ENTRY_OWNER(effect_gobj);
    fkind = *(u32 *)(RMX_BYTES(fp, 8, FTStruct, fkind));
    port = *(u8 *)(RMX_BYTES(fp, 0xD, FTStruct, player));
    mult = ((f32 *)RMX_RA(0x80504F54))[port];

    pos_z = *(f32 *)(RMX_BYTES(dobj, 0x24, DObj, translate.vec.f.z));
    if (fkind == 0x44U)
    {
        pos_z *= mult;
    }

    *(f32 *)(RMX_BYTES(dobj, 0x40, DObj, scale.vec.f.x)) *= mult;
    *(f32 *)(RMX_BYTES(dobj, 0x44, DObj, scale.vec.f.y)) *= mult;
    *(f32 *)(RMX_BYTES(dobj, 0x48, DObj, scale.vec.f.z)) *= mult;
    *(f32 *)(RMX_BYTES(dobj, 0x24, DObj, translate.vec.f.z)) = pos_z;
}
