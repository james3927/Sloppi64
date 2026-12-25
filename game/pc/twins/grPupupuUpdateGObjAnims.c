/* SRD twin of src/remix/hook-parents/grPupupuUpdateGObjAnims.c (written by make_twin.py).
 * source-sha256-lf: 09d3fb4861501fecce63382254cc1985a055f253bc3219a7ce4ffa683691bf3e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_grPupupuUpdateGObjAnims -> BSR's grPupupuUpdateGObjAnims through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: grPupupuUpdateGObjAnims (vanilla 0x80106314, ovl2, ROM 0x081B14, 380 bytes), Dream Land (Whispy).
//
// Vanilla body from ssb-decomp-re src/gr/grcommon/grpupupu.c, with four Remix 2.0.1 patches folded in
// (Hazards.asm:3303-3373, "Changes hardcoding for Dream Greens animation"). Each patch also rewrites the delay-slot word
// after its `j` (inline_words in the manifest): it loads the Dream Greens stage id (0x95, Stages.id.DREAM_LAND_SR) into a
// scratch register (t0 / t5 / a2 / a2) for the fragment's compare; those values are dead afterwards.
//
// Every fragment reads gSCManagerBattleState->gkind (0x800A50E8, u8 at +1) and, when it is 0x95 (Dream Greens), swaps the
// vanilla table base for the Remix table DREAM_GREENS_OFFSETS at 0x8048D500 (inserted stages/dream_greens_offsets.bin,
// no symbol: bound as abs_syms rmxDreamGreensOffsets). Otherwise vanilla tables are used. Same indexing both ways.
//   0x8010634C  ..._animation_1 (0x8048D590, 40 B)  eyes anims:    table = DGO + 0x00 (vanilla dGRPupupuWhispyEyesAnims)
//   0x80106398  ..._animation_2 (0x8048D5B8, 48 B)  mouth anims:   table = DGO + 0x20 (vanilla dGRPupupuWhispyMouthAnims)
//   0x80106414  ..._animation_3 (0x8048D5E8, 48 B)  mouth textures: entry = *(DGO + 0x60 + idx) (vanilla ...MouthTextures)
//   0x80106460  ..._animation_4 (0x8048D618, 48 B)  eyes textures:  entry = *(DGO + 0x78 + idx) (vanilla ...EyesTextures)
// where idx = lr_players*12 + texture*4, the same index the parent already computes (t4 / t1).
// Live-in: none (fragments use only registers the parent set from gGRCommonStruct; a0..a3 not read).
#include <sys/objman.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include "rmx.h"

extern intptr_t dGRPupupuWhispyEyesAnims[][2][2];
extern intptr_t dGRPupupuWhispyMouthAnims[][4][2];
extern intptr_t dGRPupupuWhispyMouthTextures[][3];
extern intptr_t dGRPupupuWhispyEyesTextures[][3];
extern u8 rmxDreamGreensOffsets[];          // DREAM_GREENS_OFFSETS = 0x8048D500 (abs_syms)

// 0x80106314
void rmxHP_grPupupuUpdateGObjAnims(void)
{
    RMX_DREAM_TABLES();

    if (gGRCommonStruct.pupupu.whispy_eyes_status != -1)
    {
        intptr_t (*tbl)[2][2];
        intptr_t *ent;
        intptr_t offset;

        if (gSCManagerBattleState->gkind == 0x95) tbl = RMX_DREAM_EYES();
        else tbl = dGRPupupuWhispyEyesAnims;
        ent = tbl[gGRCommonStruct.pupupu.lr_players][gGRCommonStruct.pupupu.whispy_eyes_status];
        offset = ent[1];

        gcAddAnimAll
        (
            gGRCommonStruct.pupupu.map_gobj[0],
            (AObjEvent32**)(ent[0] + (uintptr_t)gGRCommonStruct.pupupu.map_head),
            (AObjEvent32***)((offset != 0) ? (void*) ((uintptr_t)gGRCommonStruct.pupupu.map_head + offset) : NULL),
            0.0F
        );
        gcPlayAnimAll(gGRCommonStruct.pupupu.map_gobj[0]);

        gGRCommonStruct.pupupu.whispy_eyes_status = -1;
    }
    if (gGRCommonStruct.pupupu.whispy_mouth_status != -1)
    {
        intptr_t (*tbl)[4][2];
        intptr_t *ent;

        if (gSCManagerBattleState->gkind == 0x95) tbl = RMX_DREAM_MOUTH();
        else tbl = dGRPupupuWhispyMouthAnims;
        ent = tbl[gGRCommonStruct.pupupu.lr_players][gGRCommonStruct.pupupu.whispy_mouth_status];

        gcAddAnimAll
        (
            gGRCommonStruct.pupupu.map_gobj[1],
            (AObjEvent32**)(ent[0] + (uintptr_t)gGRCommonStruct.pupupu.map_head),
            (AObjEvent32***)(ent[1] + (uintptr_t)gGRCommonStruct.pupupu.map_head),
            0.0F
        );
        gcPlayAnimAll(gGRCommonStruct.pupupu.map_gobj[1]);

        gGRCommonStruct.pupupu.whispy_mouth_status = -1;
    }
    if (gGRCommonStruct.pupupu.whispy_mouth_texture != -1)
    {
        intptr_t (*tbl)[3];

        if (gSCManagerBattleState->gkind == 0x95) tbl = RMX_DREAM_LIPS();
        else tbl = dGRPupupuWhispyMouthTextures;

        gcAddAnimJointAll
        (
            gGRCommonStruct.pupupu.map_gobj[2],
            (AObjEvent32**)(tbl[gGRCommonStruct.pupupu.lr_players][gGRCommonStruct.pupupu.whispy_mouth_texture] + (uintptr_t)gGRCommonStruct.pupupu.map_head),
            0.0F
        );
        gcPlayAnimAll(gGRCommonStruct.pupupu.map_gobj[2]);

        gGRCommonStruct.pupupu.whispy_mouth_texture = -1;
    }
    if (gGRCommonStruct.pupupu.whispy_eyes_texture != -1)
    {
        intptr_t (*tbl)[3];

        if (gSCManagerBattleState->gkind == 0x95) tbl = RMX_DREAM_LIDS();
        else tbl = dGRPupupuWhispyEyesTextures;

        gcAddAnimJointAll
        (
            gGRCommonStruct.pupupu.map_gobj[3],
            (AObjEvent32**)(tbl[gGRCommonStruct.pupupu.lr_players][gGRCommonStruct.pupupu.whispy_eyes_texture] + (uintptr_t)gGRCommonStruct.pupupu.map_head),
            0.0F
        );
        gcPlayAnimAll(gGRCommonStruct.pupupu.map_gobj[3]);

        gGRCommonStruct.pupupu.whispy_eyes_texture = -1;
    }
}
