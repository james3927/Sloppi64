/* SRD twin of src/remix/callee/rmxMarthUSPPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 427e83ce9d97bfd2207961c7940793eee9d3b3dd27fcdcf644255fa3f8dc5b02
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarthUSP.physics_ (0x8055C7C4), rmxMarthUSPPhysics from src/remix/verified/bulk166_marthusp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarthUSPAirControl from src/remix/verified/bulk091_marthusp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarthUSPAirControl srd_pull_rmxMarthUSPPhysics_rmxMarthUSPAirControl
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxMarthUSPAirControl(FTStruct *fp);
#ifdef PORT
static void srdMarthAirControl(FTStruct *fp, FTAttributes *attr)
{
    rmxMarthUSPAirControl(fp);
}
#endif
void rmxMarthUSPPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr;
    volatile s32 stack_pad[6]; /* Extra local space for the original 0x38-byte frame. */
    void (*air_control_t8)(FTStruct *, FTAttributes *);
    f32 relative_stick_x;
    f32 vel_x;
    f32 vel_y;

    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0)
    {
        ftPhysicsApplyGroundVelFriction(fighter_gobj);
        return;
    }

    fp = ftGetStruct(fighter_gobj);
    attr = RMX_AM(RMX_FP_PTR, fp, 0x9C8, attr);
    if (RMX_BM(u32, fp, 0x18C, 0x00080000, fp->is_fastfall))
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
        if (RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) == 5)
        {
#ifdef PORT
            air_control_t8 = srdMarthAirControl;
#else
            air_control_t8 = (void (*)(FTStruct *, FTAttributes *))rmxMarthUSPAirControl;
#endif
        }
        air_control_t8(fp, attr);
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }

    if ((RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) == 1) && (RMX_AM(RMX_FP_S32, fp, 0x24, status_id) != 0xDE))
    {
        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) *= 0.875F; /* 0x3F600000 */
        RMX_AM(RMX_FP_S32, fp, 0x4C, physics.vel_air.y) = 0;
    }

    if (RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) == 2)
    {
        if (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 0x4A)
        {
            if (RMX_AM(RMX_FP_S32, fp, 0x24, status_id) == 0xDE)
            {
                vel_y = 120.0F; /* 0x42F00000 */
            }
            else
            {
                vel_y = 116.0F; /* 0x42E80000 */
            }
        }
        else
        {
            if (RMX_AM(RMX_FP_S32, fp, 0x24, status_id) == 0xDE)
            {
                vel_y = 420.0F; /* 0x43D20000 */
            }
            else
            {
                vel_y = 400.0F; /* 0x43C80000 */
            }
        }

        relative_stick_x = (f32)*(s8 *)(RMX_AT(fp, 0x1C2, input.pl.stick_range.x)) * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
        vel_x = 10.0F; /* f2 remains 0x41200000 when the comparison fails. */
        if (10.0F <= relative_stick_x)
        {
            if (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 0x4A)
            {
                vel_x = 0.75F; /* 0x3F400000 */
            }
            else
            {
                vel_x = 2.0F; /* 0x40000000 */
            }
            vel_x = relative_stick_x * vel_x;
            vel_y = vel_y - (0.5F * vel_x); /* 0x3F000000 */
        }

        vel_x = vel_x + 10.0F; /* 0x41200000 */
        vel_x = (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr) * vel_x;
        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = vel_x;
        *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) = vel_y;
        RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 3;
        RMX_IX(fp, 0x148, jumps_used, 0) = RMX_AM(RMX_FP_S32, ((FTAttributes *)RMX_AM(RMX_FP_PTR, fp, 0x9C8, attr)), 0x64, jumps_max);
    }

    if (RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) == 4)
    {
        vel_x = *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) * 0.125F; /* 0x3E000000 */
        vel_x = vel_x + (10.0F * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr));
        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = vel_x;

        vel_y = *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y));
        if (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 0x4A)
        {
            vel_y = vel_y * 0.375F; /* 0x3EC00000 */
        }
        else
        {
            vel_y = vel_y * 0.09375F; /* 0x3DC00000 */
        }
        *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) = vel_y;
        RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 5;
    }
}

// ---- pulled in: rmxMarthUSPAirControl from src/remix/verified/bulk091_marthusp.c
void rmxMarthUSPAirControl(FTStruct *fp)
{
    ftPhysicsClampAirVelXStickRange(fp, 8, 0.009765625F, 24.0F);
}
