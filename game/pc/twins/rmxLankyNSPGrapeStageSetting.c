/* SRD twin of pc/callee/rmxLankyNSPGrapeStageSetting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d4eff7289fa7abff96ea06251fd97bcfaa7585c766a998b17249ceb4a3dab064
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): LankyNSP.grape_stage_setting_ (0x805890FC), rmxLankyNSPGrapeStageSetting from src/remix/verified/bulk074_lankynsp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#ifdef PORT
#include <wp/weapon.h>
#include <wp/wpmanager.h>
#include <wp/wpmain.h>
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_L_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_L_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_L_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
#ifdef PORT
GObj *rmxLankyNSPGrapeStageSetting(GObj *gobj, Vec3f *pos, WPDesc *desc)
#else
GObj *rmxLankyNSPGrapeStageSetting(GObj *gobj, Vec3f *pos)
#endif
{
    u8 *props = (u8 *)RMX_RA(0x80589350);
#ifndef PORT
    u8 *desc = (u8 *)0x80589310;
#endif
    FTStruct *fp = ftGetStruct(gobj);
    GObj *grape;
#ifdef PORT
    WPStruct *ws;
#else
    void *ws;
#endif
    f32 angle;
    f32 speed;
#ifdef PORT
    desc->o_attributes = RMX_L_S32(props, 0x28);
    grape = wpManagerMakeWeapon(gobj, desc, pos, 0x80000000);
#else
    volatile s32 pad_a[4];

    (void)pad_a[0];
    RMX_L_S32(desc, 0x0C) = RMX_L_S32(props, 0x28); /* hitbox offset: delay slot before the call */
    grape = RMX_CF(0x801655C8, GObj * (*)(GObj *, void *, void *, u32), wpManagerMakeWeapon)(gobj, desc, pos, 0x80000000);
#endif
    if (grape == NULL)
    {
        return NULL;
    }
    ws = RMX_AM(RMX_L_PTR, grape, 0x84, user_data.p);
    RMX_AM(RMX_L_S32, ws, 0x0268, lifetime) = RMX_L_S32(props, 0x00);
    angle = (RMX_AM(RMX_L_S32, fp, 0x014C, ga) == 0) ? RMX_L_F32(props, 0x18) : RMX_L_F32(props, 0x1C);
    RMX_AM(RMX_L_F32, ws, 0x0028, physics.vel_air.z) = 0.0F;
    speed = RMX_L_F32(props, 0x20);
    RMX_AM(RMX_L_F32, ws, 0x0020, physics.vel_air.x) = (((f32 (*)(f32)) RMX_VS(0x80035CD0, __cosf))(angle) * speed) * (f32)RMX_AM(RMX_L_S32, fp, 0x0044, lr);
    RMX_AM(RMX_L_F32, ws, 0x0024, physics.vel_air.y) = ((f32 (*)(f32)) RMX_VS(0x800303F0, __sinf))(angle) * speed;
#ifdef PORT
    DObjGetStruct(grape)->mobj->palette_id = RMX_L_F32(props, 0x2C);
#else
    RMX_L_F32(RMX_L_PTR(RMX_AM(RMX_L_PTR, grape, 0x74, obj), 0x80), 0x88) = RMX_L_F32(props, 0x2C);
#endif
#ifdef PORT
    wpMainVelSetModelPitch(grape);
#else
    RMX_CF(0x80167FA0, void (*)(GObj *), wpMainVelSetModelPitch)(grape);
#endif
    return grape;
}
