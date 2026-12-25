/* SRD twin of src/remix/callee/rmxSizeKirbyUSPRenderRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 692bcb5548e058da6bf84003ce0d7662930fc7cb13464524ab2d71c823a3104c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Size.kirby.usp.render_routine_ (0x80505ECC), rmxSizeKirbyUSPRenderRoutine from src/remix/verified/mvp_size_kirby_usp_render.c.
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
void rmxSizeKirbyUSPRenderRoutine(GObj *effect_gobj)
{
    DObj *dobj = *(DObj **)(RMX_AT(effect_gobj, 0x74, obj));
    DObj *child = *(DObj **)RMX_AT(dobj, 0x10, child);
    EFStruct *ep = effect_gobj->user_data.p;
    GObj *owner = *(GObj **)RMX_AT(ep, 4, fighter_gobj);
    #ifdef PORT
    if (!owner) { gcDrawDObjTreeForGObj(effect_gobj); return; }
#endif
    FTStruct *fp = owner->user_data.p;
    u32 port = RMX_IX(fp, 0xD, player, 0);
    f32 mult = ((f32 *)RMX_RA(0x80504F54))[port];

    *(f32 *)RMX_AT(child, 0x40, scale.vec.f.x) = mult;
    *(f32 *)RMX_AT(child, 0x44, scale.vec.f.y) = mult;
    *(f32 *)RMX_AT(child, 0x48, scale.vec.f.z) = mult;
    gcDrawDObjTreeForGObj(effect_gobj);
}
