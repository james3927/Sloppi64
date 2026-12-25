/* SRD twin of src/remix/hook-parents/ftSamusSpecialLwSwitchStatusAir.c (written by make_twin.py).
 * source-sha256-lf: 132097e42653d33d8ce9c104bc9ea1bf07bbf061697c35775cdf61902faa1731
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialLwSwitchStatusAir -> BSR's ftSamusSpecialLwSwitchStatusAir through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftSamusSpecialLwSwitchStatusAir
// Folds DSamusDSP.ground_to_air_patch_: the air switch keeps sword trails, effects and hitboxes (status flags
// 0x2003 instead of FTSTATUS_PRESERVE_NONE), for every fighter that uses this routine.
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

void rmxHP_ftSamusSpecialLwSwitchStatusAir(GObj *fighter_gobj)
{
    mpCommonSetFighterAir(ftGetStruct(fighter_gobj));
    ftMainSetStatus(fighter_gobj, nFTSamusStatusSpecialAirLw, fighter_gobj->anim_frame, 1.0F, 0x2003);
}
