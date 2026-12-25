/* SRD twin of src/remix/hook-parents/ftYoshiSpecialHiSwitchStatusAir.c (written by make_twin.py).
 * source-sha256-lf: 2053f0310184e8684b942de999a799cf34b2120f192aaa501f8acebbf65d72bc
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftYoshiSpecialHiSwitchStatusAir -> BSR's ftYoshiSpecialHiSwitchStatusAir through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftYoshiSpecialHiSwitchStatusAir (vanilla 0x8015EC54, ovl3, ROM 0x0D9694, 88 bytes).
// Vanilla body from ref/ssb-decomp-re ftyoshispecialhi.c with one Remix 2.0.1 patch (fragment 0x8054E70C, `j` at
// 0x8015EC64). Live-in: a0 = fp, set by the parent.
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FKIND_BOWSER   0x34
#define RMX_FKIND_GBOWSER  0x35

void rmxHP_ftYoshiSpecialHiSwitchStatusAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    // BowserUSP.ledge_grab_patch_ (BowserSpecial.asm:1061): Bowser and Giga Bowser set motion flag 1
    if ((fp->fkind == RMX_FKIND_GBOWSER) || (fp->fkind == RMX_FKIND_BOWSER))
    {
        fp->motion_vars.flags.flag1 = 1;
    }
    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, nFTYoshiStatusSpecialAirHi, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_EFFECT);

    fp->proc_damage = ftYoshiSpecialHiProcDamage;

    ftPhysicsClampAirVelXMax(fp);
}
