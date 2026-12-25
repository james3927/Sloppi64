/* SRD twin of src/remix/callee/rmxSizeLinkUSPProjRenderRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1e324f033e8a94450ed52676e9b66cfc605b810ba8bddb38c624eb48c852ad0f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Size.link.adjust_usp_projectile_size_.render_routine_ (0x805060A8), rmxSizeLinkUSPProjRenderRoutine from src/remix/verified/mvp_size_link_usp_proj_render.c.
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
extern void wpDisplayDObjTreeDLLinks(GObj *weapon_gobj);
void rmxSizeLinkUSPProjRenderRoutine(GObj *weapon_gobj)
{
#ifdef PORT
    FTStruct *fp = ftGetStruct(wpGetStruct(weapon_gobj)->owner_gobj);
    DObj *joint = DObjGetStruct(weapon_gobj);
    f32 mult = ((f32 *)RMX_RA(0x80504F54))[fp->player];

    joint->scale.vec.f.x = mult;
    joint->scale.vec.f.y = mult;
    joint->scale.vec.f.z = mult;
#else
    u8 *dobj = *(u8 **)(RMX_AT(weapon_gobj, 0x74, obj));
    u8 *wp = (u8 *)weapon_gobj->user_data.p;
    GObj *owner = *(GObj **)(wp + 8);
    u8 *fp = (u8 *)owner->user_data.p;
    u32 port = *(u8 *)(fp + 0xD);
    u32 mult = ((u32 *)RMX_RA(0x80504F54))[port];

    *(u32 *)(dobj + 0x40) = mult;
    *(u32 *)(dobj + 0x44) = mult;
    *(u32 *)(dobj + 0x48) = mult;
#endif
    wpDisplayDObjTreeDLLinks(weapon_gobj);
}
