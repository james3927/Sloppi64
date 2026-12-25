/* SRD twin of src/remix/hook-parents/func_ovl2_801017E8.c (written by make_twin.py).
 * source-sha256-lf: be1868f3e6b2bce8f96a42532e690bacb24d54177efd44e71f871ae7c4f51a12
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_func_ovl2_801017E8 -> BSR's func_ovl2_801017E8 through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: func_ovl2_801017E8 (vanilla 0x801017E8, ovl2, ROM 0x07CFE8, 84 bytes): effect update routine.
//
// Vanilla body from ref/ssb-decomp-re src/ef/efmanager.c, with the two Remix 2.0.1 patches folded in:
//
//   0x801017F0  DragonKingNSP.augment_ball_update_routine_ (src/DragonKing/DragonKingSpecial.asm:646, fragment
//               0x8057DA18, 172 bytes), `jal`. ep + 4 holds a FTStruct pointer here (DragonKingNSP stores it there).
//               In hitlag (FTStruct + 0x40 != 0) the routine returns at once: no animation, no timer. Otherwise the
//               effect's root joint is moved to the world position of an offset from the part at FTStruct + 0x928
//               (Kirby 8 / JKirby 0x30: (310, 0, 100); everyone else: (-30, 0, 250)).
//   0x80101810  DragonKingNSP.destroy_ball_object_ (same file :713, fragment 0x8057DAC4, 56 bytes), `jal`: before the
//               original eject, clears FTStruct + 0xB20 (ball object) and + 0x9EC (on-hit routine). The routine stays
//               in the extension too (destroy_ball_on_hit_ calls it).
//
// Live-in registers: none beyond a0.
#include <ef/effect.h>
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FTKIND_KIRBY  8
#define RMX_FTKIND_JKIRBY 0x30

void rmxHP_func_ovl2_801017E8(GObj *effect_gobj)
{
    EFStruct *ep = efGetStruct(effect_gobj);
    FTStruct *fp = RMX_DKB_OWNER();
    DObj *dobj;
    RMX_DKB_POSITION();

    // DragonKingNSP.augment_ball_update_routine_
    if (fp->hitlag_tics != 0)
    {
        return;
    }
    if ((fp->fkind == RMX_FTKIND_KIRBY) || (fp->fkind == RMX_FTKIND_JKIRBY))
    {
        pos.x = 310.0F;
        pos.y = 0.0F;
        pos.z = 100.0F;
    }
    else
    {
        pos.x = -30.0F;
        pos.y = 0.0F;
        pos.z = 250.0F;
    }
    gmCollisionGetFighterPartsWorldPosition(*(DObj**)(RMX_AT(fp, 0x928, joints[16])), &pos);

    dobj = DObjGetStruct(effect_gobj);
    dobj->translate.vec.f.x = pos.x;
    dobj->translate.vec.f.y = pos.y;
    dobj->translate.vec.f.z = pos.z;

    ep = efGetStruct(effect_gobj);

    RMX_DKB_PLAY();

    if (ep->effect_vars.unknown1.efvars_unk1_0x0 == 0)
    {
        // DragonKingNSP.destroy_ball_object_
        ep = efGetStruct(effect_gobj);
        fp = RMX_DKB_OWNER();
        RMX_DKB_FREE();
        RMX_DKB_UNHOOK();
        efManagerSetPrevStructAlloc(ep);
        gcEjectGObj(effect_gobj);
    }
    else ep->effect_vars.unknown1.efvars_unk1_0x0--;
}
