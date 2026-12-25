/* SRD twin of src/remix/verified/mvp_flashbang_collision.c (T9-4, Item.Flashbang.flashbang_collision_).
 * source-sha256-lf: 4b23f39ed78e30ba744c4479e7b37db4a4b035c728d55c17a048e5ba43f5f894
 * PC seam: itremixflashbang.c:itRemixFlashbangProcMap. */
/* GATE (test rig, MVP 75% push wave 2): strict default DELAYS=1 3000 frames IDENTICAL (REF==CAND, cutrc=0);
 * IDO 7.1 -O2 -mips2, pure C translation of Item.Flashbang.flashbang_collision_ (172 B).
 * scn s159-peppy-roy-dsp:IDENTICAL (union 68, 315/315 calls), s159-peppy-roy-rnd:IDENTICAL (union 40, 157/157 calls),
 * manifest_sha1 f66e6a6c549df78d18ca7c7db28c18de8563477c. Static check: 3 rows audited (attr+0xC constant fold).
 * Draft: src/remix/bulk-binb-folds/mvp_flashbang_collision.c. */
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


sb32 rmxItemFlashbangCollision(GObj *item_gobj)
{
    u8 *attr = (u8 *)RMX_RA(0x8044E118);
    u8 *ip = (u8 *)item_gobj->user_data.p;
    sb32 res;

    res = mpProcessUpdateMain((MPCollData *)(RMX_BYTES(ip, 0x38, ITStruct, coll_data)), (sb32 (*)(MPCollData *, GObj *, u32))RMX_VS(0x8044E87C, srdBsrFlashbangDetectCollision), item_gobj, 0xC21);
    itMapCheckCollideAllRebound(item_gobj, 0xC21, *(f32 *)(attr + 0xC), NULL);

    if (res != 0)
    {
        ip = (u8 *)item_gobj->user_data.p;
        if ((*(u16 *)(RMX_BYTES(ip, 0x92, ITStruct, coll_data.mask_stat)) & 0x800U) != 0)
        {
            f32 vy = *(f32 *)(RMX_BYTES(ip, 0x30, ITStruct, physics.vel_air.y));
            if (vy < 0.0F)
            {
                vy = -vy;
            }
            if (vy < 5.0F)
            {
                RMX_CF(0x8044E700, void (*)(GObj *), srdBsrFlashbangSetResting)(item_gobj);
            }
        }
    }

    return FALSE;
}
