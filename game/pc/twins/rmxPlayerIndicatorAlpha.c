/* SRD twin of pc/callee/rmxPlayerIndicatorAlpha.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2f6fb84e51948943ca61c014c7a3c48677de5dd66a5443cdc54634fff4daaa77
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
/* CharEnvColor.update_player_indicator_alpha_ (0x80509014), extracted
 * from ifCommonPlayerTagProcDisplay after the in-bounds test. */
#include <ft/fighter.h>
#ifndef PORT
extern u32 rmxCharEnvColorOverrideTable[];   // CharEnvColor.override_table
extern u32 rmxCharEnvColorMovesetTable[];    // CharEnvColor.moveset_table
#define RMX_INDICATOR_ALPHA(entry) ((u8 *)(entry))[3]
#else
#include <ft/ftremix/ftremixenvcolor.h>
/* Host colours are numeric RGBA words, so byte 3 is the low byte. */
#define RMX_INDICATOR_ALPHA(entry) ((u8)(*(entry) & 0xFFU))
#endif
#include "rmx.h"

void rmxPlayerIndicatorAlpha(SObj *sobj, s32 player)
{
#ifdef PORT
    u32 rgba = ftRemixEnvColorGetOverrideValue(player);
    u32 *env_entry = &rgba;
#else
    u32 *env_entry = &rmxCharEnvColorOverrideTable[player];
#endif
    u8 alpha = 0xFF;

    if (*env_entry != 0)
    {
        alpha = RMX_INDICATOR_ALPHA(env_entry);
    }
    else
    {
#ifdef PORT
        /* Once the override is absent the host getter selects the moveset colour. */
        rgba = ftRemixEnvColorGetOverride(player);
#else
        env_entry = &rmxCharEnvColorMovesetTable[player];
#endif
        if (*env_entry != 0)
        {
            alpha = RMX_INDICATOR_ALPHA(env_entry);
        }
    }
#ifdef PORT
    sobj->sprite.alpha = alpha;
#else
    *(u8 *)(RMX_AT(sobj, 0x2B, sprite.alpha)) = alpha;
#endif
}
