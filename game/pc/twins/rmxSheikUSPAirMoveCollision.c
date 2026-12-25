/* SRD twin of src/remix/callee/rmxSheikUSPAirMoveCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 42d835b6349f794efca24a1323d152971c2c4a804dbe7dd24c21f4708f65e530
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SheikUSP.air_move_collision_ (0x80565408), rmxSheikUSPAirMoveCollision from src/remix/verified/teleport_usp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikUSPGroundMoveTransition srd_pull_rmxSheikUSPAirMoveCollision_rmxSheikUSPGroundMoveTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern u32 dRmxCharEnvColorMovesetTable[];
static void rmxTeleportTail(FTStruct *fp)
{
    RMX_BS(u8, fp, 0x18D, 1, fp->is_invisible = 1);
    dRmxCharEnvColorMovesetTable[fp->player] = 0xFFFFFF00;
    RMX_IX(fp, 0x5BB, hitstatus, 0) = 3;
}
static void rmxTeleportGroundMove(GObj *fighter_gobj, s32 status_id)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, 0);
    rmxTeleportTail(fp);
}
void rmxSheikUSPGroundMoveTransition(GObj *fighter_gobj) /* 0x80565430 */
{
    rmxTeleportGroundMove(fighter_gobj, 0xE5);
}
void rmxSheikUSPAirMoveCollision(GObj *fighter_gobj) /* 0x80565408 */
{
    mpCommonProcFighterCliff(fighter_gobj, rmxSheikUSPGroundMoveTransition);
}
