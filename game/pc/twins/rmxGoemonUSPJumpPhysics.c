/* SRD twin of src/remix/callee/rmxGoemonUSPJumpPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e13aa4dcc947524702b361bf8a11987050083cf51755533682a787962e8bed50
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonUSP.jump_physics_ (0x805716F8), rmxGoemonUSPJumpPhysics from src/remix/verified/goemon_usp_jump_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxGoemonUSPPhysics from src/remix/verified/goemon_ebi_usp_physics.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#undef rmxGoemonUSPPhysics
#define rmxGoemonUSPPhysics srd_pull_rmxGoemonUSPJumpPhysics_rmxGoemonUSPPhysics
#endif
#ifdef PORT  /* common.h declares fcos and friends; IDO took them undeclared */
#include <common.h>
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH36_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
void rmxGoemonUSPPhysics(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH36_H_ */
void rmxGoemonUSPJumpPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag0 == 0)
    {
        rmxGoemonUSPPhysics(fighter_gobj);
    }
    else
    {
        ftPhysicsApplyAirVelDriftFastFall(fighter_gobj);
    }
}

// ---- pulled in: rmxGoemonUSPPhysics from src/remix/verified/goemon_ebi_usp_physics.c
#include <gm/gmcollision.h>
#include <math.h>
#include <gm/gmcollision.h>
#include <math.h>
#include "rmx.h"
#define GOEMON_EBI_USP_MIN_SPEED     3.0F     /* lui 0x4040 */
#define GOEMON_EBI_USP_STICK_SCALE   0.53125F /* lui 0x3F08 */
#define GOEMON_EBI_USP_MAX_SPEED     42.5F    /* lui 0x422A: 80.0F * 0.53125F */
#define GOEMON_EBI_USP_ACCELERATION  2.0F     /* lui 0x4000 */
#define GOEMON_EBI_USP_DEADZONE      11       /* slti 11 */
extern f32 fsin(f32 rad);
#undef ftAnimEndCheckSetStatus
static void rmxUSPPhysicsCommon(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 stick_x = fp->input.pl.stick_range.x;
    s32 stick_y = fp->input.pl.stick_range.y;
    s32 abs_x = (stick_x < 0) ? -stick_x : stick_x;
    s32 abs_y = (stick_y < 0) ? -stick_y : stick_y;
    f32 target_x;
    f32 target_y;
    f32 diff_x;
    f32 diff_y;
    f32 angle;

    if ((abs_x < GOEMON_EBI_USP_DEADZONE) && (abs_y < GOEMON_EBI_USP_DEADZONE))
    {
        f32 vel_x = fp->physics.vel_air.x;
        f32 vel_y = fp->physics.vel_air.y;
        f32 current_speed = sqrtf((vel_x * vel_x) + (vel_y * vel_y));

        if (current_speed <= GOEMON_EBI_USP_MIN_SPEED)
        {
            fp->physics.vel_air.x = 0.0F;
            fp->physics.vel_air.y = 0.0F;
            return;
        }
        target_x = 0.0F;
        target_y = 0.0F;
    }
    else
    {
        f32 target_speed;

        target_x = (f32)stick_x * GOEMON_EBI_USP_STICK_SCALE;
        target_y = (f32)stick_y * GOEMON_EBI_USP_STICK_SCALE;
        target_speed = sqrtf((target_x * target_x) + (target_y * target_y));

        if (target_speed >= GOEMON_EBI_USP_MAX_SPEED)
        {
            f32 mult = GOEMON_EBI_USP_MAX_SPEED / target_speed;
            target_x *= mult;
            target_y *= mult;
        }
    }

    diff_x = target_x - fp->physics.vel_air.x;
    diff_y = target_y - fp->physics.vel_air.y;
    angle = syUtilsArcTan2(diff_y, diff_x);

    fp->physics.vel_air.x += GOEMON_EBI_USP_ACCELERATION * __cosf(angle);
    fp->physics.vel_air.y += GOEMON_EBI_USP_ACCELERATION * fsin(angle);
}
void rmxGoemonUSPPhysics(GObj *fighter_gobj)
{
    rmxUSPPhysicsCommon(fighter_gobj);
}
