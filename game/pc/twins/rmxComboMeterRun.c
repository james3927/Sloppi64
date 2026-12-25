/* SRD twin of src/remix/verified/binb_combometer_run.c (whole feature adapter in overrides-t9.csv).
 * source-sha256-lf: cd9b4e6bb69273befdbb298e2404fc9003cca07e873e0ee523a5ea12940cc0cb
 */
/* GATE (test rig, MVP 75% push wave 2): strict default DELAYS=1 3000 frames IDENTICAL (REF==CAND, cutrc=0);
 * IDO 7.1 -O2 -mips2, pure C translation of ComboMeter.draw_hit_count_ + ComboMeter.run_ (860 B).
 * scn sf-combometer1-misc-r1-2:IDENTICAL (union 6, 11808/2952 calls), sf-combometer1-misc-r1-3:IDENTICAL (union 5, 11820/2955 calls), scn-goemon-ebi:IDENTICAL (union 41, 11796/2949 calls),
 * manifest_sha1 ac646d9ad4069c3e825f652c10ea620767e6e53a. Static check: 7 rows audited (inlined 10-hit PokemonAnnouncer guard bypassing live t5 + combo_struct+0x20 folds).
 * Draft: src/remix/bulk-binb-folds/binb_combometer_run.c. */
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


