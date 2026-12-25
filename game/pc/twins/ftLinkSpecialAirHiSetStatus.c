/* SRD twin of src/remix/hook-parents/ftLinkSpecialAirHiSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 2d6dba33ba5e2bab4ad1a4fd653da55dcf528393d9a61e60854bec7b0a797540
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftLinkSpecialAirHiSetStatus -> BSR's ftLinkSpecialAirHiSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftLinkSpecialAirHiSetStatus (vanilla 0x80164348, ovl3, ROM 0x0DED88, 136 bytes).
// Folded Remix 2.0.1 patch:
//   0x80164388  LinkShared.up_special_velocity_ (src/linkshared.asm:676, fragment 0x8053B0C4, 92 B):
//               sets aerial up-special Y velocity by character (YLINK 52, JLINK 71, ELINK 72, else vanilla 69).
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

extern void ftLinkSpecialHiProcStatus(GObj *fighter_gobj);
extern void ftLinkSpecialHiProcDamage(GObj *fighter_gobj);
extern void ftLinkSpecialHiProcEffect(GObj *fighter_gobj);

void rmxHP_ftLinkSpecialAirHiSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    fp->proc_status = ftLinkSpecialHiProcStatus;

    ftMainSetStatus(fighter_gobj, nFTLinkStatusSpecialAirHi, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);

    if (fp->fkind == 0x1F)
    {
        fp->physics.vel_air.y = 52.0F;
    }
    else if (fp->fkind == 0x27)
    {
        fp->physics.vel_air.y = 71.0F;
    }
    else if (fp->fkind == 0x23)
    {
        fp->physics.vel_air.y = 72.0F;
    }
    else
    {
        fp->physics.vel_air.y = FTLINK_SPINATTACK_AIR_VEL_Y;
    }

    fp->jumps_used = fp->attr->jumps_max;

    fp->proc_damage = ftLinkSpecialHiProcDamage;
    fp->proc_passive = ftLinkSpecialHiProcEffect;
}
