/* SRD twin of src/remix/callee/rmxCrashUSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ad85fc871adc06ecb15a72f794896e52bf2423c4951c51960bae8fc4dd57c74f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashUSP.main_ (0x805806F4), rmxCrashUSPMain from src/remix/verified/crash_usp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH55_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#define CRASH_USP_Y_SPEED                       56.0F      /* 0x42600000: Upward initial boost speed */
#ifdef PORT
#include <if/ifremixannouncer.h>
static void rmxPokemonAnnouncerBodySlamAnnouncement(void)
{
    if (ifRemixAnnouncerIsActive())
    {
        ifRemixAnnouncerPlayCall(nIFRemixAnnouncerCallBodySlam);
    }
}
#else
extern void rmxPokemonAnnouncerBodySlamAnnouncement(void);
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH55_H_ */
void rmxCrashUSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if launch impulse has been signaled by the animation */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        /* Clear launch signal flag */
        fp->motion_vars.flags.flag0 = 0;

        /* Apply upward launch velocity (56.0F) */
        fp->physics.vel_air.y = CRASH_USP_Y_SPEED;

        /* Set aerial kinetic state */
        mpCommonSetFighterAir(fp);

        /* Consume all mid-air jumps */
        fp->jumps_used = fp->attr->jumps_max;

        /* Trigger Pokemon announcer audio hook */
        rmxPokemonAnnouncerBodySlamAnnouncement();
    }
}