void rmxComboMeterDrawHitCount(void *combo_struct, void *player_struct, s32 port)
{
    u8 *cs;
    u8 *fp;
    u8 *meter;
    u8 *obj;
    u8 *img;
    s32 hit_count;
    s32 combo_damage;
    s32 prev_color;
    s32 color_idx;
    s32 frame_buffer;
    u32 extra;
    u32 attr_hits;
    volatile u32 struct_size;
    u32 *highest_ptr;
    u32 disp_color;
    u32 text_tex;
    u32 num_tex_base;
    u32 u_hits;
    u32 u_quot;
    u32 digit1;
    u32 digit2;
    u32 digit3;
    u32 tex1;
    u32 tex2;
    u32 tex3;

    cs = (u8 *)combo_struct;
    fp = (u8 *)player_struct;
    meter = RMX_COMBO_COUNTER(port);
    hit_count = *(s32 *)RMX_DX((meter + 0x00), &((SCPlayerData *)meter)->combo_count_foe);
    combo_damage = *(s32 *)RMX_DX((meter - 4), &((SCPlayerData *)meter)->combo_damage_foe);
    obj = *(u8 **)(cs + RMX_DX(0x18, offsetof(IFRemixComboMeter, meter_gobj)));
    prev_color = *(s32 *)(cs + RMX_DX(0x14, offsetof(IFRemixComboMeter, color_current)));

    if (fp == NULL)
    {
        return;
    }

    *(s32 *)(obj + RMX_DX(0x7C, offsetof(GObj, flags))) = 1;
    *(s32 *)(obj + RMX_DX(0x38, offsetof(GObj, camera_tag))) = 0;

    if (hit_count == 0)
    {
        goto check_frame_buffer;
    }
    if (hit_count != 1)
    {
        goto in_combo;
    }
    if (*(s32 *)(cs + RMX_DX(0x34, offsetof(IFRemixComboMeter, attribution_start_hit))) != hit_count)
    {
        color_idx = *(s32 *)(fp + RMX_DX(0x80C, offsetof(FTStruct, damage_player)));
        if (color_idx == -1)
        {
            color_idx = 4;
        }
        *(s32 *)(cs + RMX_DX(0x14, offsetof(IFRemixComboMeter, color_current))) = color_idx;
    }

check_frame_buffer:
    *(s32 *)(cs + RMX_DX(0x34, offsetof(IFRemixComboMeter, attribution_start_hit))) = hit_count;
    frame_buffer = *(s32 *)(cs + RMX_DX(0x1C, offsetof(IFRemixComboMeter, frame_buffer)));
    if (frame_buffer == 0)
    {
        return;
    }
    *(s32 *)(cs + RMX_DX(0x1C, offsetof(IFRemixComboMeter, frame_buffer))) = frame_buffer - 1;
    hit_count = *(s32 *)(cs + RMX_DX(0x0C, offsetof(IFRemixComboMeter, combo_count)));
    goto draw;

in_combo:
    extra = (u32)hit_count << 2;
    if (extra >= 0x96U)
    {
        extra = 0x96U;
    }
    *(u32 *)(cs + RMX_DX(0x1C, offsetof(IFRemixComboMeter, frame_buffer))) = 0x1EU + extra;

    /* Inline PokemonAnnouncer.pokemon_combo_ guards (checking 0xC(cs) directly without live $t5)
     * and enter the saved-register body only on first arrival at 10 hits. */
    if ((hit_count == 10) && (*(s32 *)(cs + RMX_DX(0x0C, offsetof(IFRemixComboMeter, combo_count))) != hit_count))
    {
        RMX_CF(0x80510074, void (*)(void), rmxComboAnnounce)();
    }

    if (hit_count == 20)
    {
        if (*(s32 *)(cs + RMX_DX(0x0C, offsetof(IFRemixComboMeter, combo_count))) == hit_count)
        {
            goto continue_in_combo2;
        }
        RMX_CF(0x8041309C, void (*)(s32), rmxFGMPlay)(0x1D2);
    }

    if (*(s32 *)(cs + RMX_DX(0x04, offsetof(IFRemixComboMeter, max_combo_hits))) < hit_count)
    {
        *(s32 *)(cs + RMX_DX(0x04, offsetof(IFRemixComboMeter, max_combo_hits))) = hit_count;
    }
    if (*(s32 *)(cs + RMX_DX(0x08, offsetof(IFRemixComboMeter, max_combo_damage))) < combo_damage)
    {
        *(s32 *)(cs + RMX_DX(0x08, offsetof(IFRemixComboMeter, max_combo_damage))) = combo_damage;
    }

continue_in_combo2:
    *(s32 *)(cs + RMX_DX(0x0C, offsetof(IFRemixComboMeter, combo_count))) = hit_count;
    color_idx = *(s32 *)(fp + RMX_DX(0x80C, offsetof(FTStruct, damage_player)));
    if ((u32)color_idx >= 4U)
    {
        color_idx = *(s32 *)(cs + RMX_DX(0x14, offsetof(IFRemixComboMeter, color_current)));
        *(s32 *)(cs + RMX_DX(0x10, offsetof(IFRemixComboMeter, color_display))) = color_idx;
        if ((u32)color_idx >= 4U)
        {
            goto draw;
        }
    }
    else
    {
        *(s32 *)(cs + RMX_DX(0x14, offsetof(IFRemixComboMeter, color_current))) = color_idx;
        *(s32 *)(cs + RMX_DX(0x10, offsetof(IFRemixComboMeter, color_display))) = color_idx;
        if (color_idx != prev_color)
        {
            *(s32 *)(cs + RMX_DX(0x34, offsetof(IFRemixComboMeter, attribution_start_hit))) = hit_count;
        }
    }

    attr_hits = (u32)hit_count - *(u32 *)(cs + RMX_DX(0x34, offsetof(IFRemixComboMeter, attribution_start_hit))) + 1U;
    struct_size = RMX_DX(0x38U, sizeof(IFRemixComboMeter));
    highest_ptr = (u32 *)((u8 *)RMX_DX(0x804E5638, &srdComboMeters()[0]) + (u32)color_idx * struct_size
                          + RMX_DX(0x20U, offsetof(IFRemixComboMeter, highest_combo_vs) - sizeof(u32)) + (u32)port * 4U);
    if (*highest_ptr < attr_hits)
    {
        *highest_ptr = attr_hits;
    }

draw:
    *(s32 *)(obj + RMX_DX(0x7C, offsetof(GObj, flags))) = 0;
    *(s32 *)(obj + RMX_DX(0x38, offsetof(GObj, camera_tag))) = -1;

    disp_color = *(u32 *)(cs + RMX_DX(0x10, offsetof(IFRemixComboMeter, color_display)));
    text_tex = ((u32 *)RMX_DX(0x804E55E0, &rmxComboTextMap))[RMX_DX(disp_color, (&rmxComboColorSets)[disp_color])];
    num_tex_base = ((u32 *)RMX_DX(0x804E55F4, &rmxComboColorSets))[disp_color];

    img = *(u8 **)(obj + RMX_DX(0x74, offsetof(GObj, obj)));
    *(u32 *)(img + RMX_DX(0x44, offsetof(SObj, sprite.bitmap))) = text_tex;
    img = *(u8 **)(img + RMX_DX(0x08, offsetof(SObj, next)));

    u_hits = (u32)hit_count;
    if (u_hits >= 1000U)
    {
        u_hits = 999U;
    }
    u_quot = u_hits / 10U;
    digit3 = u_hits - u_quot * 10U;
    digit1 = u_quot / 10U;
    digit2 = u_quot - digit1 * 10U;

    tex1 = RMX_COMBO_DIGIT(num_tex_base, digit1);
    tex2 = RMX_COMBO_DIGIT(num_tex_base, digit2);
    tex3 = RMX_COMBO_DIGIT(num_tex_base, digit3);

    if (digit1 == 0)
    {
        tex1 = tex2;
        tex2 = tex3;
        tex3 = 0;
        if (digit2 == 0)
        {
            tex1 = tex2;
            tex2 = 0;
        }
    }

    *(u32 *)(img + RMX_DX(0x44, offsetof(SObj, sprite.bitmap))) = tex1;
    img = *(u8 **)(img + RMX_DX(0x08, offsetof(SObj, next)));
    *(u32 *)(img + RMX_DX(0x44, offsetof(SObj, sprite.bitmap))) = tex2;
    img = *(u8 **)(img + RMX_DX(0x08, offsetof(SObj, next)));
    *(u32 *)(img + RMX_DX(0x44, offsetof(SObj, sprite.bitmap))) = tex3;
}

void rmxComboMeterRun(void)
{
    u8 *gobj = *(u8 **)RMX_DX(0x8004671C, &gGCCommonLinks[nGCCommonLinkIDInterface]);
    if (RMX_COMBO_HUD_FLAGS(gobj) != 0)
    {
        return;
    }

    rmxComboMeterDrawHitCount((void *)RMX_DX(0x804E5638, &srdComboMeters()[0]), *(void **)RMX_DX((0x804E5638 + 0x20), &srdComboMeters()[0].fp), 1);
    rmxComboMeterDrawHitCount((void *)RMX_DX(0x804E5670, &srdComboMeters()[1]), *(void **)RMX_DX((0x804E5670 + 0x20), &srdComboMeters()[1].fp), 2);
    rmxComboMeterDrawHitCount((void *)RMX_DX(0x804E56A8, &srdComboMeters()[2]), *(void **)RMX_DX((0x804E56A8 + 0x20), &srdComboMeters()[2].fp), 3);
    rmxComboMeterDrawHitCount((void *)RMX_DX(0x804E56E0, &srdComboMeters()[3]), *(void **)RMX_DX((0x804E56E0 + 0x20), &srdComboMeters()[3].fp), 4);
}
