/* SRD twin of src/remix/hook-parents/efManagerCaptainFalconPunchMakeEffect.c (written by make_twin.py).
 * source-sha256-lf: be2f2fe40b859df99a719f1e12b2bfc0136266cd45fee7008e0f657806215ea0
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_efManagerCaptainFalconPunchMakeEffect -> BSR's efManagerCaptainFalconPunchMakeEffect through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: efManagerCaptainFalconPunchMakeEffect (vanilla 0x80101F84, ovl2, ROM 0x07D784, 148 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ef/efmanager.c, with the Remix 2.0.1 patches folded in:
//
//   0x80101F90  CaptainShared.get_punch_anim_struct_ (src/captainshared.asm:172, fragment 0x8053B5A0, 184 bytes),
//               `j`: picks the effect desc by character (Kirby: copied character). 0x80101F94/98 are nopped.
//   0x80101FC8  CaptainShared.get_punch_bone_ (src/captainshared.asm:339, fragment 0x8053B788, 92 bytes), `j`:
//               picks the attach joint. 0x80101FCC..0x80101FE0 are nopped.
//
// Live-in: the first fragment reads v1 as the fighter struct, which the parent never sets. All three callers in the
// ROM hold v1 == ftGetStruct(fighter_gobj) at the call (ftCaptainSpecialNProcUpdate and the Kirby copy: `lw v1,
// 0x84(a0)`; WolfUSP at 0x80554898: a0 = v1->fighter_gobj, and PokemonAnnouncer.slash_announcement_ keeps v1), so it
// is taken from fighter_gobj here.
//
// Known edge: the fragment keeps the character id in t0 across firepunch_announcement_, which does not save t0
// around the sound call; here the id survives it. Differs only for JFalcon / Dragon King while the call plays.
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include <reloc_data.h>
#include "rmx.h"

extern EFDesc dEFManagerCaptainFalconPunchEffectDesc;
extern GObj* efManagerMakeEffectForce(EFDesc *effect_desc);

extern void RMX_XN(rmxFirePunchAnnouncement)(void);     // PokemonAnnouncer.firepunch_announcement_
extern EFDesc RMX_XN(rmxPunchDescGND);                  // CaptainShared.punch_anim_struct
extern EFDesc RMX_XN(rmxPunchDescJFalcon);              // CaptainShared.punch_anim_struct_JFALCON
extern EFDesc RMX_XN(rmxPunchDescDragonKing);           // CaptainShared.punch_anim_struct_DRAGONKING
extern EFDesc RMX_XN(rmxSlashDescWolf);                 // CaptainShared.slash_anim_struct_WOLF
extern EFDesc RMX_XN(rmxUSmashDescMewtwo);              // CaptainShared.usmash_anim_struct_MTWO

// 0x80101F84
GObj* rmxHP_efManagerCaptainFalconPunchMakeEffect(GObj *fighter_gobj)
{
    FTStruct *fp;
    EFStruct *ep;
    DObj *dobj, *joint;
    GObj *effect_gobj;
    EFDesc *desc;
    s32 kind;

    fp = ftGetStruct(fighter_gobj);
    kind = fp->fkind;

    if (kind == nFTKindKirby)
    {
        kind = fp->passive_vars.kirby.copy_id;
    }
    if (kind == 0x30)                       // JKirby
    {
        kind = fp->passive_vars.kirby.copy_id;
    }
    if (kind == 0x1E)                       // Ganondorf
    {
        desc = RMX_PUNCH_DESC(rmxPunchDescGND, fp);
    }
    else if (kind == 0x37)                  // Wolf
    {
        desc = RMX_PUNCH_DESC(rmxSlashDescWolf, fp);
    }
    else if (kind == 0x39)                  // Mewtwo
    {
        desc = RMX_PUNCH_DESC(rmxUSmashDescMewtwo, fp);
    }
    else
    {
        RMX_PUNCH_CALL(fp);

        if (kind == 0x28)                   // JFalcon
        {
            desc = RMX_PUNCH_DESC(rmxPunchDescJFalcon, fp);
        }
        else if (kind == 0x47)              // Dragon King
        {
            desc = RMX_PUNCH_DESC(rmxPunchDescDragonKing, fp);
        }
        else desc = &dEFManagerCaptainFalconPunchEffectDesc;
    }
    effect_gobj = efManagerMakeEffectForce(desc);

    if (effect_gobj == NULL)
    {
        return NULL;
    }
    ep = efGetStruct(effect_gobj);

    ep->fighter_gobj = fighter_gobj;

    fp = ftGetStruct(fighter_gobj);

    dobj = DObjGetStruct(effect_gobj);

    // get_punch_bone_: Captain, NCaptain, Ganondorf, JFalcon, Dragon King, Wolf: 16; Mewtwo: 18; others: 30
    if ((fp->fkind == nFTKindCaptain) || (fp->fkind == nFTKindNCaptain) || (fp->fkind == 0x1E) ||
        (fp->fkind == 0x28) || (fp->fkind == 0x47) || (fp->fkind == 0x37))
    {
        joint = fp->joints[16];
    }
    else if (fp->fkind == 0x39)
    {
        joint = fp->joints[18];
    }
    else joint = fp->joints[30];

    dobj->user_data.p = joint;

    dobj->rotate.vec.f.y = fp->lr * F_CLC_DTOR32(-90.0F);

    return effect_gobj;
}
