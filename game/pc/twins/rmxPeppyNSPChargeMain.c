/* SRD twin of src/remix/callee/rmxPeppyNSPChargeMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 086ea3d6b6a8b5e74ae03c62c173013e4acc66b264c5fa15adb537512df97725
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PeppyNSP.charge_main_ (0x80574114), rmxPeppyNSPChargeMain from src/remix/verified/peppy_nsp_charge_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH19_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <ft/ftparam.h>
#include <wp/weapon.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32*)((u8*)(fp) + (off)))
#define PEPPY_NSP_MAX_CHARGES        5
#define PEPPY_NSP_CHARGE_TICS        18
#define PEPPY_NSP_COLANIM_ID         0x6D
extern void mpCommonSetFighterWaitOrFall(GObj *fighter_gobj);
extern sb32 ftParamCheckSetFighterColAnimID(GObj *fighter_gobj, s32 colanim_id, s32 length);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH19_H_ */
void rmxPeppyNSPChargeMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;
        RMX_FWM(RMX_FP_S32, s32, fp, 0x0B1C) = PEPPY_NSP_CHARGE_TICS;

        if (RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) < PEPPY_NSP_MAX_CHARGES)
        {
            RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) = RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) + 1;

            if (RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) == PEPPY_NSP_MAX_CHARGES)
            {
                ftParamCheckSetFighterColAnimID(fighter_gobj, PEPPY_NSP_COLANIM_ID, 0);
                mpCommonSetFighterWaitOrFall(fighter_gobj);
            }
            else
            {
                GObj *weapon_gobj = *(GObj **)RMX_SX(fp, 0x0B20, status_vars, 0x8);

                if (weapon_gobj != NULL)
                {
                    WPStruct *wp = wpGetStruct(weapon_gobj);

                    RMX_AM(RMX_FP_S32, wp, 0x02A4, weapon_vars.charge_shot.charge_size) = RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil);
                }
            }
        }
    }
}
