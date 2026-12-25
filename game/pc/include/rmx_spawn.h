/* BSR starts with a vanilla lookup and applies the Remix overlay second.
 * Bind at that second call so the donor's x and y survive and z stays native. */
#ifdef PORT
#include <ft/ftdef.h>
#include <gm/gmremixspawnsetup.h>
#include <gm/gmremixsmashketball.h>
#include <gm/gmremixtoggle.h>
#include <gr/grremix/grremixstage.h>

extern void *srd_home_rmxSpawnOriginalTable(void);
extern void *srd_home_rmxSpawnNeutralTable(void);
extern void *srd_home_rmxSpawnValidTeams(void);
extern void *srd_home_rmxSpawnValidSingles(void);

/* The Training caller resolves the selected slot before this call and applies
 * any saved custom position later, in sc1PTrainingRemixSpawnApplyDesc. */
void gmRemixTrainingSpawnApply(s32 spawn_id, Vec3f *pos)
{
    if ((unsigned)spawn_id < 4)
        gmRemixNeutralSpawnApply(spawn_id, pos);
}

static inline f32 srdSPFloat(u32 word)
{
    union { u32 u; f32 f; } value;
    value.u = word;
    return value.f;
}

/* A key and its signed slot bytes are each one native-order image word. */
static inline u32 srdSPKey(const s8 values[4])
{
    return ((u32)(u8)values[0] << 24) | ((u32)(u8)values[1] << 16) |
           ((u32)(u8)values[2] << 8) | (u8)values[3];
}

/* Key-controlled fighters are active under the host's singles rules. */
static inline u32 srdSPTypes(const s8 types[4])
{
    s8 keys[4];
    int i;
    for (i = 0; i < 4; i++) keys[i] = types[i] == nFTPlayerKindNot ? 2 : 0;
    return srdSPKey(keys);
}

static inline s32 srdSPSlot(u32 order, s32 player)
{
    return (s8)(order >> ((3 - player) * 8));
}

#define RMX_SPAWN_BEGIN() u32 *src; s8 teams[4], types[4]; if ((unsigned)player >= 4 || !gSCManagerBattleState || (unsigned)gSCManagerBattleState->gkind > GRREMIX_KIND_MAX) return;
#define RMX_SPAWN_TRAIN() gSCManagerSceneData.scene_curr == nSCKind1PTrainingMode
#define RMX_SPAWN_PORT() s32 tr = player
#define RMX_SPAWN_ID() tr
#define RMX_SPAWN_TRAIN_STAGE() gSCManagerBattleState->gkind
#define RMX_SPAWN_CUSTOM() return
#define RMX_SPAWN_X() pos->x = srdSPFloat(src[0])
#define RMX_SPAWN_Y() pos->y = srdSPFloat(src[1])
#define RMX_SPAWN_BASKET() gmRemixSmashketballIsActive()
#define RMX_SPAWN_BALL_SLOT() slot = gmRemixSmashketballGetSpawnSlot(player); gmRemixSmashketballGetSpawnPos(slot, &pos->x, &pos->y); return
#define RMX_SPAWN_NEUTRAL() gmRemixToggle(neutral_spawns)
#define RMX_SPAWN_ENTRY() const u32 *ent
#define RMX_SPAWN_TEAM_KEY() srdSPKey(teams)
#define RMX_SPAWN_TYPE_KEY() srdSPTypes(types)
#define RMX_SPAWN_TEAMS() teams
#define RMX_SPAWN_TYPES() types
#define RMX_SPAWN_VALID_TEAMS() (const u32 *)srd_home_rmxSpawnValidTeams()
#define RMX_SPAWN_VALID_SINGLES() (const u32 *)srd_home_rmxSpawnValidSingles()
#define RMX_SPAWN_KEY() ent[0]
#define RMX_SPAWN_SLOT() srdSPSlot(ent[1], player)
#define RMX_SPAWN_NEXT() ent += 2
#define RMX_SPAWN_ORIGINAL() ((u32 (*)[4][2])srd_home_rmxSpawnOriginalTable())
#define RMX_SPAWN_STANDARD() ((u32 (*)[4][2])srd_home_rmxSpawnNeutralTable())
#define RMX_SPAWN_LOAD() if ((unsigned)slot >= 4) { tbl = RMX_SPAWN_ORIGINAL(); slot = player; } src = tbl[gSCManagerBattleState->gkind][slot]
#define RMX_SPAWN_BATTLE() (*gSCManagerBattleState)
#else /* IDO */
#define RMX_SPAWN_MODE_DECL() extern u32 rmxVsRemixModeFlag;
#define RMX_SPAWN_BEGIN() u32 *src;
#define RMX_SPAWN_TRAIN() gSCManagerSceneData.scene_curr == 0x36
#define RMX_SPAWN_PORT() u8 *tr = rmxTrainingStructTable[player]
#define RMX_SPAWN_ID() *(s32*)(tr + 0x10)
#define RMX_SPAWN_TRAIN_STAGE() sSC1PTrainingModeBattleState.gkind
#define RMX_SPAWN_CUSTOM() src = (u32*)(tr + 0x14)
#define RMX_SPAWN_X() ((u32*)pos)[0] = src[0]
#define RMX_SPAWN_Y() ((u32*)pos)[1] = src[1]
#define RMX_SPAWN_BASKET() rmxVsRemixModeFlag == 4
#define RMX_SPAWN_BALL_SLOT() slot = rmxSmashketballPlayerSpawns[player]
#define RMX_SPAWN_NEUTRAL() rmxToggleNeutralSpawnsArr[1]
#define RMX_SPAWN_ENTRY() RmxSpawnEntry *ent
#define RMX_SPAWN_TEAM_KEY() *(u32*)rmxSpawnTeamTable
#define RMX_SPAWN_TYPE_KEY() *(u32*)rmxSpawnTypeTable
#define RMX_SPAWN_TEAMS() rmxSpawnTeamTable
#define RMX_SPAWN_TYPES() rmxSpawnTypeTable
#define RMX_SPAWN_VALID_TEAMS() rmxSpawnValidTeams
#define RMX_SPAWN_VALID_SINGLES() rmxSpawnValidSingles
#define RMX_SPAWN_KEY() ent->key
#define RMX_SPAWN_SLOT() ent->order[player]
#define RMX_SPAWN_NEXT() ent++
#define RMX_SPAWN_ORIGINAL() rmxSpawnOriginalTable
#define RMX_SPAWN_STANDARD() rmxSpawnNeutralTable
#define RMX_SPAWN_LOAD() src = tbl[gSCManagerTransferBattleState.gkind][slot]
#define RMX_SPAWN_BATTLE() gSCManagerTransferBattleState
#endif
