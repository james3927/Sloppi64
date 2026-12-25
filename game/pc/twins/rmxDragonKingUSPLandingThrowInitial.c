/* SRD twin of src/remix/verified/w3_8057d458_dragonkingusp_landing_throw_initial.c (DragonKingUSP.landing_throw_initial_)
 * N64 entry (0x8057D458).
 * source-sha256-lf: 80e871e2fa304d2fd8eb15f291313b137a4bcda902c9017f5f93dbfae9e68519 */
#include <ft/fighter.h>
#include <ft/ftmain.h>
#include <ft/ftparam.h>
#include <ft/ftphysics.h>
#include <mp/mpcommon.h>
#include "rmx.h"

#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))

void rmxDragonKingUSPLandingThrowInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    mpCommonSetFighterGround(ftGetStruct(fighter_gobj));
    ftMainSetStatus(fighter_gobj, 0xF3, 0.0F, 1.0F, 2);
    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
}
