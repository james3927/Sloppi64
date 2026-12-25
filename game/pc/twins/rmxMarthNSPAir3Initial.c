/* SRD twin of src/remix/callee/rmxMarthNSPAir3Initial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a3d19eaaaa66b0cd59cb213030695f5f4198a2172a6496a011616a7d9ca84991
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarthNSP.air_3_initial_ (0x8055CE40), rmxMarthNSPAir3Initial from src/remix/verified/bulk294_marthnsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarthNSPAirSharedInitial from src/remix/verified/bulk090_marthnsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarthNSPAirSharedInitial srd_pull_rmxMarthNSPAir3Initial_rmxMarthNSPAirSharedInitial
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxMarthNSPAirSharedInitial(GObj *fighter_gobj, s32 status_id);
void rmxMarthNSPAir3Initial(GObj *arg0)
{
    FTStruct *fp = ftGetStruct(arg0);
    s32 status_id;
    s8 stick_y;

    if ((RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 8) || (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 0x30)) {
        status_id = 0x15C;
    } else {
        status_id = 0xEC;
    }
    stick_y = *(s8 *)(RMX_AT(fp, 0x1C3, input.pl.stick_range.y));
    if (stick_y >= 0x28) {
        status_id--;    /* asm: slti at,t6,40; beql at,r0 ... addiu a1,a1,-1 -> NSPA_n_High (fixed 29 Nov: was ++) */
    } else if (stick_y < -0x27) {
        status_id++;    /* asm: slti at,t6,-39; bnel ... addiu a1,a1,+1 -> NSPA_n_Low */
    }
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB20) = 2;
    rmxMarthNSPAirSharedInitial(arg0, status_id);
}

// ---- pulled in: rmxMarthNSPAirSharedInitial from src/remix/verified/bulk090_marthnsp.c
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
void rmxMarthNSPAirSharedInitial(GObj *fighter_gobj, s32 status_id)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 kind = RMX_AM(RMX_FP_S32, fp, 0x8, fkind);
    u32 yspeed;
    s32 orig_status = status_id;

    if ((kind == 8) || (kind == 0x30))
    {
        if (*(s8 *)(RMX_AT(fp, 0x980, modelpart_status[2].modelpart_id_base)) == 0x2C)
        {
            status_id += 101;
        }
    }
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;

    RMX_BW(u8, fp, 0x18D, RMX_BR(u8, fp, 0x18D) & 7);
    *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) *= 0.875F;

    yspeed = 0x41000000;
    if ((RMX_AM(RMX_FP_S32, fp, 0x8, fkind) != 8) && (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) != 0x30))
    {
        if (orig_status == 0xE7)
        {
            if (RMX_FWM(RMX_FP_S32, s32, fp, 0xADC) == 0)
            {
                yspeed = 0x42100000;
                RMX_FWM(RMX_FP_S32, s32, fp, 0xADC) = 1;
            }
            else
            {
                yspeed = 0x41800000;
            }
        }
    }
    else
    {
        if (orig_status == 0x157)
        {
            if (RMX_FWM(RMX_FP_S32, s32, fp, 0xAE0) == 0)
            {
                yspeed = 0x42100000;
                RMX_FWM(RMX_FP_S32, s32, fp, 0xAE0) = 1;
            }
            else
            {
                yspeed = 0x41800000;
            }
        }
    }
    RMX_AM(RMX_FP_U32, fp, 0x4C, physics.vel_air.y) = yspeed;
}
