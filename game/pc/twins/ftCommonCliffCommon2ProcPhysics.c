/* SRD twin of src/remix/hook-parents/ftCommonCliffCommon2ProcPhysics.c (hand twin, plan M1 step 5).
 * source-sha256-lf: e2a3d55619baf9921c249f6f2991e408a95dc0a0a2911a9711ae9404657f0d00
 * Rewrites: none needed. The source reads only named fields of decomp structs (no raw offset, raw address, reloc
 * token, Remix label or biased index), so the twin is the source plus #include "rmx.h". PC binding: the label maps
 * to BSR's ftCommonCliffCommon2ProcPhysics through pc/bind/overrides.csv; homes in pc/bind/homes.csv.
 * Checked by check_twins.py (object identity under IDO, token lint, homes, overrides). */
// Hook parent: ftCommonCliffCommon2ProcPhysics (ft/ftcommon/ftcommoncliffclimb.c, ovl3 vram 0x801452B4, rom 0x0BFCF4,
// 316 bytes).
// Folds Remix 2.0.1 hook:
//   0x80145348 j 0x80491790 Hazards.platform_despawn_crash_fix_2 (100 B; src/Hazards.asm)
//     Replaces `jal mpCollisionGetSpeedLineID` (the delay slot `lw a0, 0xB1C(s0)` = cliff_id stays; a1 = &vel is set
//     before the site). The fragment looks up the cliff line's yakumono DObj the same way mpCollisionGetSpeedLineID
//     does (vertex_info[line_id].yakumono_id, 10-byte entries; gMPCollisionYakumonoDObjs->dobjs[id]) and, when its
//     status is Off or Hidden (user_data.s >= 3, `slti a2, t9, 3`), calls ftCommonFallSetStatus(fp->fighter_gobj) and
//     jumps to the parent's epilogue (0x801453DC) instead of the call that would hang in the debug loop. Otherwise it
//     makes the original call and returns to 0x80145350.
//
// Register contract (0x80145300..0x801453E8 and 0x80491790..0x804917F0): the fragment reads a0 (cliff_id), a1 (&vel,
// passed through to the call) and s0 (= fp); it writes v1, a2, t2, t7-t9, all reloaded or dead on both return paths
// (v1 is reloaded from 0x30(sp) at 0x8014537C; a2 is set again before the next call). No caller live-in.
// Static: the fragment's `lui v1, 0x8013` at 0x804917C0 is dead (v1 is not read before the jal on either path and the
// parent reloads it at 0x8014537C), listed as dead_consts 0x80130000.
#include <ft/fighter.h>
#include <mp/map.h>
#include "rmx.h"

#define RMX_YAKUMONO_STATUS_OFF 3   // nMPYakumonoStatusOff; Hidden (4) counts too (`slti a2, t9, 3`)

void rmxHP_ftCommonCliffCommon2ProcPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f pos;
    Vec3f vel;
    Vec3f *translate;
    f32 y;

    if (fp->ga == nMPKineticsGround)
    {
        ftPhysicsApplyGroundVelTransN(fighter_gobj);
    }
    else
    {
        translate = &DObjGetStruct(fighter_gobj)->translate.vec.f;

        pos = *translate;

        ftPhysicsGetAirVelTransN(fp, &vel.x, NULL, &vel.z);

        pos.x += vel.x;
        pos.z += vel.z;

        // Hazards.platform_despawn_crash_fix_2 (0x80491790)
        if (gMPCollisionYakumonoDObjs->dobjs[gMPCollisionVertexInfo->vertex_info[fp->status_vars.common.cliffmotion.cliff_id].yakumono_id]->user_data.s >= RMX_YAKUMONO_STATUS_OFF)
        {
            ftCommonFallSetStatus(fp->fighter_gobj);
            return;
        }
        mpCollisionGetSpeedLineID(fp->status_vars.common.cliffmotion.cliff_id, &vel);

        pos.x += vel.x;

        if (mpCollisionGetFCCommonFloor(fp->status_vars.common.cliffmotion.cliff_id, &pos, &y, NULL, NULL) != FALSE)
        {
            pos.y += y;

            pos.y += fp->joints[nFTPartsJointTransN]->translate.vec.f.y;

            fp->physics.vel_air.x = pos.x - translate->x;
            fp->physics.vel_air.y = pos.y - translate->y;
            fp->physics.vel_air.z = pos.z - translate->z;
        }
        else ftPhysicsApplyAirVelTransNAll(fighter_gobj);
    }
}
