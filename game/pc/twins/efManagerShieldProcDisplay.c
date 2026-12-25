/* SRD twin of src/remix/hook-parents/efManagerShieldProcDisplay.c (written by make_twin.py).
 * source-sha256-lf: d283eb81e6c030d712789ce2cb4f596daae085988b516bf88d7d1e5e554287ca
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerShieldProcDisplay -> BSR's efManagerShieldProcDisplay through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// NOTE (lead ruling 6 Dec): the asm's Sonic test compares fkind<<2 with 0x3B and never matches, so the classic-Sonic costume shift of 6 applies to every character. That is a Remix bug; the C keeps it on purpose.
// Hook parent: efManagerShieldProcDisplay
// Vanilla: ovl2 vram 0x80101024, rom 0x07c824, 228 bytes (segment_vram 0x800d6490).
// Patches:
//  - site 0x801010e8 (vanilla "or t6,t7,t5"): j Shield.color_fix_ (0x804e0678). The fragment re-does the or
//    (t6 = vanilla env rgb word), then picks the shield env colour (t8) and returns to 0x801010f0 (the jal)
//    with t8 = colour | 0xC0, replacing the vanilla "ori t8,t6,0xc0" at 0x801010ec (inline patch -> nop).
//  - Fragment logic: ep = effect struct (a0+0x84); fgobj = ep->fighter_gobj (+4); port = ep->player (+0x18).
//    No fighter -> vanilla colour. state = Shield.state_table[port]: 0 -> team/ffa/cpu colour,
//    0x10 -> vanilla colour, 0x11 -> costume colour index from Character.costume_shield_color.table
//    (classic Sonic shifts costume by 6), else table_custom[state].
// Live-in registers from the parent: a0 = effect_gobj only; t6/t7/t5 are recomputed by the fragment or by this C.
// Note: the fragment ignores is_damage_shield (vanilla uses it for the colour table index only).
// Note: the fragment's Sonic test compares (char_id*4) with 0x3b (never equal): reproduced as written.
#include <ef/effect.h>
#include <ft/fighter.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

extern SYColorRGBPair dEFManagerShieldColors[];
extern u32 RMX_XN(rmxShieldStateTable)[];        // Shield.state_table
extern u8 *RMX_XN(rmxCostumeShieldColor)[];      // Character.costume_shield_color.table
extern u8 RMX_XN(rmxSonicClassic)[];             // Sonic.classic_table
extern u32 rmxShieldTableCustom[];       // Shield.color_fix_.table_custom
extern u32 rmxShieldTableTeam[];         // Shield.color_fix_.table_team
extern u32 rmxShieldTableFfa[];          // Shield.color_fix_.table_ffa

void rmxHP_efManagerShieldProcDisplay(GObj *effect_gobj)
{
    EFStruct *ep = efGetStruct(effect_gobj);
    s32 id = (ep->effect_vars.shield.is_damage_shield != FALSE) ? 4 : ep->effect_vars.shield.player;
    u32 env;
    u32 color;

    gDPPipeSync(gSYTaskmanDLHeads[1]++);
    gDPSetPrimColor(gSYTaskmanDLHeads[1]++, 0, 0, dEFManagerShieldColors[id].prim.r, dEFManagerShieldColors[id].prim.g, dEFManagerShieldColors[id].prim.b, 0xC0);

    env = (RMX_SHIELD_RED()) | (dEFManagerShieldColors[id].env.g << 16) | (dEFManagerShieldColors[id].env.b << 8);

    if (RMX_SHIELD_VANILLA())
    {
        color = env;
    }
    else
    {
        FTStruct *fp = ftGetStruct(ep->fighter_gobj);
        RMX_SHIELD_PORT();
        u32 state = RMX_SHIELD_STATE();

        if (state == 0)
        {
            if (RMX_SHIELD_TEAM())
            {
                color = rmxShieldTableTeam[fp->team];
            }
            else if (RMX_SHIELD_CPU())
            {
                color = 0;
            }
            else color = rmxShieldTableFfa[port];
        }
        else if (state == 0x10)
        {
            color = env;
        }
        else
        {
            if (state == 0x11)
            {
                RMX_SHIELD_ROW();
                s32 costume = fp->costume;

                if (((u32)fp->fkind << 2) != 0x3B)
                {
                    if (RMX_SHIELD_CLASSIC() != 0)
                    {
                        costume += 6;
                    }
                }
                RMX_SHIELD_SLOT();
            }
            RMX_SHIELD_CUSTOM();
        }
    }
    gSYTaskmanDLHeads[1]->words.w0 = 0xFB000000;
    (gSYTaskmanDLHeads[1]++)->words.w1 = color | 0xC0;

    gcDrawDObjTreeDLLinksForGObj(effect_gobj);
}
