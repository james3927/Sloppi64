/* SRD twin of src/remix/callee/rmxMewtwoUSPGroundMoveCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: be5c076f3ee8d7f57d64d89dd306e4683e67074640d34b32a5aea48654455eed
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MewtwoUSP.ground_move_collision_ (0x8055A804), rmxMewtwoUSPGroundMoveCollision from src/remix/verified/teleport_usp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoUSPAirMoveTransition srd_pull_rmxMewtwoUSPGroundMoveCollision_rmxMewtwoUSPAirMoveTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern u32 dRmxCharEnvColorMovesetTable[];
#define RMX_FP_U32(fp, off) (*(u32*)((u8*)(fp) + (off)))
static void rmxTeleportTail(FTStruct *fp)
{
    RMX_BS(u8, fp, 0x18D, 1, fp->is_invisible = 1);
    dRmxCharEnvColorMovesetTable[fp->player] = 0xFFFFFF00;
    RMX_IX(fp, 0x5BB, hitstatus, 0) = 3;
}
static void rmxTeleportAirMove(GObj *fighter_gobj, s32 status_id)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, 0);
    ftPhysicsClampAirVelXMax(fp);
    RMX_FWMA(RMX_FP_U32, f32, fp, 0xB20, srdBsrMewtwoUSPMoveAngle, 4) = 0;
    rmxTeleportTail(fp);
}
void rmxMewtwoUSPAirMoveTransition(GObj *fighter_gobj) /* 0x8055a8cc */
{
    rmxTeleportAirMove(fighter_gobj, 0xEE);
}
void rmxMewtwoUSPGroundMoveCollision(GObj *fighter_gobj) /* 0x8055a804 */
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxMewtwoUSPAirMoveTransition);
}
