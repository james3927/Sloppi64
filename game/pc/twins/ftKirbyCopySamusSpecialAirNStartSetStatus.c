/* SRD twin of src/remix/hook-parents/ftKirbyCopySamusSpecialAirNStartSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 874f9ce889a0ca970ce9b2c668b210550311f4d3ceb960e7dc0b2e6e701d150e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftKirbyCopySamusSpecialAirNStartSetStatus -> BSR's ftKirbyCopySamusSpecialAirNStartSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftKirbyCopySamusSpecialAirNStartSetStatus (vanilla 0x80157744, ovl3, ROM 0x0D2184, 92 bytes).
// Vanilla body from ref/ssb-decomp-re ftkirbycopysamusspecialn.c with one Remix 2.0.1 patch folded in:
//   0x80157788  DSamusNSP.initial_variable_override_kirby (src/DSamus/DSamusSpecial.asm:51, fragment 0x805479E4, 52 bytes),
//               `j` replacing `addiu t7, 1; sw t7, 0xB18(t8)`: with the Dark Samus hat (Kirby's copy id at
//               FTStruct + 0x980 == 0x13) the "shoot at once" word is set only when the ammo word at +0xAE0 == 7;
//               every other hat keeps the vanilla 1. Live-in: t8 = fp (the vanilla `lw t8, 0x24(sp)`).
#include <ft/fighter.h>
#include <ft/ftchar/ftkirby/ftkirby.h>
#include "rmx.h"

#define RMX_HAT_DSAMUS 0x13

void rmxHP_ftKirbyCopySamusSpecialAirNStartSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftMainSetStatus(fighter_gobj, nFTKirbyStatusCopySamusSpecialAirNStart, 0.0F, ftKirbyCopySamusSpecialNStartGetAnimSpeed(fp), FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftKirbyCopySamusSpecialNInitStatusVars(fp);

    // DSamusNSP.initial_variable_override_kirby
    if ((*(s8*)(RMX_AT(fp, 0x980, modelpart_status[2].modelpart_id_base)) != RMX_HAT_DSAMUS) || (*(s32*)(RMX_AT(fp, 0xAE0, passive_vars.samus.charge_recoil)) == 7))
    {
        fp->status_vars.kirby.copysamus_specialn.is_release = TRUE;
    }
    else fp->status_vars.kirby.copysamus_specialn.is_release = FALSE;
}
