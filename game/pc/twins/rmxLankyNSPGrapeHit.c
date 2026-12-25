/* SRD twin of src/remix/callee/rmxLankyNSPGrapeHit.c (callee twin, written by make_callee.py).
 * source-sha256-lf: df491ccb87f7abab0a5e5b7b45d65148e4587173f7375f2f7afa63fd5cb461eb
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#else
#include <ft/fighter.h>
#include <ef/efmanager.h>
#include <wp/weapon.h>
#include <wp/wpmap.h>
#include <wp/wpmain.h>
#include <sys/utils.h>
#endif
// SRD callee unit (make_callee.py): LankyNSP.grape_hit_ (0x805892A4), rmxLankyNSPGrapeHit from src/remix/verified/bulk074_lankynsp_p2.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxLankyNSPGrapeDestruction srd_pull_rmxLankyNSPGrapeHit_rmxLankyNSPGrapeDestruction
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
#define RMX_L_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_L_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
s32 rmxLankyNSPGrapeDestruction(GObj *gobj);
s32 rmxLankyNSPGrapeHit(GObj *gobj)
{
    WPStruct *ws = RMX_AM(RMX_L_PTR, gobj, 0x84, user_data.p);

    RMX_CF(0x800FDC04, LBParticle *(*)(Vec3f *, s32, s32, s32), efManagerDamageNormalLightMakeEffect)((Vec3f *)RMX_AT(((DObj *)RMX_AM(RMX_L_PTR, gobj, 0x74, obj)), 0x1C, translate.vec.f), 0, RMX_AM(RMX_L_S32, ws, 0x0234, hit_normal_damage), 0);
    return rmxLankyNSPGrapeDestruction(gobj);
}
s32 rmxLankyNSPGrapeDestruction(GObj *gobj)
{
    RMX_CF(0x800FF648, LBParticle *(*)(Vec3f *, f32), efManagerDustExpandSmallMakeEffect)((Vec3f *)RMX_AT(((DObj *)RMX_AM(RMX_L_PTR, gobj, 0x74, obj)), 0x1C, translate.vec.f), 1.0F);
#ifdef PORT
    func_800269C0_275C0(1521);
#else
    RMX_CF(0x800269C0, void (*)(s32), func_800269C0_275C0)(1521);
#endif
    return 1;
}
