/* SRD twin of src/remix/callee/rmxLankyUSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f6037fb45c9609a6fbe9f4f176e30b235fcb4afecb17f58459423081075f0750
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.physics_ (0x805896E0), rmxLankyUSPPhysics from src/remix/verified/lanky_usp_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxLankyUSPAirControl srd_pull_rmxLankyUSPPhysics_rmxLankyUSPAirControl
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH50_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftfox/ftfoxfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define LANKY_USP_STICK_RANGE_MIN               8       /* Minimum stick tilt threshold for horizontal steering */
#define LANKY_USP_AIR_ACCELERATION              0.010009765625F /* 0x3C240000 */
#define LANKY_USP_AIR_SPEED                     24.0F   /* Maximum horizontal air velocity cap: 0x41C00000 */
#define LANKY_USP_Y_SPEED                       16.0F   /* Fixed upward vertical velocity: 0x41800000 */
void rmxLankyUSPAirControl(FTStruct *fp, FTAttributes *attr);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH50_H_ */
void rmxLankyUSPAirControl(FTStruct *fp, FTAttributes *attr)
{
    ftPhysicsClampAirVelXStickRange(
        fp,
        LANKY_USP_STICK_RANGE_MIN,
        LANKY_USP_AIR_ACCELERATION,
        LANKY_USP_AIR_SPEED);
}
void rmxLankyUSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    /* Apply custom horizontal steering with deadzone 8 */
    rmxLankyUSPAirControl(fp, attr);

    /* Apply horizontal air friction */
    ftPhysicsApplyAirVelXFriction(fp, attr);

    /* Enforce constant upward ascent velocity */
    fp->physics.vel_air.y = LANKY_USP_Y_SPEED;
}
