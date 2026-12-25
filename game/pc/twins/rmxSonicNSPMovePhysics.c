/* SRD twin of src/remix/callee/rmxSonicNSPMovePhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b9d02bbf88846cb7bcfe0d83c8c8b8dff50654ec5c8f56302cba6f389d061908
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicNSP.move_physics_ (0x8055FBC4), rmxSonicNSPMovePhysics from src/remix/verified/bulk140_sonicnsp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSonicNSPIsSuperSonic from src/remix/verified/turbo_sonic_nsp_is_super_sonic.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicNSPIsSuperSonic srd_pull_rmxSonicNSPMovePhysics_rmxSonicNSPIsSuperSonic
#define rmxSonicNSPIsSuperSonicKirbyHatCheck srd_pull_rmxSonicNSPMovePhysics_rmxSonicNSPIsSuperSonicKirbyHatCheck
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
s32 rmxSonicNSPIsSuperSonic(FTStruct *fp);
#define RMX_N_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_N_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_N_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
union RmxN32 { u32 u; f32 f; };
static f32 rmxNConst(u32 bits)
{
    union RmxN32 c;
    c.u = bits;
    return c.f;
}
void rmxSonicNSPMovePhysics(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    GObj *target = RMX_FWMA(RMX_N_PTR, GObj *, fp, 0x0B18, srdBsrSonicNSPTarget, sizeof(GObj *));
    f32 speed;
    f32 angle;
    f32 vx;
    f32 vy;

    speed = (rmxSonicNSPIsSuperSonic(fp) != 0) ? rmxNConst(0x43020000) : rmxNConst(0x42DC0000);
    if (target != NULL)
    {
        f32 *pos = (f32 *)RMX_AM(RMX_N_PTR, fp, 0x0078, coll_data.p_translate);
        f32 *tgt = (f32 *)RMX_AT(((DObj *)RMX_AM(RMX_N_PTR, target, 0x0074, obj)), 0x001C, translate.vec.f);
        f32 dir = (f32)RMX_AM(RMX_N_S32, fp, 0x0044, lr);
        f32 xdiff;
        f32 ydiff;
        f32 diff_angle;
        f32 turn;
        f32 adiff;
        f32 two_pi = rmxNConst(0x40C90FE4);
        f32 neg_pi = rmxNConst(0xC0490FD0);

        speed = (rmxSonicNSPIsSuperSonic(fp) != 0) ? rmxNConst(0x43020000) : rmxNConst(0x43020000);
        xdiff = (tgt[0] - pos[0]) * dir;
        ydiff = tgt[1] - pos[1];
        diff_angle = RMX_CF(0x8001863C, f32 (*)(f32, f32), syUtilsArcTan2)(ydiff, xdiff);
        turn = rmxNConst(0x3E0EFA1E);
        if (rmxSonicNSPIsSuperSonic(fp) != 0)
        {
            turn = rmxNConst(0x3CD70000);
        }
        angle = RMX_FWM(RMX_N_F32, f32, fp, 0x0B20);
        adiff = diff_angle - angle;
        if (!(neg_pi < adiff))
        {
            adiff = adiff + two_pi;
        }
        if (!(turn < ((adiff < 0.0F) ? -adiff : adiff)))
        {
            angle = diff_angle;
        }
        else
        {
            if (!(0.0F < adiff))
            {
                turn = -turn;
            }
            angle = angle + turn;
        }
        if (!(neg_pi < angle))
        {
            angle = angle + two_pi;
        }
        RMX_FWM(RMX_N_F32, f32, fp, 0x0B20) = angle;
        RMX_AM(RMX_N_F32, (*(DObj **)RMX_AT((*(GObj **)RMX_AT(fp, 0x0004, fighter_gobj)), 0x0074, obj)), 0x0038, rotate.vec.f.z) = (f32)RMX_AM(RMX_N_S32, fp, 0x0044, lr) * angle;
    }
    vx = speed * ((f32 (*)(f32))RMX_VS(0x80035CD0, __cosf))(RMX_FWM(RMX_N_F32, f32, fp, 0x0B20));
    vy = speed * ((f32 (*)(f32))RMX_VS(0x800303F0, __sinf))(RMX_FWM(RMX_N_F32, f32, fp, 0x0B20));
    RMX_AM(RMX_N_F32, fp, 0x0048, physics.vel_air.x) = vx * (f32)RMX_AM(RMX_N_S32, fp, 0x0044, lr);
    RMX_AM(RMX_N_F32, fp, 0x004C, physics.vel_air.y) = vy;
}

// ---- pulled in: rmxSonicNSPIsSuperSonic from src/remix/verified/turbo_sonic_nsp_is_super_sonic.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
s32 rmxSonicNSPIsSuperSonicKirbyHatCheck(FTStruct *fp)
{
    return (*(s8 *)(RMX_AT(fp, 0x980, modelpart_status[2].modelpart_id_base)) == 0x2F) ? 1 : 0;
}
s32 rmxSonicNSPIsSuperSonic(FTStruct *fp)
{
    s32 kind = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);

    if ((kind == 8) || (kind == 0x30))
    {
        return rmxSonicNSPIsSuperSonicKirbyHatCheck(fp);
    }
    return (kind == 0x3D) ? 1 : 0;
}
