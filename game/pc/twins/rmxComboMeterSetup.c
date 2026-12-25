/* SRD twin of src/remix/verified/binb_combometer_setup.c (whole feature adapter in overrides-t9.csv).
 * source-sha256-lf: 0909a03d3b6f0c066455b582ba38d47fec21b19a3e4d131c5d6abe66c54e869c
 */
/* GATE (test rig, MVP push wave 1 — ComboMeter closed 3-member pure-C fold): strict default DELAYS=1 3000 frames
 * IDENTICAL across 3 recordings covering all 3 members (1/1/1 calls, REF==CAND, cutrc=0); IDO 7.1 -O2 -mips2,
 * folding ComboMeter.initialize_combo_structs_ (+832 B) into ComboMeter.setup_ (sole caller) + inlined 4-line
 * Render.load_file_ preserving exact 0x30 mid-DMA sp.
 * scn bs-item-30-throw:IDENTICAL (union 6), hp2c-combo-cpu3:IDENTICAL (union 6), s159-dsamus-roy-rnd:IDENTICAL (union 8),
 * manifest_sha1 ac1c91493e39dfb5cbb608d344cc68b3c9693a15. Static check: 39 rows audited (inlined Render.load_file_,
 * fallthrough-to-call Guard, port-loop/offset folds).
 * Draft: src/remix/bulk-binb-folds/binb_combometer_setup.c. */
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


void rmxComboMeterInitializeComboStructs(void)
{
    u8 *cs[4];
    u8 **map;
    s32 *x_coords;
    u8 *match_info;
    u8 *file_base;
    u8 **text_map;
    u8 **num_map;
    s32 i;

    cs[0] = (u8 *)RMX_DX(0x804E5638, &srdComboMeters()[0]);
    cs[1] = (u8 *)RMX_DX(0x804E5670, &srdComboMeters()[1]);
    cs[2] = (u8 *)RMX_DX(0x804E56A8, &srdComboMeters()[2]);
    cs[3] = (u8 *)RMX_DX(0x804E56E0, &srdComboMeters()[3]);

    map = (u8 **)RMX_DX(0x804E5608, &rmxComboStructMap);
    for (i = 0; i < 4; i++)
    {
        map[i] = cs[i];
    }

    x_coords = *(s32 **)RMX_DX(0x80131588, &gIFCommonPlayerInterface.player_pos_x);
    for (i = 0; i < 4; i++)
    {
        s32 x = RMX_COMBO_X(i);
        f32 fx = 0.0F;
        if (x != 0)
        {
            fx = (f32)x + (-45.0F);
        }
        *(f32 *)(cs[i] + RMX_DX(0x18, offsetof(IFRemixComboMeter, x_coord))) = fx;
    }

    match_info = *(u8 **)RMX_DX(0x800A50E8, &gSCManagerBattleState);
    for (i = 0; i < 4; i++)
    {
        RMX_COMBO_INIT_PLAYER(i);
    }

    if ((*(u32 *)RMX_DX(0x804F7568, srd_home_rmxVsRemixModeFlag()) != 4U) || (*(s8 *)RMX_DX(0x800A4AE0, &gSCManagerSceneData.is_suddendeath) == 0))
    {
        for (i = 0; i < 4; i++)
        {
            *(u32 *)(cs[i] + RMX_DX(0x04, offsetof(IFRemixComboMeter, max_combo_hits))) = 0;
            *(u32 *)(cs[i] + RMX_DX(0x08, offsetof(IFRemixComboMeter, max_combo_damage))) = 0;
            *(u32 *)(cs[i] + RMX_DX(0x24, offsetof(IFRemixComboMeter, highest_combo_vs[0]))) = 0;
            *(u32 *)(cs[i] + RMX_DX(0x28, offsetof(IFRemixComboMeter, highest_combo_vs[1]))) = 0;
            *(u32 *)(cs[i] + RMX_DX(0x2C, offsetof(IFRemixComboMeter, highest_combo_vs[2]))) = 0;
            *(u32 *)(cs[i] + RMX_DX(0x30, offsetof(IFRemixComboMeter, highest_combo_vs[3]))) = 0;
        }
    }

    text_map = (u8 **)RMX_DX(0x804E55E0, (u8 *[5]){0});
    num_map = (u8 **)RMX_DX(0x804E55F4, (u8 *[5]){0});
    file_base = *(u8 **)RMX_DX(0x804E55DC, &rmxComboFile);

    if ((*(u8 *)RMX_DX(0x800A4AD0, &gSCManagerSceneData.scene_curr) == 0x16) && (*(u8 *)RMX_DX(0x800A4D0A, &gSCManagerBattleState->is_team_battle) != 0))
    {
        u32 *team_offsets = (u32 *)RMX_DX(0x804E5618, srd_home_rmxComboTeamOffsets());
        for (i = 0; i < 4; i++)
        {
            u32 team = RMX_COMBO_TEAM(i);
            text_map[i] = file_base + team_offsets[team * 2];
            num_map[i] = file_base + team_offsets[team * 2 + 1];
        }
        text_map[4] = file_base + 0x2988;
        num_map[4] = file_base + 0x8AE8;
    }
    else
    {
        text_map[0] = file_base + 0x0808;
        text_map[1] = file_base + 0x1068;
        text_map[2] = file_base + 0x18C8;
        text_map[3] = file_base + 0x2128;
        text_map[4] = file_base + 0x2988;

        num_map[0] = file_base + 0x2BE8;
        num_map[1] = file_base + 0x43A8;
        num_map[2] = file_base + 0x5B68;
        num_map[3] = file_base + 0x7328;
        num_map[4] = file_base + 0x8AE8;
    }
    RMX_COMBO_BIND_COLORS()
}

