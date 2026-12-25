/* SRD twin of pc/callee/rmxBowserNSPHitboxGeneration.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5590ab210bad3730990d9e7457ffe2f5fa05f36d4b4f295b047eb202d76a3249
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserNSP.main_.hitbox_generation (0x8054E0E0), rmxBowserNSPHitboxGeneration from src/remix/verified/binb_bowser_nsp_part2.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#ifdef PORT
#include <wp/weapon.h>
extern WPDesc dITFFlowerWeaponFlameWeaponDesc;
#define BOWSER_FLAME_DESC (&dITFFlowerWeaponFlameWeaponDesc)
#else
#include <wp/wptypes.h>
extern GObj *wpManagerMakeWeapon(GObj *parent_gobj, void *wp_desc, Vec3f *spawn_pos, u32 flags);
extern u8 dITFFlowerWeaponFlameWeaponDesc[];
#define BOWSER_FLAME_DESC dITFFlowerWeaponFlameWeaponDesc
#endif
#include "rmx.h"
extern s32 gITManagerParticleBankID;
GObj *rmxBowserNSPHitboxGeneration(GObj *fighter_gobj, Vec3f *pos, Vec3f *vel)
{
    FTStruct *fp;
    GObj *weapon_gobj;
    WPStruct *wp;

#ifndef PORT
    ((void (*)(void))RMX_VS(0x80510890, rmxBowserNSPAnnounce))();
#endif

    fp = ftGetStruct(fighter_gobj);
    pos->x += (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr) * 100.0F;
    pos->y += -200.0F;

    weapon_gobj = wpManagerMakeWeapon(fighter_gobj, BOWSER_FLAME_DESC, pos, 0x80000000U);
#ifdef PORT
    /* itfflower.c calls m6-0007 once after allocation, even on failure. */
    rmxBowserNSPAnnounce();
#endif
    if (weapon_gobj == NULL)
    {
        return NULL;
    }

    wp = weapon_gobj->user_data.p;
#ifndef PORT
    /* The host has no PikaShared stack spill on a Fire Flower weapon.
     * Its thunder-owner side slot belongs to jolts, not flames. */
    /* Replicate PikaShared.get_thunder_playerstruct1_ hook side effect in wpManagerMakeWeapon:
     * the hook copies *(sp_wp + 0xDC) into wp + 0x7C. With the original 0x38 hitbox_generation
     * frame and 0x30 projectile_spawn frame (vel at sp + 0x20), sp_wp + 0xDC is vel->y.
     * Writing vel->y explicitly makes wp + 0x7C independent of IDO stack-frame layout. */
    *(f32 *)(RMX_AT(wp, 0x7C, coll_data.cliffcatch_coll.y)) = vel->y;
#endif
    wp->physics.vel_air.x = vel->x * (f32)wp->lr;
    wp->physics.vel_air.y = vel->y;
    wp->physics.vel_air.z = vel->z;
    wp->lifetime = 0x1E;

    lbParticleMakePosVel(gITManagerParticleBankID | 8, 2, pos->x, pos->y, 0.0F, wp->physics.vel_air.x, wp->physics.vel_air.y, 0.0F);
    lbParticleMakePosVel(gITManagerParticleBankID | 8, 0, pos->x, pos->y, 0.0F, wp->physics.vel_air.x, wp->physics.vel_air.y, 0.0F);

    return weapon_gobj;
}
