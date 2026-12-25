/* SRD twin of src/remix/callee/rmxPeachUSPOpenMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 91f247de215db9ef01d3ecffbfd0d18bf7a1938e86184dcfecb5d98aa28f5eff
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachUSP.open_main_ (0x80583738), rmxPeachUSPOpenMain from src/remix/verified/peach_usp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeachUSPFloatInitial from src/remix/verified/mvp_peach_usp_float_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeachUSPFloatInitial srd_pull_rmxPeachUSPOpenMain_rmxPeachUSPFloatInitial
#endif
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <mp/mpcommon.h>
#include <sys/objtypes.h>
void rmxPeachUSPFloatInitial(GObj *fighter_gobj);
void rmxPeachUSPOpenMain(GObj *fighter_gobj)
{
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        rmxPeachUSPFloatInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxPeachUSPFloatInitial from src/remix/verified/mvp_peach_usp_float_initial.c
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxPeachUSPFloatInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0xE6, 0.0F, 1.0F, 0x20U);
    ftMainPlayAnimEventsAll(fighter_gobj);
    fp = ftGetStruct(fighter_gobj);
    *(u32 *)(RMX_AT(fp, 0x180, motion_vars.flags.flag1)) = 1U;
}
