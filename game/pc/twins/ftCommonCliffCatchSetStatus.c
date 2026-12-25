/* SRD twin of src/remix/hook-parents/ftCommonCliffCatchSetStatus.c (written by make_twin.py).
 * source-sha256-lf: cd2dbe47b9111de0de1659dde0538eea2526718e7ec77fbf7511069366bbe287
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonCliffCatchSetStatus -> BSR's ftCommonCliffCatchSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include <ef/effect.h>
#include "rmx.h"

extern u8 rmxSceneCurr;
extern u8 rmxTransferGameRules;
extern s32 rmxStaminaTotalHp;

void rmxHP_ftCommonCliffCatchSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f pos;

    if ((rmxSceneCurr == 22) && (rmxTransferGameRules == 5) && (rmxStaminaTotalHp < fp->percent_damage)) {
        return;
    }

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, nFTCommonStatusCliffCatch, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
    mpCommonSetFighterAir(fp);
    ftPhysicsStopVelAll(fighter_gobj);
    fp->coll_data.floor_line_id = -1;
    ftCommonCliffCommonProcPhysics(fighter_gobj);
    fp->is_cliff_hold = TRUE;
    if (fp->lr == +1) {
        mpCollisionGetFloorEdgeL(fp->coll_data.cliff_id, &pos);
    } else {
        mpCollisionGetFloorEdgeR(fp->coll_data.cliff_id, &pos);
    }
    efManagerFlashMiddleMakeEffect(&pos);
    fp->proc_damage = ftCommonCliffCommonProcDamage;
    ftParamSetCaptureImmuneMask(fp, FTCATCHKIND_MASK_TARUCANN);
}
