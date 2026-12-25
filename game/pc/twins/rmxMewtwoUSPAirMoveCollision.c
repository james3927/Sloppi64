/* SRD twin of src/remix/callee/rmxMewtwoUSPAirMoveCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 244ee8614bfb99d2e6ea3449be7ec2ae3ed6d2091c8d7b9be0537a94668a328a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MewtwoUSP.air_move_collision_ (0x8055A82C), rmxMewtwoUSPAirMoveCollision from src/remix/verified/teleport_usp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoUSPGroundMoveTransition srd_pull_rmxMewtwoUSPAirMoveCollision_rmxMewtwoUSPGroundMoveTransition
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
void rmxMewtwoUSPGroundMoveTransition(GObj *fighter_gobj) /* 0x8055a854 */
{
    rmxTeleportGroundMove(fighter_gobj, 0xEB);
}
void rmxMewtwoUSPAirMoveCollision(GObj *fighter_gobj) /* 0x8055a82c */
{
    mpCommonProcFighterCliff(fighter_gobj, rmxMewtwoUSPGroundMoveTransition);
}
