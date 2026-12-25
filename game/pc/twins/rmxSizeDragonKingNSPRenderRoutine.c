/* SRD twin of src/remix/callee/rmxSizeDragonKingNSPRenderRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 680ac5580c0c5f6205a5f1976bc1fe887d6f7736c4649c60872e29381fc3fbf5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Size.dragonking.nsp.render_routine_ (0x80506360), rmxSizeDragonKingNSPRenderRoutine from src/remix/verified/mvp_size_dking_nsp_render.c.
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
void rmxSizeDragonKingNSPRenderRoutine(GObj *effect_gobj)
{
#ifdef PORT
    FTStruct *fp = (FTStruct *)efGetStruct(effect_gobj)->fighter_gobj;
    DObj *joint = DObjGetStruct(effect_gobj)->child;
    f32 mult = ((f32 *)RMX_RA(0x80504F54))[fp->player];
    f32 scale_factor = ((fp->fkind == 8U) || (fp->fkind == 0x30U)) ? 0.5F : 0.75F;
    f32 s = mult * scale_factor;

    joint->scale.vec.f.x = s;
    joint->scale.vec.f.y = s;
    joint->scale.vec.f.z = s;
#else
    u8 *ep = (u8 *)effect_gobj->user_data.p;
    u8 *fp = *(u8 **)(ep + 4);
    u32 port = *(u8 *)(fp + 0xD);
    u32 fkind = *(u32 *)(fp + 8);
    f32 mult = ((f32 *)RMX_RA(0x80504F54))[port];
    f32 scale_factor = ((fkind == 8U) || (fkind == 0x30U)) ? 0.5F : 0.75F;
    u8 *dobj = *(u8 **)(RMX_AT(effect_gobj, 0x74, obj));
    u8 *child = *(u8 **)(dobj + 0x10);
    f32 s = mult * scale_factor;

    *(f32 *)(child + 0x40) = s;
    *(f32 *)(child + 0x44) = s;
    *(f32 *)(child + 0x48) = s;
#endif
    gcDrawDObjTreeForGObj(effect_gobj);
}
