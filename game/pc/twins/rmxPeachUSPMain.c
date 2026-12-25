/* SRD twin of src/remix/callee/rmxPeachUSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 75099a5e712bfd4fe426a79db9131eecdbd405c5823446836f0ae765d1361b1b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachUSP.main_ (0x80583700), rmxPeachUSPMain from src/remix/verified/peach_usp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeachUSPOpenInitial from src/remix/verified/peach_usp_fall_interrupt.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeachUSPOpenInitial srd_pull_rmxPeachUSPMain_rmxPeachUSPOpenInitial
#endif
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <mp/mpcommon.h>
#include <sys/objtypes.h>
void rmxPeachUSPOpenInitial(GObj *fighter_gobj);
void rmxPeachUSPMain(GObj *fighter_gobj)
{
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        rmxPeachUSPOpenInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxPeachUSPOpenInitial from src/remix/verified/peach_usp_fall_interrupt.c
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftmario/ftmariofunctions.h>
#include <ft/ftchar/ftdonkey/ftdonkeyfunctions.h>
#include <it/itmanager.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define PEACH_ACTION_USP_OPEN                   229 /* 0x00E5: Peach USP Open */
void rmxPeachUSPOpenInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    /* Transition action to USPOpen with flags = 0x0020 (keep special model parts) */
    ftMainSetStatus(fighter_gobj, PEACH_ACTION_USP_OPEN, 0.0F, 1.0F, FTSTATUS_PRESERVE_MODELPART);

    /* Play initial animation events */
    ftMainPlayAnimEventsAll(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);

    /* Set temp variable 2 (motion_vars.flags.flag1) to 1 */
    fp->motion_vars.flags.flag1 = 1;

    /* Disable fast fall flag */
    fp->is_fastfall = FALSE;

    /* Reset vertical velocity */
    fp->physics.vel_air.y = 0.0F;
}
