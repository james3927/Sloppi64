/* SRD twin of src/remix/hook-parents/ftParamLinkResetShieldModelParts.c (written by make_twin.py).
 * source-sha256-lf: 82e91abfa8632f44c99e205b0e23bdc5347dfdd9f8fb9872758f29120fd5ed7c
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamLinkResetShieldModelParts -> BSR's ftParamLinkResetShieldModelParts through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamLinkResetShieldModelParts (0x800e86f0). Vanilla body from ref/ssb-decomp-re with LinkShared.item_shield_fix_ folded in
// (fragment 0x8053AEB8, jal in place of the Link kind test): the test also accepts the Remix Links
// (Young Link 0x1F, E Link 0x23, J Link 0x27 and 0x5B).
#include <ft/fighter.h>
#include <it/item.h>
#include "rmx.h"

#define RMX_IS_LINK(k) (((k) == nFTKindLink) || ((k) == nFTKindNLink) || ((k) == 0x1F) || ((k) == 0x5B) || ((k) == 0x23) || ((k) == 0x27))

void rmxHP_ftParamLinkResetShieldModelParts(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_IS_LINK(fp->fkind))
    {
        ftParamSetModelPartDefaultID(fighter_gobj, 21, 0);
        ftParamSetModelPartDefaultID(fighter_gobj, 19, -1);
    }
}
