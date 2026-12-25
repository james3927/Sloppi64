/* SRD twin of pc/callee/rmxConkerDSPGrenadeExplosion.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 733361c750e1efefdd45c681a36cd9399a6ddf95dec179a28242323afa341ecb
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.grenade_explosion_ (0x80557750), rmxConkerDSPGrenadeExplosion from src/remix/verified/bulk210_conkerdsp.c.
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
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifndef PORT  /* rmx_pc_decls.h declares it for the PC */
extern void RMX_XN(func_800269C0_275C0)(u16 sfx_id);
#endif
void rmxConkerDSPGrenadeBeginExplosion(GObj * volatile gobj);
#ifdef PORT
#include <ef/efmanager.h>
#endif
void rmxConkerDSPGrenadeExplosion(GObj *gobj)
{
    ITStruct *ip;
    DObj *joint;
    volatile s32 stack_pad[4]; /* Reserve the original 0x30-byte frame with gobj in s0. */

#ifndef PORT
    (void)stack_pad[0];
#endif
    ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    RMX_AM(RMX_FP_U32, ip, 0x2C, physics.vel_air.x) = 0;
    RMX_AM(RMX_FP_U32, ip, 0x30, physics.vel_air.y) = 0;
    RMX_AM(RMX_FP_U32, ip, 0x34, physics.vel_air.z) = 0;
    RMX_AM(RMX_FP_U32, ip, 0x248, damage_coll.hitstatus) = 0;
    itMainClearOwnerStats(gobj);
    joint = RMX_AM(RMX_FP_PTR, gobj, 0x74, obj);
    efManagerSparkleWhiteMultiExplodeMakeEffect((Vec3f *)RMX_AT(joint, 0x1C, translate.vec.f.x));
    efManagerQuakeMakeEffect(1);
    joint = RMX_AM(RMX_FP_PTR, gobj, 0x74, obj);
    RMX_IX(joint, 0x54, flags, 0) = 2;
    ip = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    *(u16 *)RMX_AT(ip, 0x156, attack_coll.fgm_id) = 1;
    itMainRefreshAttackColl(gobj);
    rmxConkerDSPGrenadeBeginExplosion(gobj);
    func_800269C0_275C0(1);
}
