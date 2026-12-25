/* SRD twin of src/remix/hook-parents/ftCommonDamageCommonProcLagUpdate.c (written by make_twin.py).
 * source-sha256-lf: c5518ada3a607a410e6b683296859eed1dbe34663a20f4b597bade26f19e315c
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDamageCommonProcLagUpdate -> BSR's ftCommonDamageCommonProcLagUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonDamageCommonProcLagUpdate (ft/ftcommon/ftcommondamage.c, ovl3 vram 0x80140878, rom 0x0BB2B8, 188 bytes).
// Patch: site 0x801408DC -> j 0x80514EFC (DI.di_modifiers.apply_di_modifiers), delay slot 0x801408E0 nop.
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern u32 rmxEntryDiModifiers[];

void rmxHP_ftCommonDamageCommonProcLagUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->hitlag_tics != 0)
    {
        if ((SQUARE(fp->input.pl.stick_range.x) + SQUARE(fp->input.pl.stick_range.y)) >= SQUARE(FTCOMMON_DAMAGE_SMASH_DI_RANGE_MIN))
        {
            if ((fp->tap_stick_x < FTCOMMON_DAMAGE_SMASH_DI_BUFFER_TICS_MAX) || (fp->tap_stick_y < FTCOMMON_DAMAGE_SMASH_DI_BUFFER_TICS_MAX))
            {
                Vec3f *translate = &DObjGetStruct(fighter_gobj)->translate.vec.f;
                f32 mul = FTCOMMON_DAMAGE_SMASH_DI_RANGE_MUL;
                u8 gtype = gSCManagerBattleState->game_type;

                if (gtype != 2 && gtype != 5)
                {
                    u32 * volatile base = rmxEntryDiModifiers;
                    u32 mode = base[1];
                    if (mode == 1)
                    {
                        mul = 1.5F;
                    }
                    else if (mode == 2)
                    {
                        union { u32 u; f32 f; } uval;
                        uval.u = 0x3F190000;
                        mul = uval.f;
                    }
                }

                translate->x += fp->input.pl.stick_range.x * mul;
                translate->y += fp->input.pl.stick_range.y * mul;

                fp->tap_stick_x = fp->tap_stick_y = FTINPUT_STICKBUFFER_TICS_MAX;
            }
        }
    }
}
