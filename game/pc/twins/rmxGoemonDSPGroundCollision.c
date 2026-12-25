/* SRD twin of src/remix/callee/rmxGoemonDSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 90205568f25064cbaa6c96a6a490133924a6c241598c73041d9d2e4c804ed9b5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonDSP.ground_collision_ (0x80571EDC), rmxGoemonDSPGroundCollision from src/remix/verified/goemon_dsp_ground_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonDSPGroundToAir srd_pull_rmxGoemonDSPGroundCollision_rmxGoemonDSPGroundToAir
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH24_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftparam.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <it/item.h>
#include <PR/os.h>
#include "rmx.h"
#define GOEMON_DSP_AIR_STATUS_DELTA             5   /* Action ID difference between ground and air */
#define RMX_GOEMON_DSP_FLAGS                    (FTSTATUS_PRESERVE_HIT | FTSTATUS_PRESERVE_COLANIM) /* 0x0003 */
#define GOEMON_DSP_COLL_BREAK                   3   /* Chain collision code: wall break */
#define GOEMON_DSP_COLL_RIGHT_WALL              0x0001 /* Chain collision bitmask: right wall */
#define GOEMON_DSP_COLL_LEFT_WALL               0x0002 /* Chain collision bitmask: left wall */
#ifdef PORT
extern s32 GoemonDSP_chain_collision_(FTStruct *fp); RMX_XL(GoemonDSP_chain_collision_, ftRemixGoemonDSPChainCollision)
/* BSR takes the fighter data that both of its map procs pass to the chain check. */
static s32 rmxGoemonDSPChainCollision(GObj *fighter_gobj)
{
    return GoemonDSP_chain_collision_(ftGetStruct(fighter_gobj));
}
#else
s32 rmxGoemonDSPChainCollision(GObj *fighter_gobj);
#endif
#ifdef PORT
extern void GoemonDSP_ground_break_initial_(GObj *gobj); RMX_XL(GoemonDSP_ground_break_initial_, ftRemixGoemonDSPGroundBreakInitial)
static void rmxGoemonDSPGroundBreakInitial(GObj *gobj)
{
    GoemonDSP_ground_break_initial_(gobj);
}
#else
void rmxGoemonDSPGroundBreakInitial(GObj *gobj);
#endif
#ifdef PORT
extern void GoemonDSP_ground_wall_pull_initial_(GObj *gobj); RMX_XL(GoemonDSP_ground_wall_pull_initial_, ftRemixGoemonDSPGroundWallPullInitial)
static void rmxGoemonDSPGroundWallPullInitial(GObj *gobj)
{
    GoemonDSP_ground_wall_pull_initial_(gobj);
}
#else
void rmxGoemonDSPGroundWallPullInitial(GObj *gobj);
#endif
extern void rmxGoemonDSPAirPullInitial(GObj *gobj); RMX_XL(rmxGoemonDSPAirPullInitial, ftRemixGoemonDSPAirPullInitial)
void rmxGoemonDSPGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH24_H_ */
void rmxGoemonDSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, fp->status_id + GOEMON_DSP_AIR_STATUS_DELTA,
                    fighter_gobj->anim_frame, 1.0F, RMX_GOEMON_DSP_FLAGS);
    ftYoshiSpecialNSetCatchParams(fp, rmxGoemonDSPAirPullInitial);
}
void rmxGoemonDSPGroundCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag2 != 0)
    {
        s32 coll_res = rmxGoemonDSPChainCollision(fighter_gobj);

        if (coll_res != 0)
        {
            if (coll_res == GOEMON_DSP_COLL_BREAK)
            {
                rmxGoemonDSPGroundBreakInitial(fighter_gobj);
                return;
            }

            if ((ftGetStruct(fighter_gobj)->lr >= 0) ? (coll_res & GOEMON_DSP_COLL_RIGHT_WALL) : (coll_res & GOEMON_DSP_COLL_LEFT_WALL))
            {
                rmxGoemonDSPGroundWallPullInitial(fighter_gobj);
                return;
            }
        }
    }

    mpCommonProcFighterOnFloor(fighter_gobj, rmxGoemonDSPGroundToAir);
}
