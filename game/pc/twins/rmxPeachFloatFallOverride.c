/* SRD twin of src/remix/verified/b2_10_peachfloat_fall_override.c (G-seams, PeachFloat.fall_override_).
 * source-sha256-lf: 11c83c119e6eef732e905e783a63fd35987918a2a2e200af80bfc0e9fc2d6d27
 * PeachFloat.fall_override_ (0x805831E0): ftCommonFallSetStatus delegates to the verified float override. */
/* GATE (test rig pool gate 29 Nov (steer run nu3-gate3b): k-kirby-goemon strict 3000 frames IDENTICAL; LIVE-IN t0 = 8 hard-coded (lead-accepted); static check clean; asm review by the project): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn k-kirby-goemon, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch2/b2_10_peachfloat_fall_override.c.
 * Candidate: docs/loop/steer/nu3-gate3b/b2_10_peachfloat_fall_override.c sha1 a6dc29e814780d75605d56d2b3cd6bbe8b7177b8. */
/* project unit b2_10_peachfloat_fall_override (PeachFloat): rmxPeachFloatFallOverride  * Hand-written from ref/smashremix/src/Peach/PeachSpecial.asm (PeachFloat.fall_override_), project 28 Nov 2026. */
/* LIVE-IN: t0 = 8 hard-coded (FTSTATUS_PRESERVE_FASTFALL from the only caller, ftCommonFallSetStatus). Lead accepted gating this 28 Nov. */
/* Ids: Character.id.NPEACH 0x5F, PEACH 0x49. Offsets: gobj 0x84 fp; fp 0x8 char id, 0x1BC buttons held (mask 0xF), 0xADC float timer.
 * Replaces `jal ftMainSetStatus; sw t0, 0x10(sp)` at 0x8013FA54 (ftCommonFallSetStatus); the patch moved the 5th-arg store into this
 * routine (sw t0, 0x10(sp) in its own frame). t0 is a live-in, but the only caller sets it to the constant 8 (addiu t0, zero, 8 at
 * 0x8013FA44, FTSTATUS_PRESERVE_FASTFALL) on every path, so it is hard-coded here. */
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


extern void rmxPeachFloatInitial(GObj *gobj); /* 0x80582FC0 (PeachFloat.initial_) */

// Address:  0x805831E0
void rmxPeachFloatFallOverride(GObj *gobj, s32 status_id, f32 frame_begin, f32 anim_speed)
{
    u8 *fp = *(u8 **)(RMX_AT(gobj, 0x84, user_data.p));
    s32 id = RMX_DX(RMX_FP_S32(fp, 0x8), ((FTStruct *)fp)->fkind);
    s32 timer;

    if ((id == 0x5F) || (id == 0x49))
    {
        timer = RMX_DX(RMX_FP_S32(fp, 0xADC), ((FTStruct *)fp)->passive_vars.mario.is_expend_tornado);

        if ((timer != 0) && (timer != 1))
        {
            if ((*(s16 *)(RMX_DX(fp + 0x1BC, &((FTStruct *)fp)->input.pl.button_hold)) & 0xF) != 0)
            {
                rmxPeachFloatInitial(gobj);
                return;
            }
        }
    }
    ftMainSetStatus(gobj, status_id, frame_begin, anim_speed, 8);
}
