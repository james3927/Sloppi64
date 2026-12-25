/* SRD twin of src/remix/callee/rmxSizeSamusGunBlastRenderRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: efccb3958c2d71653e770797dc4fa3214bc52a47e219c7da8be5682d3dcada65
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Size.samus_gun_blast.render_routine_ (0x80505E38), rmxSizeSamusGunBlastRenderRoutine from src/remix/verified/mvp_80505e38_size_samus_gun_blast_render_routine.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
#include <ef/effect.h>
#include <ft/ftremix/ftremixhooks.h>
#endif
#include "rmx.h"
void rmxSizeSamusGunBlastRenderRoutine(GObj *arg0) {
    DObj *temp_t4;
    DObj *temp_t3;
    f32 temp_f6;
    f32 temp_f4;
#ifdef PORT
    EFStruct *ep;
    GObj *owner;
    FTStruct *fp;
    f32 *table;
#else
    u32 temp_t7;
    u32 temp_t8;
#endif

    temp_t4 = *(void **)(RMX_AT(arg0, 0x74, obj));
    temp_t3 = *(void **)RMX_AT(temp_t4, 0x10, child);

#ifdef PORT
    table = (f32 *)RMX_RA(0x80504F54);
    ep = *(EFStruct **)RMX_AT(arg0, 0x84, user_data.p);
    owner = *(GObj **)RMX_AT(ep, 4, fighter_gobj);
    if (!owner) { lbCommonDObjScaleXProcDisplay(arg0); return; }
    fp = *(FTStruct **)RMX_AT(owner, 0x84, user_data.p);
    temp_f6 = table[RMX_IX(fp, 0xD, player, 0)];

#else
    temp_t8 = RMX_RA(0x80504F54);
    temp_t7 = *(u32 *)RMX_AT(arg0, 0x84, user_data.p);
    temp_t7 = *(u32 *)RMX_AT((EFStruct *)temp_t7, 4, fighter_gobj);
    temp_t7 = *(u32 *)RMX_AT((GObj *)temp_t7, 0x84, user_data.p);
    temp_t7 = RMX_IX((FTStruct *)temp_t7, 0xD, player, 0);
    temp_t7 <<= 2;
    temp_t8 += temp_t7;
    temp_f6 = *(f32 *)temp_t8;
#endif
    temp_f4 = 160.0f;
    temp_f4 *= temp_f6;

    *(f32 *)RMX_AT(temp_t3, 0x40, scale.vec.f.x) = temp_f6;
    *(f32 *)RMX_AT(temp_t3, 0x44, scale.vec.f.y) = temp_f6;
    *(f32 *)RMX_AT(temp_t3, 0x48, scale.vec.f.z) = temp_f6;
    *(f32 *)RMX_AT(temp_t4, 0x20, translate.vec.f.y) = temp_f4;

#ifdef PORT
    lbCommonDObjScaleXProcDisplay(arg0);
#else
    RMX_CF(0x800CB4B0, void (*)(GObj *), lbCommonDObjScaleXProcDisplay)(arg0);
#endif
}
