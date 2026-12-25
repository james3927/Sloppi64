/* SRD twin of pc/units/t9-10/rmxPokemonAnnouncerToggleAnnouncer.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 460f71cd0e1660aa9a1e59a73ba3cdd1abb47646f0a9c5e349f02e2b568ff9df
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// PokemonAnnouncer.toggle_announcer_ (0x80511104) from src/remix/verified/s7_pokemon_announcer_toggle.c
#include <sc/scene.h>
#ifdef PORT
#include <gm/gmremixtoggle.h>
#undef rmxPokemonAnnouncerToggleAnnouncer
#define rmxPokemonAnnouncerToggleAnnouncer srdAnnouncerSilent
#else
extern u32 rmxTogglesEntryAnnouncerMode[];
#endif
#include "rmx.h"
s32 rmxPokemonAnnouncerToggleAnnouncer(void)
{
    u32 *volatile entry = rmxTogglesEntryAnnouncerMode;
    u32 mode = entry[1];
    u8 gkind;

    if (mode == 2U)
    {
        return 1;
    }
    if (mode == 1U)
    {
        return 0;
    }

    gkind = gSCManagerBattleState->gkind;
    if ((gkind == 0x2DU) || (gkind == 0x2CU) || (gkind == 0xA4U))
    {
        return 0;
    }
    return 1;
}
