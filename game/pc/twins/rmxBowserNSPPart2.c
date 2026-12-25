/* SRD twin of pc/callee/rmxBowserNSPPart2.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bcf9186e05f1d7fda18f4fb95b56e8544177d3b2cd345b51893674a97273d5d7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserNSP.main_.BowserNSP_part2_ (0x8054DE18), rmxBowserNSPPart2 from src/remix/verified/binb_bowser_nsp_part2.c.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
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
#ifdef PORT
#include <gm/gmcollision.h>
#endif
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
extern void rmxBowserNSPProjectileSpawn(GObj *fighter_gobj, Vec3f *pos, s32 angle_idx, s32 ammo_sub);
extern void rmxGBowserNSPProjectileSpawn(GObj *fighter_gobj, Vec3f *pos, s32 angle_idx, s32 ammo_sub);
void rmxBowserNSPPart2(FTStruct *fp, s32 ammo_cost)
{
    Vec3f pos;
    s32 kind;
    s32 ammo;
    f32 scale_num;
    f32 inv_size;
    f32 z_base;
    s32 part_idx;
    s32 cycle;
    s32 angle_idx;
    s32 smoke;

    pos = *(Vec3f *)RMX_DH(0x80188678, rmxBowserNSPFlameOrigin, 0);

    kind = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (kind == 0x35)
    {
        ammo = RMX_FWM(RMX_FP_S32, s32, fp, 0xB30);
    }
    else if (kind == 0x34)
    {
        ammo = *(u16 *)RMX_FW(u16, fp, 0xADE);
    }
    else
    {
        ammo = *(u16 *)RMX_FW(u16, fp, 0xAE2);
    }

    if (!(ammo < ammo_cost))
    {
        scale_num = ((kind == 8) || (kind == 0x30)) ? 2.0F : 1.0F;
        inv_size = scale_num / fp->attr->size;
        z_base = ((kind == 8) || (kind == 0x30)) ? -20.0F : 120.0F;

        pos.x = pos.x * inv_size;
        pos.y = pos.y * inv_size;
        pos.z = z_base * inv_size;

        part_idx = ((kind == 8) || (kind == 0x30)) ? 0xD : 7;
        gmCollisionGetFighterPartsWorldPosition(*(DObj **)RMX_AT(fp, 0x8E8 + (part_idx << 2), joints[part_idx]), &pos);

        cycle = RMX_FWM(RMX_FP_S32, s32, fp, 0xB18);
        angle_idx = (cycle < 5) ? cycle : (8 - cycle);

        if (RMX_AM(RMX_FP_S32, fp, 0x08, fkind) == 0x35)
        {
            rmxGBowserNSPProjectileSpawn(fp->fighter_gobj, &pos, angle_idx, ammo_cost);
        }
        else
        {
            rmxBowserNSPProjectileSpawn(fp->fighter_gobj, &pos, angle_idx, ammo_cost);
        }

        ftParamMakeRumble(fp, 6, 0);
    }

    smoke = RMX_FWM(RMX_FP_S32, s32, fp, 0xB24) + 1;
    if (smoke < 0x10001)
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0xB24) = smoke;
    }
    else
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0xB24) = 0x10000;
    }

    cycle = RMX_FWM(RMX_FP_S32, s32, fp, 0xB18) + 1;
    if (cycle < 8)
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0xB18) = cycle;
    }
    else
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0xB18) = 0;
        ftParamSetMotionID(fp, 0x36);
        ftParamSetStatUpdate(fp, fp->stat_flags.halfword);
        ftParamUpdate1PGameAttackStats(fp, 0);
    }
}
