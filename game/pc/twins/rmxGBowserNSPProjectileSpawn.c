/* SRD twin of pc/callee/rmxGBowserNSPProjectileSpawn.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f50a0cc31d07770f7875b4e71f6a7472d1b5848c4988f259adfe0266236bd9db
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserNSP.main_.gbowser_projectile_spawn (0x8054E230), rmxGBowserNSPProjectileSpawn from src/remix/verified/binb_bowser_nsp_part2.c.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT  /* common.h declares fcos and friends; IDO took them undeclared */
#include <common.h>
#endif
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
extern f32 __cosf(f32 x);
#ifdef PORT
/* Same libultra sine as ftRemixBowserNSPShootFlame. */
#define fsin __sinf
#endif
extern f32 fsin(f32 x);
extern GObj *rmxBowserNSPHitboxGeneration(GObj *fighter_gobj, Vec3f *pos, Vec3f *vel);
void rmxGBowserNSPProjectileSpawn(GObj *fighter_gobj, Vec3f *pos, s32 angle_idx, s32 ammo_sub)
{
    FTStruct *fp;
    f32 *angle_ptr = (f32 *)(*(u8 **)(*(void **)RMX_DH(0x80189C64, rmxBowserNSPFlameFile, 0)) + 0x360) + angle_idx;
    Vec3f vel;
    s32 kind;

    vel.x = __cosf(*angle_ptr) * 30.0F;
    vel.y = fsin(-0.5F) * 30.0F;
    vel.z = 0.0F;

    rmxBowserNSPHitboxGeneration(fighter_gobj, pos, &vel);

    fp = ftGetStruct(fighter_gobj);
    kind = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (kind == 0x35)
    {
        return;
    }
    if (kind == 0x34)
    {
        *(u16 *)RMX_FW(u16, fp, 0xADE) = (u16)(*(u16 *)RMX_FW(u16, fp, 0xADE) - ammo_sub);
    }
    else
    {
        *(u16 *)RMX_FW(u16, fp, 0xAE2) = (u16)(*(u16 *)RMX_FW(u16, fp, 0xAE2) - ammo_sub);
    }
}
