/* SRD twin of src/remix/callee/rmxPianoDSPCmdThrowGroundPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b055a08c69bab62385ad909e7c0ea42d1297f9ae4393ee37d89fcc519b7fcca4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoDSP.cmd_throw_ground_physics_ (0x8055235C), rmxPianoDSPCmdThrowGroundPhysics from src/remix/verified/piano_dsp_cmd_throw_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH56_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftness/ftnessfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <gm/gmcollision.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define PIANO_CMD_THROW_ACCEL_RATE              0.1F        /* 0x3DCCCCCD: Analog stick horizontal acceleration rate */
#define PIANO_CMD_THROW_MAX_X_SPEED             26.0F       /* 0x41D00000: Maximum ground speed clamp */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH56_H_ */
void rmxPianoDSPCmdThrowGroundPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Stick-controlled ground velocity clamp (acceleration: 0.1F, max velocity: 26.0F) */
    ftPhysicsApplyClampGroundVelStickRange(fp, 0, PIANO_CMD_THROW_ACCEL_RATE, PIANO_CMD_THROW_MAX_X_SPEED);

    /* 2. Apply ground velocity and handle floor edge/air transition */
    ftPhysicsSetGroundVelTransferAir(fighter_gobj);
}