static void rmxComboMeterSetupBody(void)
{
    f32 y_coord;
    s32 pos_setting;
    u8 stage_id;
    u32 active_count;
    RMX_COMBO_SWAP_TABLES();
    u32 port;
    u8 *match_info;
    u8 player_type;
    void *fp;
    u8 *combo_struct;
    void (*run_fn)(GObj *);
    s32 i;
    GObj *gobj;
    u8 *file_base;
    SObj *sobj;
    f32 x_pos;

    y_coord = 167.0F;
    pos_setting = *(s32 *)RMX_DX(0x80466FF4, (u8 *)srd_home_rmxToggleDragonKingHudEntry() + 4);
    if (pos_setting != 2)
    {
        if (pos_setting == 1)
        {
            y_coord = 50.0F;
        }
        else
        {
            stage_id = *(u8 *)(*(u8 **)RMX_DX(0x800A50E8, &gSCManagerBattleState) + RMX_DX(1, offsetof(SCBattleState, gkind)));
            if ((stage_id == 0x35) || (stage_id == 0xAD))
            {
                y_coord = 50.0F;
            }
        }
    }

    rmxComboMeterInitializeComboStructs();

    active_count = 0;
    x_coord_table = (u32 *)RMX_DX(0x804E61D0, srd_x);
    combo_struct_table = (u8 **)RMX_DX(0x804E61D8, srd_entries);

    for (port = 0; port < 4; port++)
    {
        match_info = *(u8 **)RMX_DX(0x800A50E8, &gSCManagerBattleState);
        player_type = *(u8 *)RMX_DX((match_info + port * 0x74 + 0x22), &((SCBattleState *)match_info)->players[port].pkind);
        if (player_type < 2U)
        {
            fp = RMX_CF(0x8049EA34, void *(*)(u32), rmxComboFighter)(port);
            active_count++;
            combo_struct = (u8 *)RMX_DX((0x804E5638 + port * 0x38), &srdComboMeters()[port]);
            *(void **)(combo_struct + RMX_DX(0x20, offsetof(IFRemixComboMeter, fp))) = fp;
            if (active_count < 3U)
            {
                *x_coord_table = *(u32 *)(combo_struct + RMX_DX(0x18, offsetof(IFRemixComboMeter, x_coord)));
                x_coord_table++;
                *combo_struct_table = combo_struct;
                *(u32 *)RMX_DX(((u8 *)combo_struct_table + 8), &srd_ports[active_count - 1]) = port;
                combo_struct_table++;
            }
        }
    }

    if ((RMX_COMBO_SWAP_ENABLED() != 0) && (active_count == 2U))
    {
        u32 *x_tbl = (u32 *)RMX_DX(0x804E61D0, srd_x);
        u8 **cs_tbl = (u8 **)RMX_DX(0x804E61D8, srd_entries);
        u32 *port_tbl = (u32 *)RMX_DX(0x804E61E0, srd_ports);
        u8 **ptr_tbl = (u8 **)RMX_DX(0x804E5608, &rmxComboStructMap);
        u8 *cs1 = cs_tbl[1];
        u8 *cs0 = cs_tbl[0];

        *(u32 *)(cs1 + RMX_DX(0x18, offsetof(IFRemixComboMeter, x_coord))) = x_tbl[0];
        ptr_tbl[port_tbl[0]] = cs1;
        *(u32 *)(cs0 + RMX_DX(0x18, offsetof(IFRemixComboMeter, x_coord))) = x_tbl[1];
        ptr_tbl[port_tbl[1]] = cs0;
    }

    run_fn = (void (*)(GObj *))RMX_DX(0x804E61E8, rmxComboRunProc());
    combo_struct = (u8 *)RMX_DX(0x804E5638, &srdComboMeters()[0]);
    for (i = 0; i < 4; i++)
    {
        if (*(void **)(combo_struct + RMX_DX(0x20, offsetof(IFRemixComboMeter, fp))) != NULL)
        {
            gobj = gcMakeGObjSPAfter(0x3FE, run_fn, 0xB, 0x80000000U);
            gcAddGObjDisplay(gobj, lbCommonDrawSObjAttr, 0x18, 0x80000000U, (u32)-1);
            run_fn = NULL;

            file_base = *(u8 **)RMX_DX(0x804E55DC, &rmxComboFile);
            sobj = lbCommonMakeSObjForGObj(gobj, (Sprite *)(file_base + 0x818));
            *(u32 *)(RMX_AT(sobj, 0x58, pos.x)) = *(u32 *)(combo_struct + RMX_DX(0x18, offsetof(IFRemixComboMeter, x_coord)));
            *(f32 *)(RMX_AT(sobj, 0x5C, pos.y)) = y_coord;
            *(u16 *)(RMX_AT(sobj, 0x24, sprite.attr)) = 0x201;

            sobj = lbCommonMakeSObjForGObj(gobj, (Sprite *)(file_base + 0x2BF8));
            x_pos = *(f32 *)(combo_struct + RMX_DX(0x18, offsetof(IFRemixComboMeter, x_coord))) + 64.0F;
            *(f32 *)(RMX_AT(sobj, 0x58, pos.x)) = x_pos;
            *(f32 *)(RMX_AT(sobj, 0x5C, pos.y)) = y_coord;
            *(u16 *)(RMX_AT(sobj, 0x24, sprite.attr)) = 0x201;

            sobj = lbCommonMakeSObjForGObj(gobj, (Sprite *)(file_base + 0x2BF8));
            x_pos = x_pos + 9.0F;
            *(f32 *)(RMX_AT(sobj, 0x58, pos.x)) = x_pos;
            *(f32 *)(RMX_AT(sobj, 0x5C, pos.y)) = y_coord;
            *(u16 *)(RMX_AT(sobj, 0x24, sprite.attr)) = 0x201;

            sobj = lbCommonMakeSObjForGObj(gobj, (Sprite *)(file_base + 0x2BF8));
            x_pos = x_pos + 9.0F;
            *(f32 *)(RMX_AT(sobj, 0x58, pos.x)) = x_pos;
            *(f32 *)(RMX_AT(sobj, 0x5C, pos.y)) = y_coord;
            *(u16 *)(RMX_AT(sobj, 0x24, sprite.attr)) = 0x201;

            *(GObj **)(combo_struct + RMX_DX(0x18, offsetof(IFRemixComboMeter, meter_gobj))) = gobj;
            *(u32 *)(RMX_AT(gobj, 0x7C, flags)) = 1;
            *(u32 *)(RMX_AT(gobj, 0x38, camera_tag)) = 0;
        }
        RMX_COMBO_NEXT();
    }
}

void rmxComboMeterSetupGuard(void)
{
    RMX_COMBO_BUFFER();

    if (RMX_COMBO_ENABLED() == 0)
    {
        return;
    }

    /* Inline Render.load_file_(0x9A6, file_slot) so total stack depth at lbReloc/syDma
     * is 0x18 (rmxComboMeterSetup) + 0x18 (rmxComboMeterSetupGuard) == 0x30, matching
     * original ComboMeter.setup_ (0x10) + Render.load_file_ (0x20) == 0x30 byte-for-byte. */
    *(u32 *)RMX_DX(0x80400934, &srd_file_id) = 0x9A6;
    buf = syTaskmanMalloc(lbRelocGetAllocSize((u32 *)RMX_DX(0x80400934, &srd_file_id), 1), 0x10);
    lbRelocLoadFilesExtern((u32 *)RMX_DX(0x80400934, &srd_file_id), 1, (void **)RMX_DX(0x804E55DC, &rmxComboFile), buf);

    rmxComboMeterSetupBody();
}

void rmxComboMeterSetup(void)
{
    rmxComboMeterSetupGuard();
}
