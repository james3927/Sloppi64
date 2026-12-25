/* The native hooks own the attacker parry latch and the shield-hitlag
 * registry. They run after the base lag is stored, in host order. */
#ifdef PORT
#include <ft/ftremix/ftremixhooks.h>
#include <ft/ftremix/ftremixreflect.h>
#include <ft/ftremix/ftremixswordtrail.h>
#include <ft/ftremix/ftremixtestlog.h>
#include <sc/sc1pmode/sc1premix1p.h>
#include <fighter_registry.h>

static inline void srdParamsHitlag(GObj *fighter_gobj, FTStruct *fp, u32 lag)
{
    fp->hitlag_tics = lag;
    ftRemixParryAddAttackerHitlag(fp);
    if (port_fighter_shield_hitlag_skip((int)fp->fkind, fighter_gobj, (int)fp->status_id))
        fp->hitlag_tics = 0;
}

#define RMX_FPR_RECORD() ftRemixSwordTrailRecord(fp)
#define RMX_FPR_AMMO() is_knockback_paused = FALSE; ftRemixTestLogAmmo(fp)
#define RMX_FPR_PASSIVE() ftRemixSizePassiveArmor(fp, fp->knockback_resist_passive)
#define RMX_FPR_RESIST() ftRemixStaminaKnockbackAfterArmor(fp, knockback, knockback_resist)
#define RMX_FPR_DAMAGE() ftParamUpdateDamage(fp, fp->damage_queue); ftRemixTestLogHit(fp)
#define RMX_FPR_BOSS() sc1PRemix1PIsFinalBoss(fp->fkind, fp->team)
#define RMX_FPR_PERFECT() ftRemixPerfectShieldHandlesGuardSetOff(fighter_gobj)
#define RMX_FPR_REFLECT() if (ftRemixReflectIsCustom(fp)) { ftRemixReflectRunCustom(fighter_gobj); } else switch (fp->special_coll->kind)
#define RMX_FPR_HITLAG() srdParamsHitlag(fighter_gobj, fp, lag)
#define RMX_FPR_CUSTOM() (trail_id != FALSE) && (trail_id != TRUE)
#define RMX_FPR_LINK() ftRemixLinkSharedHasSwordTrail(fp)
#define RMX_FPR_AXIS() parts->mtx_translate[2]
#else /* IDO */
#define RMX_FPR_AMMO() is_knockback_paused = FALSE
#define RMX_FPR_PASSIVE() fp->knockback_resist_passive
#define RMX_FPR_RESIST() knockback - knockback_resist
#define RMX_FPR_DAMAGE() ftParamUpdateDamage(fp, fp->damage_queue)
#define RMX_FPR_BOSS() (rmxSinglePlayerModeFlag == RMX_SP_MODE_REMIX_1P) && (fp->fkind == RMX_FTKIND_GBOWSER) && (fp->team == RMX_TEAM_1P_CPU)
#define RMX_FPR_PERFECT() (rmxToggleEntryPerfectShield[1] != 0) && (fp->status_id == RMX_STATUS_SHIELDON)
#define RMX_FPR_CRASH_HAT() ((s8*)fp)[0x980]
#define RMX_FPR_REFLECT() switch (fp->special_coll->kind)
#define RMX_FPR_HITLAG() fp->hitlag_tics = lag
#define RMX_FPR_CUSTOM() (trail_id >= 2) && (trail_id < RMX_SWORD_TRAIL_END)
#define RMX_FPR_LINK() (fp->fkind == nFTKindLink) || (fp->fkind == RMX_FTKIND_YLINK) || (fp->fkind == RMX_FTKIND_ELINK) || (fp->fkind == RMX_FTKIND_JLINK)
#define RMX_FPR_AXIS() (f32*)((u8*)parts + row)
#endif
