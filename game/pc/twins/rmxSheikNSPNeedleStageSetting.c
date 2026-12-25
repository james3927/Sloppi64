/* SRD twin of pc/callee/rmxSheikNSPNeedleStageSetting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8d66479ae1da1e3eddf079c05ba017eedcf801a5bbf640a957d2e23107236286
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SheikNSP.needle_stage_setting_ (0x80566364), rmxSheikNSPNeedleStageSetting from src/remix/verified/bulk124_sheiknsp.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
#define needle_properties_struct ((u8 *)0x80566710)
#define needle_projectile_struct ((u8 *)0x805666D0)
#define D_8018CA84 (*(s32 *)0x8018CA84)
#ifdef PORT
GObj *rmxSheikNSPNeedleStageSetting(GObj *gobj, Vec3f *pos, WPDesc *desc)
#else
GObj *rmxSheikNSPNeedleStageSetting(GObj *gobj, Vec3f *pos)
#endif
{
#ifdef PORT
    u8 *props = (u8 *)RMX_RA(0x80566710);
    FTStruct * volatile fp;
    GObj * volatile pg;
    WPStruct * volatile pj;
#else
    u8 *props = needle_properties_struct;
    u8 * volatile fp;       /* 0x2C */
    GObj * volatile pg;     /* 0x28 */
    u8 * volatile pj;       /* 0x24 */
#endif
    f32 volatile ang;       /* 0x20 */
    f32 a;
#ifdef PORT
    func_800269C0_275C0(0x410);
    fp = ftGetStruct(gobj);
    desc->o_attributes = RMX_FP_S32(props, 0x28);
    pg = wpManagerMakeWeapon(gobj, desc, pos, 0x80000000);
#else
    volatile s32 pad[2];

    (void)pad[0];
    RMX_CF(0x800269C0, void (*)(s32), func_800269C0_275C0)(0x410);
    fp = *(u8 **)(RMX_AT(gobj, 0x84, user_data.p));
    (void)RMX_FP_S32(props, 0x24);
    RMX_FP_S32(needle_projectile_struct, 0x0C) = RMX_FP_S32(props, 0x28);
    pg = RMX_CF(0x801655C8, GObj *(*)(GObj *, u8 *, Vec3f *, u32), wpManagerMakeWeapon)(gobj, needle_projectile_struct, pos, 0x80000000);
#endif
    if (pg == NULL)
    {
        return NULL;
    }
#ifdef PORT
    pj = wpGetStruct(pg);
#else
    pj = *(u8 **)((u8 *)pg + 0x84);
#endif
    RMX_AM(RMX_FP_S32, pj, 0x268, lifetime) = RMX_FP_S32(props, 0x00);
    a = RMX_FP_F32(props, 0x18);
    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 1)
    {
        a = RMX_FP_F32(props, 0x1C);
    }
    RMX_AM(RMX_FP_F32, pj, 0x28, physics.vel_air.z) = 0.0F;
    ang = a;
    {
        f32 c = ((f32 (*)(f32))RMX_VS(0x80035CD0, __cosf))(ang);

        RMX_AM(RMX_FP_F32, pj, 0x20, physics.vel_air.x) = (c * RMX_FP_F32(props, 0x20)) * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
    }
    {
        f32 sn = ((f32 (*)(f32))RMX_VS(0x800303F0, __sinf))(ang);

        RMX_AM(RMX_FP_F32, pj, 0x24, physics.vel_air.y) = sn * RMX_FP_F32(props, 0x20);
    }
    {
#ifdef PORT
        DObj *jt = DObjGetStruct(pg);
#else
        u8 *jt = *(u8 **)((u8 *)pg + 0x74);
#endif

        f32 w = (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);

        if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 1)
        {
#ifdef PORT
            /* The host sets pitch below and uses the N64 needle roll for X. */
            jt->rotate.vec.f.x = 0.785398F;
#else
            RMX_AM(RMX_FP_S32, jt, 0x34, rotate.vec.f.y) = D_8018CA84;
            RMX_AM(RMX_FP_S32, jt, 0x30, rotate.vec.f.x) = 0x3F490FD8;
#endif
            w = RMX_FP_F32(props, 0x2C);
        }
#ifdef PORT
        jt->mobj->palette_id = w;
#else
        RMX_FP_F32(*(u8 **)(jt + 0x80), 0x88) = w;
#endif
    }
#ifdef PORT
    wpMainVelSetModelPitch(pg);
#else
    RMX_CF(0x80167FA0, void (*)(GObj *), wpMainVelSetModelPitch)(pg);
#endif
    return pg;
}
