/* SRD twin of src/remix/hook-parents/ftParamSetHammerParams.c (written by make_twin.py).
 * source-sha256-lf: 2c0e738cbac01dfeae95a0561f35a2da6de2a3fe2c8c229409d32cca0f582d29
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamSetHammerParams -> BSR's ftParamSetHammerParams through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamSetHammerParams (0x800e8744). Vanilla body from ref/ssb-decomp-re with LinkShared.item_shield_fix_ folded in
// (fragment 0x8053AEB8, jal in place of the Link kind test): the test also accepts the Remix Links
// (Young Link 0x1F, E Link 0x23, J Link 0x27 and 0x5B).
#include <ft/fighter.h>
#include <it/item.h>
#include "rmx.h"

#define RMX_IS_LINK(k) (((k) == nFTKindLink) || ((k) == nFTKindNLink) || ((k) == 0x1F) || ((k) == 0x5B) || ((k) == 0x23) || ((k) == 0x27))
extern void ftParamTryUpdateItemMusic(void);

void rmxHP_ftParamSetHammerParams(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_IS_LINK(fp->fkind))
    {
        ftParamSetModelPartDefaultID(fighter_gobj, 21, -1);
        ftParamSetModelPartDefaultID(fighter_gobj, 19, 0);
    }
    ftParamTryUpdateItemMusic();
}
