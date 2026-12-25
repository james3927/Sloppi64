/* SRD twin of src/remix/callee/rmxSizeGroundGfxUpdateRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a3f1ada7026d8620570451ddf1f2e48dff8b04b0914be53be0cb11238c87957a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Size.ground_gfx.update_routine_ (0x80505DD0), rmxSizeGroundGfxUpdateRoutine from src/remix/verified/bulk321_size.c.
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
extern void efManagerImpactWaveProcUpdate(GObj* gobj);
#ifdef PORT
#define multiplier_table ((f32 *)RMX_RA(0x80504F54))
#else
extern f32 multiplier_table[];
#endif
void rmxSizeGroundGfxUpdateRoutine(GObj* arg0)
{
    GObj* temp_a0 = arg0;
    DObj* t3;
    f32* t8;
    FTStruct* t7;
    f32 f0;
    f32 f2;
    f32 f4;
    f32 f6;

    efManagerImpactWaveProcUpdate(temp_a0);
    t3 = *(void**)(RMX_AT(temp_a0, 0x74, obj));
    t8 = multiplier_table;
#ifdef PORT
    if (!efGetStruct(temp_a0)->fighter_gobj) return;
    t7 = ftGetStruct(efGetStruct(temp_a0)->fighter_gobj);
#else
    t7 = *(FTStruct**)RMX_AT(temp_a0, 0x40, buffer_mask);
#endif
    t8 = t8 + RMX_IX(((FTStruct *)t7), 0xD, player, 0);
    f6 = *t8;
    f0 = *(f32*)RMX_AT(t3, 0x40, scale.vec.f.x);
    f0 *= f6;
    f2 = *(f32*)RMX_AT(t3, 0x44, scale.vec.f.y);
    f2 *= f6;
    f4 = *(f32*)RMX_AT(t3, 0x48, scale.vec.f.z);
    f4 *= f6;
    *(f32*)RMX_AT(t3, 0x40, scale.vec.f.x) = f0;
    *(f32*)RMX_AT(t3, 0x44, scale.vec.f.y) = f2;
    *(f32*)RMX_AT(t3, 0x48, scale.vec.f.z) = f4;
}
