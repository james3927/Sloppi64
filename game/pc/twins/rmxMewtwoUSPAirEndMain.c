/* SRD twin of src/remix/callee/rmxMewtwoUSPAirEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f12b2628b17e9751f0a50f6c7f3cf1f88a399d1206641b6b58f5bc83d15f266f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoUSP.air_end_main_ (0x8055AA04), rmxMewtwoUSPAirEndMain from src/remix/verified/mewtwo_usp_air_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoUSPEndInvisibility srd_pull_rmxMewtwoUSPAirEndMain_rmxMewtwoUSPEndInvisibility
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH38_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <PR/os.h>
#include "rmx.h"
#define MEWTWO_USP_AIR_DRIFT_FACTOR         0.9375F /* 0x3F700000: float 0.9375 */
#define MEWTWO_USP_LANDING_FSM              1.230769276618958F /* 0x3F9D89D9 exactly (1.23077F gives 0x3F9D89DF) */
void rmxMewtwoUSPEndInvisibility(FTStruct *fp);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH38_H_ */
void rmxMewtwoUSPEndInvisibility(FTStruct *fp)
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
void rmxMewtwoUSPAirEndMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    rmxMewtwoUSPEndInvisibility(fp);

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        ftCommonFallSpecialSetStatus(fighter_gobj, MEWTWO_USP_AIR_DRIFT_FACTOR, FALSE, TRUE, FALSE, MEWTWO_USP_LANDING_FSM, FALSE);
    }
}
