/* SRD twin of src/remix/hook-parents/ftParamSetHealDamage.c (written by make_twin.py).
 * source-sha256-lf: ca01c1e9fadd26b33612635c3cc55556d364d29eacfb470afad97a0c4250e3ea
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamSetHealDamage -> BSR's ftParamSetHealDamage through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamSetHealDamage (0x800ea3d4). Folds PokemonAnnouncer.recovery_announcement_ (j 0x800EA3D8).
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

extern sb32 ftParamCheckSetFighterColAnimID(GObj *fighter_gobj, s32 colanim_id, s32 length);

extern s32 rmxAnnouncerToggle(void);             // PokemonAnnouncer.toggle_announcer_
extern u64 rmxAnnouncerMain(s32, s32, u32 *);    // PokemonAnnouncer.announcer_main_
extern u32 rmxRecoveryCall;                      // PokemonAnnouncer.recovery_call

// 0x800EA3D4
void rmxHP_ftParamSetHealDamage(FTStruct *fp, s32 heal)
{
    union { u64 both; struct { u32 v0; u32 v1; } reg; } call;

    // PokemonAnnouncer.recovery_announcement_: announcer_main_ returns v0 (nonzero: no sound) and the sound id in v1
    if (rmxAnnouncerToggle() == 0)
    {
        call.both = RMX_HEAL_CALL(rmxAnnouncerMain, 3, 1, &rmxRecoveryCall);

        if (call.reg.v0 == 0)
        {
            func_800269C0_275C0(call.reg.v1);
        }
    }
    fp->damage_heal += heal;

    ftParamCheckSetFighterColAnimID(fp->fighter_gobj, nGMColAnimFighterHeal, 0);
}
