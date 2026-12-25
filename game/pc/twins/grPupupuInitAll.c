/* SRD twin of src/remix/hook-parents/grPupupuInitAll.c (written by make_twin.py).
 * source-sha256-lf: 0a3ba24327a82c12f29718dd565b4c5e7ed16bc8f89676c3b1772df8c66a4cf6
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_grPupupuInitAll -> BSR's grPupupuInitAll through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <gr/ground.h>
#include <sc/scene.h>
#include "rmx.h"

extern GObj *grPupupuMakeMapGObj(intptr_t dobjdesc_offset, intptr_t mobjsub_offset, void (*proc_display)(GObj*), u8 dl_link);
extern void grDisplayLayer0PriProcDisplay(GObj *ground_gobj);
extern void grDisplayLayer3PriProcDisplay(GObj *ground_gobj);
extern s32 syUtilsRandIntRange(s32 range);
extern s32 efParticleGetLoadBankID(uintptr_t script_lo, uintptr_t script_hi, uintptr_t texture_lo, uintptr_t texture_hi);
extern u32 rmxToggleWhispyMode[];

// 0x8010658C  grPupupuInitAll (ovl2, 328 bytes)
void rmxHP_grPupupuInitAll(void)
{
    s32 is_dg = (gSCManagerBattleState->gkind == 0x95);

    gGRCommonStruct.pupupu.map_head = (void*) ((uintptr_t)RMX_RT(void *, gMPCollisionGroundData->map_nodes) - (is_dg ? 0x158 : 0x10F0));
    gGRCommonStruct.pupupu.map_gobj[0] = grPupupuMakeMapGObj(is_dg ? 0x158 : 0x10F0, is_dg ? 0x298 : 0x0F00, grDisplayLayer0PriProcDisplay, 4);
    gGRCommonStruct.pupupu.map_gobj[1] = grPupupuMakeMapGObj(is_dg ? 0x798 : 0x1770, is_dg ? 0x960 : 0x13B0, grDisplayLayer0PriProcDisplay, 4);
    gGRCommonStruct.pupupu.map_gobj[2] = grPupupuMakeMapGObj(is_dg ? 0x1A20 : 0x2A80, 0x0, grDisplayLayer0PriProcDisplay, 4);
    gGRCommonStruct.pupupu.map_gobj[3] = grPupupuMakeMapGObj(is_dg ? 0x2190 : 0x31F8, 0x0, grDisplayLayer3PriProcDisplay, 16);

    gGRCommonStruct.pupupu.whispy_eyes_status   =
    gGRCommonStruct.pupupu.whispy_mouth_status  =
    gGRCommonStruct.pupupu.whispy_mouth_texture =
    gGRCommonStruct.pupupu.whispy_eyes_texture  = -1;

    gGRCommonStruct.pupupu.whispy_status        = 0;
    gGRCommonStruct.pupupu.lr_players           = 1;

    {
        s32 rand_wind = syUtilsRandIntRange(GRPUPUPU_WHISPY_WAIT_DURATION_RANDOM);
        if ((gSCManagerSceneData.scene_curr != 1) && (rmxToggleWhispyMode[1] == 3))
        {
            rand_wind = 0x100;
        }
        else
        {
            rand_wind += GRPUPUPU_WHISPY_WAIT_DURATION_BASE;
        }
        gGRCommonStruct.pupupu.whispy_wind_wait = rand_wind;
    }

    gGRCommonStruct.pupupu.whispy_blink_wait    = syUtilsRandIntRange(GRPUPUPU_WHISPY_BLINK_WAIT_RANDOM) + GRPUPUPU_WHISPY_BLINK_WAIT_BASE;

    gGRCommonStruct.pupupu.flowers_back_status  =
    gGRCommonStruct.pupupu.flowers_front_status = 0;

    gGRCommonStruct.pupupu.flowers_back_wait    = 15;
    gGRCommonStruct.pupupu.flowers_front_wait   = 22;

    gGRCommonStruct.pupupu.particle_bank_id = efParticleGetLoadBankID(RMX_VS(0x024FB5E0, lGRPupupuParticleScriptBankLo), RMX_VS(0x024FB780, lGRPupupuParticleScriptBankHi), RMX_VS(0x024FB780, lGRPupupuParticleTextureBankLo), RMX_VS(0x024FC900, lGRPupupuParticleTextureBankHi));
}
