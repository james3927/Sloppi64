/* SRD twin of src/remix/hook-parents/ftSamusSpecialNStartProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: f324fccde247ccba2b7711a6e48145459ef92846f8ad023c7855a2232ed3607e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialNStartProcUpdate -> BSR's ftSamusSpecialNStartProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftSamusSpecialNStartProcUpdate (vanilla 0x8015D3EC, ovl3, ROM 0x0D7E2C, 120 bytes).
// Vanilla body from ref/ssb-decomp-re ftsamusspecialn.c with one Remix 2.0.1 patch (fragment 0x80547A58, `j` at
// 0x8015D420). Live-in: a0 = fighter_gobj.
#include <ft/fighter.h>
#include <ft/ftchar/ftsamus/ftsamus.h>
#include "rmx.h"

#define RMX_FKIND_DSAMUS 0x22

extern void rmxDSamusSetAerialCharge(GObj *fighter_gobj);   // DSamusNSP.set_aerial_charge

void rmxHP_ftSamusSpecialNStartProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        if (fp->ga == nMPKineticsAir)
        {
            // DSamusNSP.check_aerial_charge (DSamusSpecial.asm:126): Dark Samus charges in the air unless the
            // charge is full or B was buffered
            if ((fp->fkind != RMX_FKIND_DSAMUS) || (fp->passive_vars.samus.charge_level == 7) ||
                (fp->status_vars.samus.specialn.is_release != FALSE))
            {
                ftSamusSpecialAirNEndSetStatus(fighter_gobj);
            }
            else rmxDSamusSetAerialCharge(fighter_gobj);
        }
        else if (fp->status_vars.samus.specialn.is_release != FALSE)
        {
            ftSamusSpecialNEndSetStatus(fighter_gobj);
        }
        else ftSamusSpecialNLoopSetStatus(fighter_gobj);
    }
}
