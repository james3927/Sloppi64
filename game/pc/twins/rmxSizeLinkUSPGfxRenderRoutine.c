/* SRD twin of src/remix/callee/rmxSizeLinkUSPGfxRenderRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 71c2b886341934cefc4231d7ae50afc68cdb925bd4fe7dc25f4f74e481c1006e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Size.link.adjust_usp_gfx_size_.render_routine_ (0x8050610C), rmxSizeLinkUSPGfxRenderRoutine from src/remix/verified/mvp_size_link_usp_gfx_render.c.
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
void rmxSizeLinkUSPGfxRenderRoutine(GObj *effect_gobj)
{
#ifdef PORT
    FTStruct *fp = ftGetStruct(efGetStruct(effect_gobj)->fighter_gobj);
    DObj *joint = DObjGetStruct(effect_gobj)->child;
    f32 mult = ((f32 *)RMX_RA(0x80504F54))[fp->player];

    joint->scale.vec.f.x = mult;
    joint->scale.vec.f.y = mult;
    joint->scale.vec.f.z = mult;
    joint->translate.vec.f.y = 300.0F * mult;
#else
    u8 *dobj = *(u8 **)(RMX_AT(effect_gobj, 0x74, obj));
    u8 *child = *(u8 **)(dobj + 0x10);
    u8 *ep = (u8 *)effect_gobj->user_data.p;
    GObj *owner = *(GObj **)(ep + 4);
    u8 *fp = (u8 *)owner->user_data.p;
    u32 port = *(u8 *)(fp + 0xD);
    f32 mult = ((f32 *)RMX_RA(0x80504F54))[port];

    *(f32 *)(child + 0x40) = mult;
    *(f32 *)(child + 0x44) = mult;
    *(f32 *)(child + 0x48) = mult;
    *(f32 *)(child + 0x20) = 300.0F * mult;
#endif
    gcDrawDObjTreeDLLinksForGObj(effect_gobj);
}
