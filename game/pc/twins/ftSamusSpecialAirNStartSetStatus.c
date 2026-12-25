/* SRD twin of src/remix/hook-parents/ftSamusSpecialAirNStartSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 65eeb47533b9250f8b090c27824f54271cac16a003e783179e1692b101921076
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialAirNStartSetStatus -> BSR's ftSamusSpecialAirNStartSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftSamusSpecialAirNStartSetStatus (vanilla 0x8015DBDC, ovl3, ROM 0x0D861C, 100 bytes).
// Vanilla body from ref/ssb-decomp-re ftsamusspecialn.c with one Remix 2.0.1 patch (fragment 0x805479B0, `j` at
// 0x8015DC20). Live-in: t8 = fp, set by the parent.
#include <ft/fighter.h>
#include <ft/ftchar/ftsamus/ftsamus.h>
#include "rmx.h"

#define RMX_FKIND_DSAMUS 0x22

extern f32 ftSamusSpecialNStartGetAnimSpeed(FTStruct *fp);
extern void ftSamusSpecialNStartInitStatusVars(FTStruct *fp);

void rmxHP_ftSamusSpecialAirNStartSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftMainSetStatus(fighter_gobj, nFTSamusStatusSpecialAirNStart, 0.0F, ftSamusSpecialNStartGetAnimSpeed(fp), FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftSamusSpecialNStartInitStatusVars(fp);

    // DSamusNSP.initial_variable_override (DSamusSpecial.asm:25): Dark Samus shoots at once only at full charge
    if ((fp->fkind != RMX_FKIND_DSAMUS) || (fp->passive_vars.samus.charge_level == 7))
    {
        fp->status_vars.samus.specialn.is_release = TRUE;
    }
    else fp->status_vars.samus.specialn.is_release = FALSE;
}
