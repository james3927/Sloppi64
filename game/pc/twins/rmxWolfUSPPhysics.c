/* SRD twin of src/remix/callee/rmxWolfUSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a838872f6cecbf4e1b3ec49fbae97f8d8a1030c162bb89da5467db5411008abb
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxWolfUSPAirControl srd_pull_rmxWolfUSPPhysics_rmxWolfUSPAirControl
#endif
// SRD callee unit (make_callee.py): WolfUSP.physics_ (0x805544B8), rmxWolfUSPPhysics from src/remix/verified/bulk163_wolfusp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxWolfUSPAirControl from src/remix/verified/bulk155_wolfusp.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxWolfUSPAirControl(FTStruct *fp, FTAttributes *attr);
void rmxWolfUSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = *(FTAttributes **)RMX_AT(fp, 0x9C8, attr);
    volatile s32 stack_pad[4]; /* Reserve space for the original 0x38-byte frame. */
    void (*air_control_t8)(FTStruct *, FTAttributes *);
    f32 stick_y;
    f32 vel_y;
    f32 vel_x;

    if (RMX_BM(u32, fp, 0x18C, 0x00080000, (fp->is_fastfall)))
    {
        ftPhysicsApplyFastFall(fp, attr);
    }
    else
    {
        ftPhysicsApplyGravityDefault(fp, attr);
    }

    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == 0)
    {
        /* The original selects the callee in t8, then executes jalr t8. */
        air_control_t8 = RMX_AIR_CLAMP(void (*)(FTStruct *, FTAttributes *));
        if (RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) != 1)
        {
            air_control_t8 = (void (*)(FTStruct *, FTAttributes *))rmxWolfUSPAirControl;
        }
        air_control_t8(fp, attr);
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }

    if (RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) == 1)
    {
        RMX_AM(RMX_FP_S32, fp, 0x48, physics.vel_air.x) = 0;
        RMX_AM(RMX_FP_S32, fp, 0x4C, physics.vel_air.y) = 0;
    }

    if (RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) == 2)
    {
        stick_y = (f32)*(s8 *)(RMX_AT(fp, 0x1C3, input.pl.stick_range.y));
        vel_y = stick_y * 0.796875F; /* 0x3F4C0000 */
        vel_y = 120.0F + vel_y; /* 0x42F00000 */
        vel_x = 0.21875F * vel_y; /* 0x3E600000 */
        vel_x = 220.0F - vel_x; /* 0x435C0000 */
        vel_x = (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr) * vel_x;
        *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) = vel_y;
        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = vel_x;
        RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 3;
        *(s8 *)RMX_AT(fp, 0x148, jumps_used) = fp->attr->jumps_max;
        return;
    }

    if (RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) == 3)
    {
        *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) =
            *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) + *(f32 *)(RMX_AT(attr, 0x58, gravity));
    }

    if (RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) == 4)
    {
        RMX_BC(u32, fp, 0xA88, ~0x7FFFFFFF, (fp->colanim.is_use_color1 = 0));
        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) *= 0.875F; /* 0x3F600000 */
        *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) *= 0.875F;

        attr = *(FTAttributes **)RMX_AT(fp, 0x9C8, attr);
        if (RMX_BM(u32, fp, 0x18C, 0x00080000, (fp->is_fastfall)))
        {
            ftPhysicsApplyFastFall(fp, attr);
        }
        else
        {
            ftPhysicsApplyGravityDefault(fp, attr);
        }

        if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == 0)
        {
            ftPhysicsClampAirVelXStickDefault(fp, attr);
            ftPhysicsApplyAirVelXFriction(fp, attr);
        }
    }
}

// ---- pulled in: rmxWolfUSPAirControl from src/remix/verified/bulk155_wolfusp.c
void rmxWolfUSPAirControl(FTStruct *fp, FTAttributes *attr)
{
    f32 accel = *(f32 *)(RMX_AT(attr, 0x4C, air_accel));
    f32 speed = *(f32 *)(RMX_AT(attr, 0x50, air_speed_max_x));
    s32 state = RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2);

    if (state == 3)
    {
        accel = 0.0234375F;
    }
    else if (state == 4)
    {
        accel = 0.0078125F;
    }
    ftPhysicsClampAirVelXStickRange(fp, 8, accel, speed);
}
