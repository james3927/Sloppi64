/* SRD twin of src/remix/callee/rmxPeachNSPGroundPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c10eff42c8b5fc6ab38310dfeb4e501f4bfcb846853a8f5d5f7ad4f7e0625562
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachNSP.ground_physics_ (0x80583D34), rmxPeachNSPGroundPhysics from src/remix/verified/peach_nsp_ground_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH33_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define PEACH_NSP_BEGIN_MOVE                    1   /* Moveset temp variable 3 value 1: begin movement */
#define PEACH_NSP_MOVE                          2   /* Moveset temp variable 3 value 2: in movement */
#define PEACH_NSP_END_MOVE                      3   /* Moveset temp variable 3 value 3: end movement phase */
#define PEACH_NSP_END                           4   /* Moveset temp variable 3 value 4: ended */
#define PEACH_NSP_X_SPEED                       48.0F   /* 0x42400000: Base Toad rush speed */
#define PEACH_NSP_X_SMASH_SPEED                 60.0F   /* 0x42700000: Smash-input Toad rush speed */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH33_H_ */
void rmxPeachNSPGroundPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag2 == PEACH_NSP_BEGIN_MOVE)
    {
        f32 speed;

        if (RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) != 0)
        {
            speed = PEACH_NSP_X_SMASH_SPEED;
        }
        else
        {
            speed = PEACH_NSP_X_SPEED;
        }

        fp->physics.vel_ground.x = speed;
        fp->motion_vars.flags.flag2 = PEACH_NSP_MOVE;
        ftPhysicsSetGroundVelTransferAir(fighter_gobj);
    }
    else if (fp->motion_vars.flags.flag2 == PEACH_NSP_MOVE)
    {
        /* Active movement phase: maintain forward velocity without applying friction */
    }
    else if (fp->motion_vars.flags.flag2 == PEACH_NSP_END_MOVE)
    {
        fp->motion_vars.flags.flag2 = PEACH_NSP_END;
    }
    else
    {
        ftPhysicsApplyGroundVelFriction(fighter_gobj);
    }
}
