/* SRD twin of src/remix/hook-parents/ftCommonGuardSetOffSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 8f2a7781bc1da1b89ba488f4797349945197116aee344e0e50360b269649dc2f
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonGuardSetOffSetStatus -> BSR's ftCommonGuardSetOffSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonGuardSetOffSetStatus (0x80149108). Folds Japan.japanese_shieldstun_ (site 0x80149138, fragment 0x804E7C50).
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern s32 rmxToggleShieldStun;          // 0x80462530, the toggle value
extern s32 rmxToggleEntryShieldStun[];  // Toggles.entry_shieldstun; [1] = value

// 0x80149108
void rmxHP_ftCommonGuardSetOffSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 mul;
    f32 add;
    s32 shield_damage;
    u8 game_type;
    s32 toggle;

    ftMainSetStatus(fighter_gobj, nFTCommonStatusGuardSetOff, 0.0F, 1.0F, (FTSTATUS_PRESERVE_MODELPART | FTSTATUS_PRESERVE_HITSTATUS | FTSTATUS_PRESERVE_EFFECT));

    // Japan.japanese_shieldstun_: outside 1P (game types 2 and 5) the shield stun toggle picks the formula
    mul = FTCOMMON_GUARD_SETOFF_MUL;
    shield_damage = fp->shield_damage;
    add = FTCOMMON_GUARD_SETOFF_ADD;
    game_type = gSCManagerBattleState->game_type;

    if ((game_type != 2) && (game_type != 5) && (rmxToggleShieldStun != 0))
    {
        toggle = rmxToggleEntryShieldStun[1];

        if (toggle == 1)
        {
            mul = 1.75F;
            add = 3.0F;
        }
        else if (toggle == 2)
        {
            mul = 0.451171875F;
            add = 1.9921875F;
        }
        else if (toggle == 3)
        {
            mul = 0.345703125F;
            add = 0.0F;
        }
        else if (toggle == 4)
        {
            mul = 0.7265625F;
            add = 2.0F;
        }
    }
    fp->status_vars.common.guard.setoff_frames = (shield_damage * mul) + add;

    fp->physics.vel_ground.x = ((fp->lr == fp->shield_lr) ? -1 : +1) * (fp->status_vars.common.guard.setoff_frames * FTCOMMON_GUARD_VEL_MUL);

    if (fp->status_vars.common.guard.effect_gobj != NULL)
    {
        EFStruct *ep = efGetStruct(fp->status_vars.common.guard.effect_gobj);

        ep->effect_vars.shield.is_damage_shield = TRUE;
    }
    fp->is_shield = TRUE;

    fp->status_vars.common.guard.is_setoff = TRUE;
}
