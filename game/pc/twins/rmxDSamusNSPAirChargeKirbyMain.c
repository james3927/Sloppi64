/* SRD twin of src/remix/callee/rmxDSamusNSPAirChargeKirbyMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3ef34f39c5054bd28cde83f3c4d13dafec6aafc8150a9daab5695c5483b2782a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DSamusNSP.air_charge_kirby_main (0x80547BC4), rmxDSamusNSPAirChargeKirbyMain from src/remix/verified/dsamus_nsp_air_charge_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT
#include <wp/weapon.h>
#endif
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define SAMUS_CHARGE_INT                        20 /* 0x14 */
#define SAMUS_CHARGE_MAX                        7
#define DSAMUS_COLANIM_CHARGE_FULL              6
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH47_H_ */
static void rmxDSamusNSPAirChargeMainShared(GObj *fighter_gobj, sb32 is_kirby)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 charge_int;
    s32 charge_level;

    /* Decrement charge interval counter (offset 0x0B1C) */
    charge_int = RMX_AM(RMX_FP_S32, fp, 0x0B1C, status_vars.samus.specialn.charge_int) - 1;
    RMX_AM(RMX_FP_S32, fp, 0x0B1C, status_vars.samus.specialn.charge_int) = charge_int;

    if (charge_int != 0)
    {
        return;
    }

    /* Reset charge interval counter */
    RMX_AM(RMX_FP_S32, fp, 0x0B1C, status_vars.samus.specialn.charge_int) = SAMUS_CHARGE_INT;

    /* Read character-specific charge level */
    charge_level = is_kirby ? RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.kirby.copysamus_charge_level) : RMX_AM(RMX_FP_S32, fp, 0x0ADC, passive_vars.samus.charge_level);

    if (charge_level < SAMUS_CHARGE_MAX)
    {
        charge_level++;

        if (is_kirby)
        {
            RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.kirby.copysamus_charge_level) = charge_level;
        }
        else
        {
            RMX_AM(RMX_FP_S32, fp, 0x0ADC, passive_vars.samus.charge_level) = charge_level;
        }

        if (charge_level == SAMUS_CHARGE_MAX)
        {
            /* Full charge reached: play charge effect and transition to idle/fall */
            ftParamCheckSetFighterColAnimID(fighter_gobj, DSAMUS_COLANIM_CHARGE_FULL, 0);

            if (is_kirby)
            {
                ftKirbyCopySamusSpecialNDestroyChargeShot(fp);
            }
            else
            {
                ftSamusSpecialNDestroyChargeShot(fp);
            }

            mpCommonSetFighterWaitOrFall(fighter_gobj);
        }
        else
        {
            /* Update weapon projectile charge size */
            GObj *charge_gobj = *(GObj **)RMX_AT(fp, 0x0B20, status_vars.samus.specialn.charge_gobj);

            if (charge_gobj != NULL)
            {
                WPStruct *wp = *(WPStruct **)RMX_AT(charge_gobj, 0x84, user_data.p);

                *(s32 *)RMX_AT(wp, 0x02A4, weapon_vars.charge_shot.charge_size) = charge_level;
            }
        }
    }
}
void rmxDSamusNSPAirChargeKirbyMain(GObj *fighter_gobj)
{
    rmxDSamusNSPAirChargeMainShared(fighter_gobj, TRUE);
}
