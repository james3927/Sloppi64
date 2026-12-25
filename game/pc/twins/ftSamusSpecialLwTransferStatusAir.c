/* SRD twin of src/remix/hook-parents/ftSamusSpecialLwTransferStatusAir.c (written by make_twin.py).
 * source-sha256-lf: df3b26b8e56eb579ed51adac48239ebd72e1c47c9bf3d50f3685f4278582e98e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialLwTransferStatusAir -> BSR's ftSamusSpecialLwTransferStatusAir through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Vanilla ftsamusspeciallw.c with DSamusDSP.ground_y_velocity_patch_
 * (DSamusSpecial.asm:846). The jump delay slot loads 40.0F and the
 * branch-likely slot replaces it only for Dark Samus. s0 holds fp. */
#include <ft/fighter.h>
#include <ft/ftchar/ftsamus/ftsamus.h>
#include "rmx.h"

#define RMX_FKIND_DSAMUS        0x22
#define RMX_DSAMUS_BOMB_VEL_Y   8.0F      /* lui at, 0x4100 */

void rmxHP_ftSamusSpecialLwTransferStatusAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, nFTSamusStatusSpecialAirLw, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_NONE);

    if (fp->fkind == RMX_FKIND_DSAMUS)
    {
        fp->physics.vel_air.y = RMX_DSAMUS_BOMB_VEL_Y;
    }
    else fp->physics.vel_air.y = FTSAMUS_BOMB_VEL_Y_BASE;

    fp->jumps_used = attr->jumps_max;
}
