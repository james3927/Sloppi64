/* SRD twin of src/remix/verified/mvp_flashbang_main.c (T9-4, Item.Flashbang.flashbang_main_).
 * source-sha256-lf: 537f5fbb498ee8b424f26b0c213b6def795a5dfee392546a0f6df170ff96176b
 * PC seam: itremixflashbang.c:itRemixFlashbangProcUpdate. */
/* GATE (test rig, MVP push wave 1): strict default DELAYS=1 3000 frames IDENTICAL across 2 recordings
 * (REF==CAND, cutrc=0); IDO 7.1 -O2 -mips2, pure C translation of Item.Flashbang.flashbang_main_ (564 B).
 * scn s159-peppy-roy-dsp:IDENTICAL (union 68, 552/552 calls), s159-peppy-roy-rnd:IDENTICAL (union 41, 319/319 calls),
 * manifest_sha1 e11597b9019ed86c410706ca26a6567fbdabbbf2. Static check: 2 rows audited (attr+0x14 constant fold).
 * Draft: src/remix/bulk-binb-folds/mvp_flashbang_main.c. */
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


extern f32 __cosf(f32 x);
extern f32 fsin(f32 x);

sb32 rmxItemFlashbangMain(GObj *item_gobj)
{
    u8 *ip = (u8 *)item_gobj->user_data.p;
    u8 *attr = (u8 *)RMX_RA(0x8044E118);
    f32 speed;
    f32 dir;
    f32 rot_step;
    u32 timer;

    if (*(s32 *)(RMX_BYTES(ip, 0x108, ITStruct, ga)) != 0)
    {
        f32 max_tvel = *(f32 *)(attr + 8);
        f32 cur_tvel = *(f32 *)(RMX_FLASH_VAR(ip, 0x1C8)) - 1.0F;
        if (cur_tvel <= max_tvel)
        {
            *(f32 *)(RMX_FLASH_VAR(ip, 0x1C8)) = max_tvel;
        }
        else
        {
            *(f32 *)(RMX_FLASH_VAR(ip, 0x1C8)) = cur_tvel;
        }
        itMainApplyGravityClampTVel((ITStruct *)ip, *(f32 *)(attr + 4), *(f32 *)(RMX_FLASH_VAR(ip, 0x1C8)));
    }
    else
    {
        f32 vx = *(f32 *)(RMX_BYTES(ip, 0x2C, ITStruct, physics.vel_air.x)) * 0.9375F;
        *(f32 *)(RMX_BYTES(ip, 0x2C, ITStruct, physics.vel_air.x)) = vx;
        if (vx < 0.0F)
        {
            vx = -vx;
        }
        if (vx < 2.0F)
        {
            *(u32 *)(RMX_BYTES(ip, 0x2C, ITStruct, physics.vel_air.x)) = 0;
            *(u32 *)(RMX_BYTES(ip, 0x10C, ITStruct, attack_coll.attack_state)) = 0;
        }
    }

    timer = *(u32 *)(RMX_BYTES(ip, 0x2C0, ITStruct, lifetime));
    if (timer == 0)
    {
        RMX_CF(0x8044E750, void (*)(GObj *), srdBsrFlashbangExplode)(item_gobj);
    }
    else
    {
        u8 *dobj;
        s32 hit_timer;

        *(u32 *)(RMX_BYTES(ip, 0x2C0, ITStruct, lifetime)) = timer - 1;

        if (RMX_FLASH_MOVING(ip))
        {
            f32 vx = *(f32 *)(RMX_BYTES(ip, 0x2C, ITStruct, physics.vel_air.x));
            f32 avx = (vx < 0.0F) ? -vx : vx;
            dir = vx / avx;
            *(f32 *)(RMX_FLASH_VAR(ip, 0x1CC)) = dir;
        }
        else
        {
            dir = *(f32 *)(RMX_FLASH_VAR(ip, 0x1CC));
        }

        {
            f32 vx = *(f32 *)(RMX_BYTES(ip, 0x2C, ITStruct, physics.vel_air.x));
            f32 vy = *(f32 *)(RMX_BYTES(ip, 0x30, ITStruct, physics.vel_air.y));
            speed = sqrtf((vx * vx) + (vy * vy));
        }

        rot_step = (0.017578125F + (*(f32 *)(attr + 0x14) * speed)) * dir;
        if (speed == 0.0F)
        {
            rot_step = 0.0F;
        }

        dobj = *(u8 **)(RMX_AT(item_gobj, 0x74, obj));
        *(f32 *)(RMX_BYTES(dobj, 0x38, DObj, rotate.vec.f.z)) -= rot_step;

        hit_timer = *(s32 *)(RMX_FLASH_VAR(ip, 0x1D0));
        if (hit_timer != 0)
        {
            hit_timer -= 1;
            *(s32 *)(RMX_FLASH_VAR(ip, 0x1D0)) = hit_timer;
            if (hit_timer == 0)
            {
                RMX_FLASH_VICTIM(ip, 0x224);
                RMX_FLASH_VICTIM(ip, 0x22C);
                RMX_FLASH_VICTIM(ip, 0x234);
                RMX_FLASH_VICTIM(ip, 0x23C);
                if (35.0F <= speed)
                {
                    RMX_FLASH_VICTIM(ip, 0x224);
                    RMX_FLASH_VICTIM(ip, 0x22C);
                    RMX_FLASH_VICTIM(ip, 0x234);
                    RMX_FLASH_VICTIM(ip, 0x23C);
                }
            }
        }
        else if (35.0F <= speed)
        {
            RMX_FLASH_VICTIM(ip, 0x224);
            RMX_FLASH_VICTIM(ip, 0x22C);
            RMX_FLASH_VICTIM(ip, 0x234);
            RMX_FLASH_VICTIM(ip, 0x23C);
        }

        timer = *(u32 *)(RMX_BYTES(ip, 0x2C0, ITStruct, lifetime));
        if ((timer < 0x32U) && ((timer & 7U) == 0))
        {
            u8 *root = *(u8 **)(RMX_AT(item_gobj, 0x74, obj));
            f32 angle = -(*(f32 *)(RMX_BYTES(root, 0x38, DObj, rotate.vec.f.z)));
            f32 c = __cosf(angle);
            f32 s = RMX_FLASH_SIN(angle);
            u8 *child = *(u8 **)(RMX_BYTES(root, 0x10, DObj, child));
            f32 cx = *(f32 *)(RMX_BYTES(child, 0x1C, DObj, translate.vec.f.x));
            f32 cy = *(f32 *)(RMX_BYTES(child, 0x20, DObj, translate.vec.f.y));
            Vec3f pos;

            pos.x = *(f32 *)(RMX_BYTES(root, 0x1C, DObj, translate.vec.f.x)) + ((cx * c) + (cy * s));
            pos.y = *(f32 *)(RMX_BYTES(root, 0x20, DObj, translate.vec.f.y)) + ((cy * c) - (cx * s));
            pos.z = *(f32 *)(RMX_BYTES(root, 0x24, DObj, translate.vec.f.z));
            RMX_FLASH_SMOKE(&pos);
        }
    }

    *(u32 *)(RMX_FLASH_VAR(ip, 0x1D4)) = 0;
    return FALSE;
}
