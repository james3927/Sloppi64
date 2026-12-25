/* SRD twin of pc/units/rmxLankyDSPLandingMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 956f403277f81f615c62960335825d2e71f2b383ceca1d6327a38fb08c0e7f5e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyDSP.landing_main_ (0x8058A4F4), rmxLankyDSPLandingMain from src/remix/verified/marina_lanky_anim_end_main.c.
// Verified module SHA-256 (LF) 7111723fb11bce5b6f3ff8fcaa67f48cf93956ac32b2ed4858e1c1b8f5292f31
#include <ft/fighter.h>
#include "rmx.h"
void rmxLankyDSPWaitInitial(GObj *fighter_gobj);
void rmxLankyDSPLandingMain(GObj *fighter_gobj)
{
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        rmxLankyDSPWaitInitial(fighter_gobj);
    }
}
