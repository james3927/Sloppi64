/* SRD twin of src/remix/callee/rmxLankyNSPGrapeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b5920da21e59d8250ef072e5e2b0e5deac9f234286e9f50c2921444b6eba6c1d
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
// SRD callee unit (make_callee.py): LankyNSP.grape_collision_ (0x80589274), rmxLankyNSPGrapeCollision from src/remix/verified/bulk074_lankynsp_p1.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxLankyNSPGrapeDestruction from src/remix/verified/bulk074_lankynsp_p2.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxLankyNSPGrapeDestruction srd_pull_rmxLankyNSPGrapeCollision_rmxLankyNSPGrapeDestruction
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
s32 rmxLankyNSPGrapeDestruction(GObj *gobj);
s32 rmxLankyNSPGrapeCollision(GObj *gobj)
{
    if (RMX_CF(0x80167C04, s32 (*)(GObj *), wpMapTestAllCheckCollEnd)(gobj) == 0)
    {
        return 0;
    }
    return rmxLankyNSPGrapeDestruction(gobj);
}

// ---- pulled in: rmxLankyNSPGrapeDestruction from src/remix/verified/bulk074_lankynsp_p2.c
#define RMX_L_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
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
