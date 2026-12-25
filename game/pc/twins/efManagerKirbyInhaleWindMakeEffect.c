/* SRD twin of src/remix/hook-parents/efManagerKirbyInhaleWindMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: b9ffcc9230791d4b42555e1a5c616c39aae6ced4835b32f3bb69a218ec11390e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerKirbyInhaleWindMakeEffect -> BSR's efManagerKirbyInhaleWindMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerKirbyInhaleWindMakeEffect (vanilla 0x801042B4, ovl2, ROM 0x07FAB4, 420 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ef/efmanager.c, with one Remix 2.0.1 patch folded in:
//
//   0x80104354  Dedede.dedede_inhale_gfx_routine_ (src/Dedede/Dedede.asm:745, fragment 0x8056FFCC, 40 bytes), `j`:
//               Replaces `lhu t6, 0x2A(v1); addiu a1, a1, 0x4240` (with `lw t6, 0x84(v0)` in the delay slot).
//               When the fighter's fkind is DEDEDE (0x40), passes Dedede.dedede_gfx_ instead of
//               efManagerKirbyInhaleWindProcUpdate to gcAddGObjProcess.
//
// Live-ins: none (fragment reads v0 = fighter_gobj, v1 = xf, set by parent).
#include <ef/effect.h>
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FKIND_DEDEDE 0x40

extern EFStruct* efManagerGetEffectForce(void);
extern void efManagerSetPrevStructAlloc(EFStruct *ep);
extern void efManagerKirbyInhaleWindProcUpdate(GObj *effect_gobj);
extern void rmxDededeInhaleGfx(GObj *effect_gobj);   // Dedede.dedede_gfx_

// 0x801042B4
LBParticle* rmxHP_efManagerKirbyInhaleWindMakeEffect(GObj *fighter_gobj)
{
    LBParticle *pc;
    LBTransform *xf;
    GObj *effect_gobj;
    EFStruct *ep;
    void (*proc)(GObj*);

    ep = efManagerGetEffectForce();

    if (ep == NULL)
    {
        return 0;
    }
    effect_gobj = gcMakeGObjSPAfter(nGCCommonKindEffect, NULL, nGCCommonLinkIDEffect, GOBJ_PRIORITY_DEFAULT);

    if (effect_gobj == NULL)
    {
        efManagerSetPrevStructAlloc(ep);

        return NULL;
    }
    effect_gobj->user_data.p = ep;

    pc = lbParticleMakeScriptID(gFTDataKirbyParticleBankID | LBPARTICLE_MASK_GENLINK(0), 0xC);

    if (pc != NULL)
    {
        xf = lbParticleAddTransformForStruct(pc, nLBTransformStatusDefault);

        if (xf != NULL)
        {
            LBParticleProcessStruct(pc);

            // Dedede.dedede_inhale_gfx_routine_ (Dedede.asm:745)
            proc = (ftGetStruct(fighter_gobj)->fkind == RMX_FKIND_DEDEDE) ? rmxDededeInhaleGfx : efManagerKirbyInhaleWindProcUpdate;

            if (xf->users_num == 0)
            {
                return NULL;
            }
            xf->translate = DObjGetStruct(fighter_gobj)->translate.vec.f;

            xf->translate.x += ftGetStruct(fighter_gobj)->lr * 800.0F;
            xf->translate.y += 230.0F;

            xf->scale.x = 1.0F;
            xf->scale.y = 1.0F;
            xf->scale.z = 1.0F;

            xf->rotate.z = (ftGetStruct(fighter_gobj)->lr == -1) ? F_CLC_DTOR32(90.0F) : F_CLC_DTOR32(-90.0F);

            effect_gobj->user_data.p = ep;

            gcAddGObjProcess(effect_gobj, proc, nGCProcessKindFunc, 3);

            ep->xf = pc->xf;

            ep->bank_id = pc->bank_id;

            ep->fighter_gobj = fighter_gobj;
        }
        else
        {
            lbParticleEjectStruct(pc);

            pc = NULL;
        }
    }
    return pc;
}
