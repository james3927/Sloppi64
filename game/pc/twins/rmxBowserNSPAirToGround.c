/* SRD twin of pc/callee/rmxBowserNSPAirToGround.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f1c4876ad987d589eaf7e0f8ad3571f7aa8c6a9504a1ef1ba4df2d16d6bb65bd
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserNSP.air_to_ground_ (0x8054E4F4), rmxBowserNSPAirToGround from src/remix/verified/bulk010_bowsernsp.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxBowserNSPAirToGround(GObj *fighter_gobj)
{
    FTStruct *fp = fighter_gobj->user_data.p;
    s32 status_id;
    DObj *obj;

    mpCommonSetFighterGround(fp);

    if (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 8)
    {
        status_id = 0x13E;
    }
    else if (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 0x30)
    {
        status_id = 0x13E;
    }
    else
    {
        status_id = 0xE4;
    }

    obj = *(DObj **)(RMX_AT(fighter_gobj, 0x74, obj));

    ftMainSetStatus(fighter_gobj, status_id, *(f32 *)(RMX_AT(fighter_gobj, 0x78, anim_frame)), obj->anim_speed, 0);
}
