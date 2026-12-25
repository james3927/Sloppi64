/* SRD twin of pc/callee/rmxBowserNSPAirToGroundFlameCancel.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e91bc43ff8a21387051410fae4c640073fcbe7cc675b52f4a4ae39baa7243885
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserNSP.air_to_ground_flame_cancel (0x8054E470), rmxBowserNSPAirToGroundFlameCancel from src/remix/verified/bulk202_bowsernsp.c.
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
void rmxBowserNSPAirToGroundFlameCancel(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    f32 frame;
    f32 speed;

    mpCommonSetFighterGround(fp);

    speed = ((DObj *)RMX_AM(RMX_FP_PTR, gobj, 0x74, obj))->anim_speed;
    frame = RMX_AM(RMX_FP_F32, gobj, 0x78, anim_frame);
    if (!(16.0F <= frame))
    {
        frame = 16.0F;
    }

    ftMainSetStatus(gobj, 0xE4, frame, speed, 0);
}
