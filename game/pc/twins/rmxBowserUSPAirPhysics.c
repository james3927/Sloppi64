/* SRD twin of src/remix/callee/rmxBowserUSPAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d3a9f291d3ceee526cc1edb20464824f31d517ea3f4f0a257fa5a3c515915ce1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserUSP.air_physics_ (0x8054E644), rmxBowserUSPAirPhysics from src/remix/verified/bowser_usp_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH27_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define CHAR_ID_GBOWSER    0x35 /* 53 */
#define BOWSER_USP_GRAVITY                 1.125F         /* 0x3F900000 */
#define BOWSER_USP_STICK_MIN               8              /* 0x0008 */
#define GBOWSER_USP_AIR_ACCEL              0.039794921875F/* 0x3D230000 */
#define GBOWSER_USP_AIR_MAX_SPEED          60.0F          /* 0x42700000 */
#define BOWSER_USP_AIR_ACCEL               0.03125F       /* 0x3D000000 */
#define BOWSER_USP_AIR_MAX_SPEED           40.0F          /* 0x42200000 */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH27_H_ */
void rmxBowserUSPAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 accel;
    f32 max_speed;

    /* Apply modified upward gravity clamped against character terminal velocity */
    ftPhysicsApplyGravityClampTVel(fp, BOWSER_USP_GRAVITY, fp->attr->tvel_base);

    /* Discriminate character fkind between Giga Bowser and standard Bowser */
    if (fp->fkind == CHAR_ID_GBOWSER)
    {
        accel = GBOWSER_USP_AIR_ACCEL;         /* 0x3D230000 = 0.039794921875F */
        max_speed = GBOWSER_USP_AIR_MAX_SPEED; /* 0x42700000 = 60.0F */
    }
    else
    {
        accel = BOWSER_USP_AIR_ACCEL;          /* 0x3D000000 = 0.03125F */
        max_speed = BOWSER_USP_AIR_MAX_SPEED;  /* 0x42200000 = 40.0F */
    }

    /* Apply horizontal air drift with stick deadzone 8 */
    ftPhysicsClampAirVelXStickRange(fp, BOWSER_USP_STICK_MIN, accel, max_speed);

    /* Apply horizontal air friction */
    ftPhysicsApplyAirVelXFriction(fp, fp->attr);
}
