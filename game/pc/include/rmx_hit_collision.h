/* GFX destinations are 32-bit comparison words. Player and hitbox
 * addresses use the native arrays, including the wider host pointers. */
#ifdef PORT
#include "hooks/Events.h"
#include <gr/grremix/grremixbowserbombs.h>
#include <lb/lbremixgfx.h>
#include "../bind/homes.h"

/* The corresponding BSR effect names use Randgc for the GC random draw. */
#define efManagerDamageSpawnOrbsRandomMakeEffect efManagerDamageSpawnOrbsRandgcMakeEffect
#define efManagerDamageSpawnSparksRandomMakeEffect efManagerDamageSpawnSparksRandgcMakeEffect
#define efManagerDamageSpawnMDustRandomMakeEffect efManagerDamageSpawnMDustRandgcMakeEffect

/* A collision owned by another object has no direction slot. */
static inline u32 srdCollisionHitIndex(FTStruct *attacker, FTAttackColl *hit)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(attacker->attack_colls); i++)
    {
        if (hit == &attacker->attack_colls[i]) break;
    }
    return i;
}

/* Preserve the providers' void * prototypes across translation units. */
extern void *srd_home_rmxRageAttackerDamagePercent(void);
static inline s32 *srd_view_rmxRageAttackerDamagePercent(void)
{
    return (s32 *)srd_home_rmxRageAttackerDamagePercent();
}
#undef rmxRageAttackerDamagePercent
#define rmxRageAttackerDamagePercent (*srd_view_rmxRageAttackerDamagePercent())

extern void *srd_home_rmxToggleEntryRage(void);
static inline u32 (*srd_view_rmxToggleEntryRage(void))[]
{
    return (u32 (*)[])srd_home_rmxToggleEntryRage();
}
#undef rmxToggleEntryRage
#define rmxToggleEntryRage (*srd_view_rmxToggleEntryRage())

extern void *srd_home_rmxSizeWeightMultiplier(void);
static inline f32 *srd_view_rmxSizeWeightMultiplier(void)
{
    return (f32 *)srd_home_rmxSizeWeightMultiplier();
}
#undef rmxSizeWeightMultiplier
#define rmxSizeWeightMultiplier (*srd_view_rmxSizeWeightMultiplier())

extern void *srd_home_rmxDamageOnHitGfxTable(void);
static inline u32 (*srd_view_rmxDamageOnHitGfxTable(void))[]
{
    return (u32 (*)[])srd_home_rmxDamageOnHitGfxTable();
}
#undef rmxDamageOnHitGfxTable
#define rmxDamageOnHitGfxTable (*srd_view_rmxDamageOnHitGfxTable())

extern void *srd_home_rmxCommandHitboxDirTable(void);
static inline u32 * (*srd_view_rmxCommandHitboxDirTable(void))[]
{
    return (u32 * (*)[])srd_home_rmxCommandHitboxDirTable();
}
#undef rmxCommandHitboxDirTable
#define rmxCommandHitboxDirTable (*srd_view_rmxCommandHitboxDirTable())

#define RMX_HC_TRACK_DECL()
#define RMX_HC_TRACK() grRemixBowserBombsTrackHitObject(this_fp->player, sFTMainHitLogs[0].attacker_gobj)
#define RMX_HC_SHADOW_DECL() enum { rmxDamageCreateShadowGfx = 0x8050A13CU }
#define RMX_HC_SLASH_DECL() enum { rmxDamageCreateSlashGfx = 0x8050A134U }
#define RMX_HC_GFX_DECL()
#define RMX_HC_SHADOW() lbRemixGfxSetNextEffect(RMX_GFX_SHADOW_CROSS)
#define RMX_HC_INDEX() srdCollisionHitIndex(attacker_fp, ft_attack_coll)
#define RMX_HC_DIRECTION() ((unsigned)attacker_fp->player < GMCOMMON_PLAYERS_MAX && hitbox_id < ARRAY_COUNT(attacker_fp->attack_colls) ? rmxCommandHitboxDirTable[attacker_fp->player][hitbox_id] : 0)
#define RMX_HC_EVENT() do { CALL_EVENT(FighterDamageDirectionApplyEvent, this_fp, attacker_fp, ft_attack_coll); this_fp->damage_player_num = hitlog->attacker_player_num; ftParamUpdate1PGameDamageStats(this_fp, hitlog->attacker_player, hitlog->attacker_object_class, attacker_fp->fkind, attacker_fp->stat_flags.halfword & ~0x400, attacker_fp->stat_count); } while (0)
#else
#define RMX_HC_TRACK_DECL() extern GObj *rmxHazardsObjectHitByTable[]
#define RMX_HC_TRACK() rmxHazardsObjectHitByTable[this_fp->player] = sFTMainHitLogs[0].attacker_gobj
#define RMX_HC_SHADOW_DECL() extern u8 rmxDamageCreateShadowGfx[]
#define RMX_HC_SLASH_DECL() extern u8 rmxDamageCreateSlashGfx[]
#define RMX_HC_GFX_DECL() extern u32 rmxGfxCurrentGfxId
#define RMX_HC_SHADOW() rmxGfxCurrentGfxId = RMX_GFX_SHADOW_CROSS
#define RMX_HC_INDEX() ((u32)ft_attack_coll - (u32)attacker_fp - RMX_HITBOX_STRUCT_BASE) / RMX_HITBOX_STRUCT_SIZE
#define RMX_HC_DIRECTION() rmxCommandHitboxDirTable[attacker_fp->player][hitbox_id]
#define RMX_HC_EVENT() this_fp->damage_player_num = hitlog->attacker_player_num; ftParamUpdate1PGameDamageStats(this_fp, hitlog->attacker_player, hitlog->attacker_object_class, attacker_fp->fkind, attacker_fp->stat_flags.halfword & ~0x400, attacker_fp->stat_count)
#endif
