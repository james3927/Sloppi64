/* SRD twin of pc/callee/rmxDragonKingUSPAirPullFriction.c (DragonKingUSP.air_pull_friction_)
 * N64 entry (0x8057D638).
 * source-sha256-lf: d34e21776919a0e487ee8673d798d44084f13c97af386ff5a8273a69097c3f85 */
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif
void rmxDragonKingUSPAirPullFriction(FTStruct *fp)
{
    struct
    {
        u8 pad[0x54];
        f32 air_friction;
        u8 frame_pad[0x10];
    } fake;

    fake.air_friction = 1.75F;
    ftPhysicsApplyAirVelXFriction(fp, RMX_DK_ATTR(fake));
}
