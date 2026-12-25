/* SRD twin of src/remix/hook-parents/ftCommonJumpAerialProcInterrupt.c (written by make_twin.py).
 * source-sha256-lf: 934dea1f7ad27cfd4bc37182169bcd6fcba2845f9ce8f8e21d2937d0db2312c4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonJumpAerialProcInterrupt -> BSR's ftCommonJumpAerialProcInterrupt through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include "rmx.h"

extern void rmxPeachFloatInitial(GObj *fighter_gobj);

void rmxHP_ftCommonJumpAerialProcInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp;

    if ((ftCommonSpecialAirCheckInterruptCommon(fighter_gobj) == FALSE) &&
        (ftCommonAttackAirCheckInterruptCommon(fighter_gobj) == FALSE))
    {
        fp = ftGetStruct(fighter_gobj);

        /* Hook: PeachFloat.check_float_ @ 0x8013fb54 */
        if (((fp->fkind == 0x5F) || (fp->fkind == 0x49)) &&
            (*(u32 *)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado)) == 0) &&
            ((fp->input.pl.button_hold & 0xF) != 0))
        {
            if (fp->input.pl.stick_range.y < -39)
            {
                *(u32 *)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado)) = 0x96;
                { volatile sb32 ret = 1; rmxPeachFloatInitial(fighter_gobj); (void)ret; }
                return;
            }
            else if (((u32)fp->jumps_used == fp->attr->jumps_max) ||
                     ((fp->input.pl.button_tap & 0xF) == 0))
            {
                if (fp->physics.vel_air.y <= 0.0F)
                {
                    if (((fp->status_id != 0x18) && (fp->status_id != 0x19)) ||
                        (*(f32 *)(RMX_AT(fighter_gobj, 0x78, anim_frame)) > 20.0F))
                    {
                        *(u32 *)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado)) = 0x96;
                        { volatile sb32 ret = 1; rmxPeachFloatInitial(fighter_gobj); (void)ret; }
                        return;
                    }
                }
            }
        }

        ftCommonJumpAerialCheckInterruptCommon(fighter_gobj);
    }
}
