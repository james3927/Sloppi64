/* SRD twin of src/remix/callee/rmxSheikNSPChargeMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f0605fc4239fdc6e299a2283afe3f4f5f75979d4478c99194564391e2f6c834e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.charge_main_ (0x80565D4C), rmxSheikNSPChargeMain from src/remix/verified/sheik_nsp_charge_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH12_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftparam.h>
#include <ft/ftmain.h>
#include <wp/weapon.h>
#include "rmx.h"
#define SHEIK_CHARGE_INT 18   /* 0x12 */
#define SHEIK_CHARGE_MAX 6
typedef struct FTSheikSpecialNStatusVars
{
    sb32 is_shoot;     /* 0x0B18: 0 = charge, 1 = shoot */
    s32 charge_int;    /* 0x0B1C: charge interval countdown timer */
    GObj *charge_gobj; /* 0x0B20: attached needle projectile GObj */
} FTSheikSpecialNStatusVars;
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH12_H_ */
void rmxSheikNSPChargeMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTSheikSpecialNStatusVars *status_vars = (FTSheikSpecialNStatusVars *)&fp->status_vars;

    status_vars->charge_int--;

    if (status_vars->charge_int == 0)
    {
        status_vars->charge_int = SHEIK_CHARGE_INT;

        if ((*(s32 *)(RMX_AT(fp, 0x0AE0, passive_vars.samus.charge_recoil))) /* header samus.charge_level is 0x0ADC; asm uses 0x0AE0 */ < SHEIK_CHARGE_MAX)
        {
            (*(s32 *)(RMX_AT(fp, 0x0AE0, passive_vars.samus.charge_recoil))) /* header samus.charge_level is 0x0ADC; asm uses 0x0AE0 */++;

            if ((*(s32 *)(RMX_AT(fp, 0x0AE0, passive_vars.samus.charge_recoil))) /* header samus.charge_level is 0x0ADC; asm uses 0x0AE0 */ == SHEIK_CHARGE_MAX)
            {
                ftParamCheckSetFighterColAnimID(fighter_gobj, 0x6D, 0); /* asm 0x80565d90: li a1,0x6d */
                mpCommonSetFighterWaitOrFall(fighter_gobj);
            }
            else if (status_vars->charge_gobj != NULL)
            {
                WPStruct *wp = wpGetStruct(status_vars->charge_gobj);

                wp->weapon_vars.charge_shot.charge_size = (*(s32 *)(RMX_AT(fp, 0x0AE0, passive_vars.samus.charge_recoil))) /* header samus.charge_level is 0x0ADC; asm uses 0x0AE0 */;
            }
        }
    }
}
