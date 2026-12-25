/* SRD twin of pc/callee/rmxSlippyNSPSpawnLaser.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fb3b4222577639f52768529f5dc5dc05e4f61c01c0fb9790bba3d1c75a4a9555
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SlippyNSP.laser_stage_setting_ (0x805760FC), rmxSlippyNSPSpawnLaser from src/remix/verified/bulk132_slippynsp.c.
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
#ifdef PORT
#include <ef/efmanager.h>
#include <sys/utils.h>
#include <wp/weapon.h>
#include <wp/wpmanager.h>
extern void rmxSlippyLaserDesc(WPDesc *desc, FTStruct *fp);

/* The native callers supply the fighter struct and discard the O32 result.
 * Use the existing file and callback bindings with a per-call descriptor. */
void rmxSlippyNSPSpawnLaser(GObj *gobj, FTStruct *fp, Vec3f *pos)
{
    WPDesc desc;
    GObj *projectile;
    WPStruct *wp;
    f32 vel_y;
    f32 vel_x;

    rmxSlippyLaserDesc(&desc, fp);
    projectile = wpManagerMakeWeapon(gobj, &desc, pos, WEAPON_FLAG_COLLPROJECT);
    if (projectile == NULL)
    {
        return;
    }
    wp = wpGetStruct(projectile);
    vel_y = wp->physics.vel_air.y;
    vel_x = (f32)wp->lr * 300.0F;
    wp->physics.vel_air.x = vel_x;
    DObjGetStruct(projectile)->rotate.vec.f.z = syUtilsArcTan2(vel_y, vel_x);
    efManagerFoxBlasterGlowMakeEffect(pos);
}
#else
extern GObj *wpManagerMakeWeapon(GObj *gobj, void *desc, void *pos, u32 flags); /* 0x801655c8 (wpManagerMakeWeapon) */
extern f32 syUtilsArcTan2(f32 y, f32 x); /* 0x8001863c (syUtilsArcTan2) */
extern u8 SlippyNSP_projectile_struct[];

// Address:  0x805760fc
GObj *rmxSlippyNSPLaserStageSetting(GObj *gobj, void *pos)
{
    /* Keep both values on the stack across calls. This 24-byte aggregate
     * targets the original 0x30-byte frame without saved s registers, with
     * live fields spaced like the original sp+0x18 and sp+0x24 slots.
     */
    volatile struct
    {
        GObj *projectile;
        s32 reserved0[2];
        void *pos;
        s32 reserved1[2];
    } stack;
    GObj *projectile;
    u8 *wp;
    u8 *dobj;
    f32 vel_y;
    f32 vel_x;
    f32 angle;

    stack.pos = pos;
    projectile = wpManagerMakeWeapon(gobj, SlippyNSP_projectile_struct,
                                     stack.pos, 0x80000000U);
    if (projectile != NULL)
    {
        wp = *(u8 **)(RMX_AT(projectile, 0x84, user_data.p));
        vel_y = *(f32 *)(wp + 0x24);
        /* 300.0F is exactly 0x43960000. Direction is a signed integer. */
        vel_x = (f32)*(s32 *)(wp + 0x18) * 300.0F;
        *(f32 *)(wp + 0x20) = vel_x;

        stack.projectile = projectile;
        angle = syUtilsArcTan2(vel_y, vel_x);
        dobj = *(u8 **)((u8 *)stack.projectile + 0x74);
        *(f32 *)(dobj + 0x38) = angle;
        efManagerFoxBlasterGlowMakeEffect(stack.pos);
        return stack.projectile;
    }
    return projectile;
}
#endif
