/* SRD twin of src/remix/verified/w3_8057d370_dragonkingusp_ground_throw_initial.c (DragonKingUSP.ground_throw_initial_)
 * source-sha256-lf: e2b11c104e18de8c942ec7ced19d53d1f009359063a517597433817d87b3c332 */
#include <ft/fighter.h>
#include <ft/ftmain.h>
#include <ft/ftparam.h>
#include <ft/ftphysics.h>
#include <mp/mpcommon.h>
#include "rmx.h"

#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))

extern void rmxDragonKingUSPThrowSetup(GObj *fighter_gobj);

void rmxDragonKingUSPGroundThrowInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0xF0, 0.0F, 1.0F, 2);
    ftMainPlayAnimEventsAll(fighter_gobj);
    rmxDragonKingUSPThrowSetup(fighter_gobj);
    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB18) = 0;
}
