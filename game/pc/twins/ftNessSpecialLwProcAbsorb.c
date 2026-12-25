/* SRD twin of src/remix/hook-parents/ftNessSpecialLwProcAbsorb.c (written by make_twin.py).
 * source-sha256-lf: 4523645bd43f4dd6a796467806341a81968e68ac10d477b184cdbdd0cebd6200
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftNessSpecialLwProcAbsorb -> BSR's ftNessSpecialLwProcAbsorb through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftNessSpecialLwProcAbsorb
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <reloc_data.h>
#include "rmx.h"

void rmxHP_ftNessSpecialLwProcAbsorb(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    DObj *joint = fp->joints[nFTPartsJointTopN];

    if (fp->fkind != 0x26)
    {
        fp->lr = fp->absorb_lr;
    }

    joint->rotate.vec.f.y += F_CST_DTOR32(-180.0F);

    ftParamsUpdateFighterPartsTransformAll(fp->joints[nFTPartsJointTopN]);

    if (fp->ga == nMPKineticsGround)
    {
        if (fp->fkind != 0x36)
        {
            ftNessSpecialLwHitSetStatus(fighter_gobj);
        }
        else
        {
            ((void (*)(GObj *))RMX_VS(0x80551E2C, ftRemixPianoDSPGroundAbsorbInitialSetStatus))(fighter_gobj);
        }
    }
    else
    {
        if (fp->fkind != 0x36)
        {
            ftNessSpecialAirLwHitSetStatus(fighter_gobj);
        }
        else
        {
            ((void (*)(GObj *))RMX_VS(0x80551E7C, ftRemixPianoDSPAirAbsorbInitialSetStatus))(fighter_gobj);
        }
    }
}
