/* SRD twin of src/remix/callee/rmxLankyNSPGrapeMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 95f11c930cb304c698c9e3b039b0395ee5dac65e3d2ecc02cbdad67624100ce7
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
// SRD callee unit (make_callee.py): LankyNSP.grape_main_ (0x805891EC), rmxLankyNSPGrapeMain from src/remix/verified/bulk074_lankynsp_p1.c.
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_L_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_L_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
typedef struct {
    s32 lifetime;
    f32 max_speed;
    f32 unused_08;
    f32 gravity;
    f32 unused_10;
    f32 rotation_speed;
} LankyGrapeProps;
s32 rmxLankyNSPGrapeMain(GObj *gobj)
{
    WPStruct *ws = RMX_AM(RMX_L_PTR, gobj, 0x84, user_data.p);
    u8 *props;
    DObj *joint;

    if (RMX_CF(0x80167FE8, s32 (*)(WPStruct *), wpMainDecLifeCheckExpire)(ws) != 0)
    {
        RMX_CF(0x800FF648, LBParticle *(*)(Vec3f *, f32), efManagerDustExpandSmallMakeEffect)((Vec3f *)RMX_AT(((DObj *)RMX_AM(RMX_L_PTR, gobj, 0x74, obj)), 0x1C, translate.vec.f), 1.0F);
        return 1;
    }
    props = (u8 *)RMX_RA(0x80589350);
    RMX_CF(0x80168088, void (*)(WPStruct *, f32, f32), wpMainApplyGravityClampTVel)(ws, RMX_BYTE_AM(RMX_L_F32, props, 0x0C, LankyGrapeProps, gravity), RMX_BYTE_AM(RMX_L_F32, props, 0x04, LankyGrapeProps, max_speed));
    joint = ((DObj *)RMX_AM(RMX_L_PTR, gobj, 0x74, obj));
    RMX_AM(RMX_L_F32, joint, 0x30, rotate.vec.f.x) = RMX_AM(RMX_L_F32, joint, 0x30, rotate.vec.f.x) + RMX_BYTE_AM(RMX_L_F32, (u8 *)RMX_RA(0x80589350), 0x14, LankyGrapeProps, rotation_speed);
    return 0;
}
