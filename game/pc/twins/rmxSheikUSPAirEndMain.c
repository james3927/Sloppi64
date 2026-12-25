/* SRD twin of src/remix/callee/rmxSheikUSPAirEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6de436a8658cb0bd219fc1111e1f2c2b547a483bfb0d840438f9be7a7cfb0067
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikUSP.air_end_main_ (0x805655E4), rmxSheikUSPAirEndMain from src/remix/verified/sheik_usp_air_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikUSPEndInvisibility srd_pull_rmxSheikUSPAirEndMain_rmxSheikUSPEndInvisibility
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH42_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define SHEIK_USP_AIR_SPEED_DRIFT               0.9375F /* 0x3F700000: Air drift multiplier (15/16) entering fall */
#define SHEIK_USP_LANDING_LAG                   0.5F    /* 0x3F000000: Landing lag multiplier entering fall special */
void rmxSheikUSPEndInvisibility(FTStruct *fp);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH42_H_ */
void rmxSheikUSPEndInvisibility(FTStruct *fp)
{
    if (fp->motion_vars.flags.flag2 != 0)
    {
        fp->is_invisible = TRUE;
    }
    else
    {
        fp->is_invisible = FALSE;
    }
}
void rmxSheikUSPAirEndMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Update invisibility state according to moveset flag2 */
    rmxSheikUSPEndInvisibility(fp);

    /* 2. Check animation end: transition to special fall */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        ftCommonFallSpecialSetStatus(
            fighter_gobj,
            SHEIK_USP_AIR_SPEED_DRIFT, /* 0.9375F (0x3F700000) */
            0,                         /* unknown = 0 */
            1,                         /* is_fall_accelerate = 1 */
            0,                         /* is_goto_landing = 0 */
            SHEIK_USP_LANDING_LAG,     /* 0.5F (0x3F000000) */
            TRUE                       /* is_allow_interrupt = TRUE */
        );
    }
}
