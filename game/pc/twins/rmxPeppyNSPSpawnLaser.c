/* SRD twin of pc/callee/rmxPeppyNSPSpawnLaser.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ed9c7f60bdc7664223c1a639af2521355c44b641dd4e9e56e82a8807670e1aff
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.laser_stage_setting_ (0x805749AC), rmxPeppyNSPSpawnLaser from src/remix/verified/bulk109_peppynsp_p1.c.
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
extern void rmxPeppyLaserDesc(WPDesc *desc, FTStruct *fp);
extern void rmxPeppyLaserFlash(Vec3f *pos);

/* The native callers supply the fighter struct and discard the O32 result.
 * Use the existing file and callback bindings with a per-call descriptor. */
void rmxPeppyNSPSpawnLaser(GObj *gobj, FTStruct *fp, Vec3f *pos)
{
    WPDesc desc;
    GObj *projectile;
    WPStruct *wp;
    f32 vel_y;
    f32 vel_x;

    rmxPeppyLaserDesc(&desc, fp);
    projectile = wpManagerMakeWeapon(gobj, &desc, pos, WEAPON_FLAG_COLLPROJECT | WEAPON_FLAG_PARENT_FIGHTER);
    if (projectile == NULL)
    {
        return;
    }
    wp = wpGetStruct(projectile);
    vel_y = wp->physics.vel_air.y;
    vel_x = (f32)wp->lr * 300.0F;
    wp->physics.vel_air.x = vel_x;
    DObjGetStruct(projectile)->rotate.vec.f.z = syUtilsArcTan2(vel_y, vel_x);
    rmxPeppyLaserFlash(pos);
}
#else
extern GObj *rmxPeppyNSPCreateOrangeBlastGfx(Vec3f *pos);
extern f32 syUtilsArcTan2(f32 y, f32 x);
extern GObj *wpManagerMakeWeapon(GObj *fighter_gobj, void *desc, Vec3f *pos, u32 flags);

// Address:  0x805749ac
GObj *rmxPeppyNSPLaserStageSetting(GObj *gobj, Vec3f *pos)
{
    /* Keep both values on the stack across calls. This 24-byte aggregate
     * targets the original 0x30-byte frame without saved s registers, with
     * live fields spaced like the original sp+0x18 and sp+0x24 slots.
     */
    volatile struct
    {
        GObj *projectile;
        s32 reserved0[2];
        Vec3f *pos;
        s32 reserved1[2];
    } stack;
    GObj *projectile;
    u8 *wp;
    u8 *dobj;
    f32 vel_y;
    f32 vel_x;
    f32 angle;

    stack.pos = pos;
    projectile = wpManagerMakeWeapon(gobj, (void *)0x80574B60,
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
        rmxPeppyNSPCreateOrangeBlastGfx(stack.pos);
        return stack.projectile;
    }
    return projectile;
}
#endif
