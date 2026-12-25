/* SRD twin of src/remix/hook-parents/efManagerQuakeMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: 90956a9697bda82c5cb87ee88adbdb37575ce8332c2cdebe2bcc830429d59abb
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerQuakeMakeEffect -> BSR's efManagerQuakeMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerQuakeMakeEffect (vanilla 0x801008F4, ovl2, ROM 0x07C0F4, 356 bytes).
// Spawns a screen-shake (quake) effect GObj.
//
// Vanilla body from ssb-decomp-re src/ef/efmanager.c, with the Remix 2.0.1 patch folded in:
//   0x80100964  Accessibility.screenshake_toggle (0x80517094, 112 B, j; delay nop 0x80100968):
//               overrides the switch magnitude selector (not the saved argument used for
//               ep->effect_vars.quake.priority = 3 - magnitude):
//               - if stage gkind == 189 (0xBD) and Accessibility.ParamMakeEffect.gobj != NULL
//                 and (*(s16 *)(gobj + 0x18C) & 4) != 0 -> switch_mag = -1 (skip anim);
//               - else if Toggles.entry_screenshake[1] == 1 -> switch_mag = 0 (light);
//               - else if Toggles.entry_screenshake[1] >= 2 -> switch_mag = -1 (off).
#include <ef/effect.h>
#include <sc/scene.h>
#include "rmx.h"

extern EFStruct *efManagerGetEffectNoForce(void);
extern void efManagerQuakeFuncRun(GObj *effect_gobj);
extern intptr_t RMX_XN(llEFCommonEffects1QuakeMag0AnimJoint);
extern intptr_t RMX_XN(llEFCommonEffects1QuakeMag1AnimJoint);
extern intptr_t RMX_XN(llEFCommonEffects1QuakeMag2AnimJoint);
extern intptr_t RMX_XN(llEFCommonEffects1QuakeMag3AnimJoint);

extern void *rmxAccessibilityParamGObj;    // Accessibility.ParamMakeEffect.gobj
extern u32 rmxTogglesEntryScreenshake[];   // Toggles.entry_screenshake

// 0x801008F4
GObj* rmxHP_efManagerQuakeMakeEffect(s32 magnitude)
{
    s32 unused[2];
    EFStruct *ep;
    GObj *effect_gobj;
    s32 switch_mag;

    ep = efManagerGetEffectNoForce();

    if (ep == NULL)
    {
        return NULL;
    }
    effect_gobj = gcMakeGObjSPAfter(nGCCommonKindEffect, efManagerQuakeFuncRun, nGCCommonLinkIDEffect, GOBJ_PRIORITY_DEFAULT);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    effect_gobj->user_data.p = ep;

    gcAddXObjForDObjFixed(gcAddDObjForGObj(effect_gobj, NULL), nGCMatrixKindTra, 0);

    switch_mag = magnitude;
    if (((u32)((s32)gSCManagerBattleState->gkind - 189) < 1U) &&
        (rmxAccessibilityParamGObj != NULL) &&
        ((RMX_BM(s16, rmxAccessibilityParamGObj, 0x18C, 4, (u32)((((FTStruct *)rmxAccessibilityParamGObj)->is_magnify_show ? 0x4U : 0U)))) != 0))
    {
        switch_mag = -1;
    }
    else if (rmxTogglesEntryScreenshake[1] != 0)
    {
        if (rmxTogglesEntryScreenshake[1] < 2)
        {
            switch_mag = 0;
        }
        else
        {
            switch_mag = -1;
        }
    }

    switch (switch_mag)
    {
    case 0:
        gcAddAnimJointAll(effect_gobj, lbRelocGetFileData(AObjEvent32**, gEFManagerFiles[0], RMX_LL(llEFCommonEffects1QuakeMag0AnimJoint)), 0.0F);
        break;

    case 1:
        gcAddAnimJointAll(effect_gobj, lbRelocGetFileData(AObjEvent32**, gEFManagerFiles[0], RMX_LL(llEFCommonEffects1QuakeMag1AnimJoint)), 0.0F);
        break;

    case 2:
        gcAddAnimJointAll(effect_gobj, lbRelocGetFileData(AObjEvent32**, gEFManagerFiles[0], RMX_LL(llEFCommonEffects1QuakeMag2AnimJoint)), 0.0F);
        break;

    case 3:
        gcAddAnimJointAll(effect_gobj, lbRelocGetFileData(AObjEvent32**, gEFManagerFiles[0], RMX_LL(llEFCommonEffects1QuakeMag3AnimJoint)), 0.0F);
        break;

    default:
        break;
    }
    gcPlayAnimAll(effect_gobj);

    ep->effect_vars.quake.priority = 3 - magnitude;

    return effect_gobj;
}
