/* SRD twin of src/remix/callee/rmxMarinaDSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 06108e1e7acfbbc7aca428434d6a51cde82f72990d27c647de9af803655cff5b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaDSP.ground_initial_ (0x80569510), rmxMarinaDSPGroundInitial from src/remix/verified/bulk082_marinadsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarinaDSPGroundStowInitial from src/remix/verified/b2_71_marinadsp_ground_stow_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaDSPGroundStowInitial srd_pull_rmxMarinaDSPGroundInitial_rmxMarinaDSPGroundStowInitial
#define rmxMarinaDSPGroundBeginInitial srd_pull_rmxMarinaDSPGroundInitial_rmxMarinaDSPGroundBeginInitial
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
void rmxMarinaDSPGroundStowInitial(GObj *gobj);
extern void rmxMarinaDSPGroundBeginInitial(GObj *fighter_gobj);
extern void ftNessSpecialLw_InitStatusVars(GObj *fighter_gobj);
void rmxMarinaDSPGroundInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (*(GObj **)RMX_AT(fp, 0x84C, item_gobj) != 0)
    {
        if (RMX_AM(RMX_FP_S32, fp, 0xADC, passive_vars.mario.is_expend_tornado) != 4)
        {
            rmxMarinaDSPGroundStowInitial(fighter_gobj);
        }
    }
    else
    {
        rmxMarinaDSPGroundBeginInitial(fighter_gobj);
    }
}
void rmxMarinaDSPGroundBeginInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0xFE, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftNessSpecialLw_InitStatusVars(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB20) = -1;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB24) = 0;
}

// ---- pulled in: rmxMarinaDSPGroundStowInitial from src/remix/verified/b2_71_marinadsp_ground_stow_initial.c
void rmxMarinaDSPGroundStowInitial(GObj *gobj)
{
    volatile s32 pad[4]; /* frame image: the asm's frame is 0x30 */

    (void)pad[0];
    ftMainSetStatus(gobj, 0x104, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
}
