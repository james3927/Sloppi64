/* SRD twin of src/remix/verified/w3_8057d3cc_dragonkingusp_air_pull_initial.c (DragonKingUSP.air_pull_initial_)
 * N64 entry (0x8057D3CC).
 * source-sha256-lf: 5416feb53edd6c1ca91840ff12216a0a8177791445d028e8781fe94c8c7754c7 */
#include <ft/fighter.h>
#include <ft/ftmain.h>
#include <ft/ftparam.h>
#include <ft/ftphysics.h>
#include <mp/mpcommon.h>
#include "rmx.h"

#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))

extern void rmxDragonKingUSPThrowSetup(GObj *fighter_gobj);

void rmxDragonKingUSPAirPullInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0xF2, 0.0F, 1.0F, 2);
    ftMainPlayAnimEventsAll(fighter_gobj);
    rmxDragonKingUSPThrowSetup(fighter_gobj);
    fp = ftGetStruct(fighter_gobj);
    fp->physics.vel_air.x *= 0.5F;
    fp->physics.vel_air.y = (fp->physics.vel_air.y * 0.125F) + 54.0F;
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
}
