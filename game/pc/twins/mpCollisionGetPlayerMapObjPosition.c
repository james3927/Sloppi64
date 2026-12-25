/* SRD twin of src/remix/hook-parents/mpCollisionGetPlayerMapObjPosition.c (written by make_twin.py).
 * source-sha256-lf: 395dd7cab021622cbf05f39e86558acf4c34aa1364d5148669717d9b2806e62e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_mpCollisionGetPlayerMapObjPosition -> BSR's gmRemixNeutralSpawnApply through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: mpCollisionGetPlayerMapObjPosition (vanilla 0x800FAF64, ovl2, ROM 0x076764, 172 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/mp/mpcollision.c with Remix 2.0.1 patch folded in:
//   0x800FAF64  Spawn.load_spawn_ (fragment 0x80493540, 656 bytes, inline 0x800FAF68 nop).
#include <mp/map.h>
#include <mp/mpcollision.h>
#include <sc/scene.h>
#define RMX_SPAWN_HEADER
#include "rmx.h"

typedef struct RmxSpawnEntry
{
    u32 key;
    s8 order[4];
} RmxSpawnEntry;

#ifndef PORT
extern u8 *rmxTrainingStructTable[];                  // Training.struct.table (0x804E11D4)
RMX_SPAWN_MODE_DECL()                        // VsRemixMenu.vs_mode_flag (0x804F7568)
extern u8 rmxSmashketballPlayerSpawns[];              // Smashketball.player_spawns (0x80503898)
extern u32 rmxToggleNeutralSpawnsArr[];               // Toggles.entry_neutral_spawns (0x80461FF0), [1] = value
extern s8 rmxSpawnTeamTable[4];                       // Spawn.load_spawn_.team_table (0x804937D0)
extern s8 rmxSpawnTypeTable[4];                       // Spawn.load_spawn_.type_table (0x804937D4)
extern RmxSpawnEntry rmxSpawnValidTeams[];            // Spawn.load_spawn_.valid_teams (0x804937D8)
extern RmxSpawnEntry rmxSpawnValidSingles[];          // Spawn.load_spawn_.valid_singles (0x80493900)
extern u32 rmxSpawnOriginalTable[][4][2];             // Spawn.original_table (0x80493938)
extern u32 rmxSpawnNeutralTable[][4][2];              // Spawn.neutral_table (0x80495438)
extern SCBattleState sSC1PTrainingModeBattleState;
#endif    // 0x80190968 (.ovl7_bss)

// 0x800FAF64
void rmxHP_mpCollisionGetPlayerMapObjPosition(s32 player, Vec3f *pos)
{
    RMX_SPAWN_BEGIN()

    // Spawn.load_spawn_ (j 0x80493540 at 0x800FAF64)
    if (RMX_SPAWN_TRAIN())
    {
        RMX_SPAWN_PORT();
        s32 spawn_id = RMX_SPAWN_ID();

        if (spawn_id < 4)
        {
            src = RMX_SPAWN_ORIGINAL()[RMX_SPAWN_TRAIN_STAGE()][spawn_id];
        }
        else
        {
            RMX_SPAWN_CUSTOM();
        }
        RMX_SPAWN_X();
        RMX_SPAWN_Y();
        return;
    }
    if (gSCManagerSceneData.scene_curr == 0x16)
    {
        s32 slot = player;
        u32 (*tbl)[4][2];

        if (RMX_SPAWN_BASKET())
        {
            RMX_SPAWN_BALL_SLOT();
            tbl = RMX_SPAWN_STANDARD();
        }
        else if (RMX_SPAWN_NEUTRAL() == 0)
        {
            tbl = RMX_SPAWN_ORIGINAL();
        }
        else
        {
            RMX_SPAWN_ENTRY();
            SCPlayerData * volatile p0 = &RMX_SPAWN_BATTLE().players[0];
            SCPlayerData * volatile p1 = &RMX_SPAWN_BATTLE().players[1];
            SCPlayerData * volatile p2 = &RMX_SPAWN_BATTLE().players[2];
            SCPlayerData * volatile p3 = &RMX_SPAWN_BATTLE().players[3];

            RMX_SPAWN_TEAMS()[0] = (s8)p0->team;
            RMX_SPAWN_TYPES()[0] = (s8)p0->pkind;
            RMX_SPAWN_TEAMS()[1] = (s8)p1->team;
            RMX_SPAWN_TYPES()[1] = (s8)p1->pkind;
            RMX_SPAWN_TEAMS()[2] = (s8)p2->team;
            RMX_SPAWN_TYPES()[2] = (s8)p2->pkind;
            RMX_SPAWN_TEAMS()[3] = (s8)p3->team;
            RMX_SPAWN_TYPES()[3] = (s8)p3->pkind;

            if ((s8)RMX_SPAWN_BATTLE().is_team_battle != 0)
            {
                u32 key = RMX_SPAWN_TEAM_KEY();

                ent = RMX_SPAWN_VALID_TEAMS();
                while (RMX_SPAWN_KEY() != 0)
                {
                    if (key == RMX_SPAWN_KEY())
                    {
                        slot = RMX_SPAWN_SLOT();
                        tbl = RMX_SPAWN_STANDARD();
                        goto load_spawn;
                    }
                    RMX_SPAWN_NEXT();
                }
                tbl = RMX_SPAWN_ORIGINAL();
            }
            else
            {
                u32 key = (RMX_SPAWN_TYPE_KEY()) & 0x02020202;

                ent = RMX_SPAWN_VALID_SINGLES();
                while (RMX_SPAWN_KEY() != 0)
                {
                    if (key == RMX_SPAWN_KEY())
                    {
                        slot = RMX_SPAWN_SLOT();
                        tbl = RMX_SPAWN_STANDARD();
                        goto load_spawn;
                    }
                    RMX_SPAWN_NEXT();
                }
                tbl = RMX_SPAWN_ORIGINAL();
            }
        }
    load_spawn:
        RMX_SPAWN_LOAD();
        RMX_SPAWN_X();
        RMX_SPAWN_Y();
        return;
    }

    if (!(gMPCollisionGeometry->mapobj_count))
    {
        pos->x = pos->y = pos->z = 0.0F;
    }
    else
    {
        s32 i, id = player;

        for (i = 0; i < gMPCollisionGeometry->mapobj_count; i++)
        {
            if (id == gMPCollisionMapObjs->mapobjs[i].mapobj_kind)
            {
                pos->x = gMPCollisionMapObjs->mapobjs[i].pos.x;
                pos->y = gMPCollisionMapObjs->mapobjs[i].pos.y;
                pos->z = 0;

                break;
            }
        }
    }
}
