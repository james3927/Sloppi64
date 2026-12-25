/* SRD twin of src/remix/callee/rmxSizeEntryGfxScaledRenderRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 62e79aff8bd916490665a024b4f0d952b5a1b93fcdf25113307e74356f0a25aa
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Size.entry.gfx_.scaled_render_routine_ (0x80506778), rmxSizeEntryGfxScaledRenderRoutine from src/remix/verified/mvp_size_entry_gfx_scaled_render.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#include <ft/fighter.h>
#ifdef PORT
#include <ef/effect.h>
#include <wp/weapon.h>
#endif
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
void rmxSizeEntryGfxScaledRenderRoutine(GObj *effect_gobj)
{
#ifdef PORT
    FTStruct *fp = DObjGetStruct(effect_gobj)->user_data.p;
    DObj *joint = DObjGetStruct(effect_gobj);
    f32 mult = ((f32 *)RMX_RA(0x80504F54))[fp->player];

    joint->scale.vec.f.x *= mult;
    joint->scale.vec.f.z *= mult;
#else
    u8 *dobj = *(u8 **)(RMX_AT(effect_gobj, 0x74, obj));
    u32 port = *(u32 *)(RMX_AS(effect_gobj, 0x40, buffer_mask, 4));
    f32 mult = ((f32 *)RMX_RA(0x80504F54))[port];

    *(f32 *)(dobj + 0x40) *= mult;
    *(f32 *)(dobj + 0x48) *= mult;
#endif
    gcDrawDObjTreeDLLinksForGObj(effect_gobj);
}
