/* SRD twin of src/remix/callee/rmxDSamusNSPAirChargeInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bf40729426006230eb0abfdb5c01b666398eb5b8eb7b4e8a403e1a7e46636d86
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DSamusNSP.air_charge_interrupt_ (0x80547C54), rmxDSamusNSPAirChargeInterrupt from src/remix/verified/dsamus_nsp_air_charge_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH47_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_DSAMUS                           34  /* 0x22: Dark Samus */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH47_H_ */
void rmxDSamusNSPAirChargeInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u16 button_tap = fp->input.pl.button_tap;

    if (button_tap & (B_BUTTON | A_BUTTON))
    {
        if (fp->fkind == FTKIND_DSAMUS)
        {
            RMX_CF(0x8015DAA8, void (*)(GObj *), ftSamusSpecialAirNEndSetStatus)(fighter_gobj);
        }
        else
        {
            RMX_CF(0x80157610, void (*)(GObj *), ftKirbyCopySamusSpecialAirNEndSetStatus)(fighter_gobj);
        }
    }
    else if (button_tap & fp->input.button_mask_z)
    {
        ftSamusSpecialNDestroyChargeShot(fp);
        ftCommonFallSetStatus(fighter_gobj);
    }
}
