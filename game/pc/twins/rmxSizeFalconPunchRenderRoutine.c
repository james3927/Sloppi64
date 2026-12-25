/* SRD twin of src/remix/callee/rmxSizeFalconPunchRenderRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: aebeddc3b4b99a6c8cd773e4bd69c654dfc2189ffbddab241e84c86b407a3d36
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Size.falcon.punch.render_routine_ (0x80505FAC), rmxSizeFalconPunchRenderRoutine from src/remix/verified/bulk321_size.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
#include <ef/effect.h>
#include <ft/ftremix/ftremixhooks.h>
#endif
#include "rmx.h"
extern void lbCommonDObjScaleXProcDisplay(GObj* gobj);
#ifdef PORT
#define multiplier_table ((f32 *)RMX_RA(0x80504F54))
#else
extern f32 multiplier_table[];
#endif
void rmxSizeFalconPunchRenderRoutine(GObj* arg0)
{
    GObj* temp_a0 = arg0;
    DObj* t3;
    f32* t8;
    void* t7;
    f32 f6;

    t3 = *(void**)(RMX_AT(temp_a0, 0x74, obj));
    t8 = multiplier_table;
    t7 = *(void**)(RMX_AT(temp_a0, 0x84, user_data.p));
    t7 = *(void**)RMX_AT(((EFStruct *)t7), 0x4, fighter_gobj);
    t7 = *(void**)RMX_AT(((GObj *)t7), 0x84, user_data.p);
    t8 = t8 + RMX_IX(((FTStruct *)t7), 0xD, player, 0);
    f6 = *t8;
    *(f32*)RMX_AT(t3, 0x40, scale.vec.f.x) = f6;
    *(f32*)RMX_AT(t3, 0x44, scale.vec.f.y) = f6;
    *(f32*)RMX_AT(t3, 0x48, scale.vec.f.z) = f6;
    lbCommonDObjScaleXProcDisplay(temp_a0);
}
