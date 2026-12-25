/* SRD twin of src/remix/callee/rmxSSonicUSPAirEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bb8242af8d392cbd110e26bac2a928301e9c369a60bb222fb26151a09dd5e50c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SSonicUSP.air_end_main_ (0x80561A68), rmxSSonicUSPAirEndMain from src/remix/verified/ssonic_usp_air_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSSonicUSPEndInvisibility srd_pull_rmxSSonicUSPAirEndMain_rmxSSonicUSPEndInvisibility
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH64_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxSSonicUSPEndInvisibility(FTStruct *fp);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH64_H_ */
void rmxSSonicUSPEndInvisibility(FTStruct *fp)
{
    /* Set or clear invisibility based on moveset variable 3 (flag2) */
    if (fp->motion_vars.flags.flag2 != 0)
    {
        fp->is_invisible = TRUE;
    }
    else
    {
        fp->is_invisible = FALSE;
    }
}
void rmxSSonicUSPAirEndMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Synchronize invisibility flag with moveset animation script */
    rmxSSonicUSPEndInvisibility(fp);

    /* 2. On animation end, transition to Wait (grounded) or Fall (aerial) */
    if (fighter_gobj->anim_frame <= 0.0f)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
