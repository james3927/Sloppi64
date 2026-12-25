/* SRD twin of src/remix/callee/rmxMarinaDSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 29987bc966728b400660f9bdac145b522c5901eb90661ddf9816dd1d9cb11cb6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaDSP.air_initial_ (0x8056955C), rmxMarinaDSPAirInitial from src/remix/verified/bulk082_marinadsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaDSPAirBeginInitial srd_pull_rmxMarinaDSPAirInitial_rmxMarinaDSPAirBeginInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
extern void MarinaDSP_air_stow_initial_(GObj *fighter_gobj); RMX_XL(MarinaDSP_air_stow_initial_, srdBsrMarinaDSPAirStowInitial)
static void rmxMarinaDSPAirStowInitial(GObj *fighter_gobj)
{
    MarinaDSP_air_stow_initial_(fighter_gobj);
}
#else
extern void rmxMarinaDSPAirStowInitial(GObj *fighter_gobj);
#endif
extern void rmxMarinaDSPAirBeginInitial(GObj *fighter_gobj);
extern void ftNessSpecialLw_InitStatusVars(GObj *fighter_gobj);
void rmxMarinaDSPAirInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->item_gobj != NULL)
    {
        if (RMX_AM(RMX_FP_S32, fp, 0xADC, passive_vars.mario.is_expend_tornado) != 4)
        {
            rmxMarinaDSPAirStowInitial(fighter_gobj);
        }
    }
    else
    {
        rmxMarinaDSPAirBeginInitial(fighter_gobj);
    }
}
void rmxMarinaDSPAirBeginInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0x105, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftNessSpecialLw_InitStatusVars(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB20) = -1;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB24) = 0;
}
