/* SRD twin of src/remix/hook-parents/ftSamusSpecialNEndProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: b9c8a2118634edd570d87b2166d2a0e4b5832c6a9961140e704d0737d761da60
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialNEndProcUpdate -> BSR's ftSamusSpecialNEndProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftSamusSpecialNEndProcUpdate (vanilla 0x8015D7AC, ovl3, ROM 0x0D81EC, 444 bytes).
// Vanilla body from ref/ssb-decomp-re ftsamusspecialn.c with one Remix 2.0.1 patch (fragment 0x8055A098, `j` at
// 0x8015D878, the aerial recoil). Live-in: s0 = fp, t0 = fp->lr, t8 = charge_level, all set by the parent.
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <ft/ftchar/ftsamus/ftsamus.h>
#include "rmx.h"

#define RMX_FKIND_MTWO          0x39
#define RMX_MTWO_RECOIL_PER_LV  5.0F    // MewtwoNSP SHOOT_X_SPEED (lui 0x40A0)
#define RMX_MTWO_RECOIL_SUB     -5.0F   // `lui at, 0xC0A0`, vanilla -10.0F

void rmxHP_ftSamusSpecialNEndProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f pos;
    WPStruct *wp;
    f32 charge_recoil_x;
    f32 charge_recoil_y;

    if (fp->motion_vars.flags.flag0 != FALSE)
    {
        fp->motion_vars.flags.flag0 = FALSE;

        ftSamusSpecialNGetChargeShotPosition(fp, &pos);

        if (fp->status_vars.samus.specialn.charge_gobj != NULL)
        {
            wp = wpGetStruct(fp->status_vars.samus.specialn.charge_gobj);

            ftParamStopLoopSFX(fp);

            DObjGetStruct(fp->status_vars.samus.specialn.charge_gobj)->translate.vec.f = pos;

            wp->weapon_vars.charge_shot.is_full_charge = TRUE;
            wp->weapon_vars.charge_shot.charge_size = fp->passive_vars.samus.charge_level;

            mpCommonRunWeaponCollisionDefault(fp->status_vars.samus.specialn.charge_gobj, fp->coll_data.p_translate, &fp->coll_data);

            wp->weapon_vars.charge_shot.owner_gobj = NULL;
            fp->status_vars.samus.specialn.charge_gobj = NULL;
        }
        else wpSamusChargeShotMakeWeapon(fighter_gobj, &pos, fp->passive_vars.samus.charge_level, TRUE);

        if (fp->ga == nMPKineticsAir)
        {
            charge_recoil_x = (fp->passive_vars.samus.charge_level + 1);

            // MewtwoNSP.shoot_velocity_patch_ (MewtwoSpecial.asm:1108): Mewtwo's recoil grows with the charge level
            if (fp->fkind == RMX_FKIND_MTWO)
            {
                // the asm adds 5.0F * charge_level; charge_recoil_x is charge_level + 1 (exact for these small integers),
                // and converting charge_level a second time grows the stack frame past vanilla's 0x40
                fp->physics.vel_air.x = ((FTSAMUS_CHARGE_RECOIL_MUL * charge_recoil_x) + (FTSAMUS_CHARGE_RECOIL_BASE + (RMX_MTWO_RECOIL_PER_LV * charge_recoil_x - RMX_MTWO_RECOIL_PER_LV))) * -fp->lr;
                charge_recoil_y = charge_recoil_x + FTSAMUS_CHARGE_RECOIL_ADD + (fp->passive_vars.samus.charge_recoil * RMX_MTWO_RECOIL_SUB);
            }
            else
            {
                fp->physics.vel_air.x = ((FTSAMUS_CHARGE_RECOIL_MUL * charge_recoil_x) + FTSAMUS_CHARGE_RECOIL_BASE) * -fp->lr;
                charge_recoil_y = charge_recoil_x + FTSAMUS_CHARGE_RECOIL_ADD + (fp->passive_vars.samus.charge_recoil * -FTSAMUS_CHARGE_RECOIL_BASE);
            }

            if (fp->physics.vel_air.y < charge_recoil_y)
            {
                fp->physics.vel_air.y = charge_recoil_y;
            }
            fp->passive_vars.samus.charge_recoil++;
        }
        else fp->physics.vel_ground.x = -((FTSAMUS_CHARGE_RECOIL_MUL * (fp->passive_vars.samus.charge_level + 1)) + FTSAMUS_CHARGE_RECOIL_BASE);

        fp->passive_vars.samus.charge_level = 0;

        fp->proc_damage = NULL;
    }
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
