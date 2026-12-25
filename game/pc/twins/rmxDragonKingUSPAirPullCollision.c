/* SRD twin of pc/callee/rmxDragonKingUSPAirPullCollision.c (DragonKingUSP.air_pull_collision_)
 * N64 entry (0x8057D6E0).
 * source-sha256-lf: c85711ecd7147b9d6200bd0652d04455f72d313037434aaf03f331a9d1da2f1e */
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH63_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxDragonKingUSPLandingThrowInitial(GObj *fighter_gobj);
#endif
sb32 rmxDragonKingUSPAirPullCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterLanding(fighter_gobj, rmxDragonKingUSPLandingThrowInitial);
}
