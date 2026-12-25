/* SRD twin of src/remix/callee/rmxSizeKirbyUspRenderRoutineDescend.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2c52074fbc9652d09cfbdd6ee8c77919a8ba096ff24262af5c4c400ffedd7a3e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Size.kirby.usp.render_routine_descend_ (0x80505F20), rmxSizeKirbyUspRenderRoutineDescend from src/remix/verified/bulk323_size.c.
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
#ifdef PORT
#define D_80504F54 ((f32 *)RMX_RA(0x80504F54))
#else
extern f32 D_80504F54[];
#endif
#define gcDrawDObjTreeDLLinksForGObj RMX_CF(0x80014768, void (*)(GObj *), gcDrawDObjTreeDLLinksForGObj)
void rmxSizeKirbyUspRenderRoutineDescend(GObj* gobj)
{
    DObj* t3;
    u8* t7;
    f32 f6;
    f32 f2;
    f32 f4;
    f32 f0;

#ifdef PORT
    if (!efGetStruct(gobj)->fighter_gobj) { gcDrawDObjTreeDLLinksForGObj(gobj); return; }
#endif
    t3 = *(DObj **)RMX_AT((*(DObj **)RMX_AT(gobj, 0x74, obj)), 0x10, child);
    t7 = *(u8**)(RMX_AT(gobj, 0x84, user_data.p));
    t7 = *(u8**)RMX_AT(((EFStruct *)t7), 4, fighter_gobj);
    t7 = *(u8**)RMX_AT(((GObj *)t7), 0x84, user_data.p);
    f6 = D_80504F54[RMX_IX(((FTStruct *)t7), 0xD, player, 0)];
    f2 = 0.000001f * f6; /* 0x358637BD */
    f4 = 300.0f * f6;    /* 0x43960000 */
    f0 = -15.0000123977f * f6; /* 0xC170000D */
    *(f32*)RMX_AT(t3, 0x40, scale.vec.f.x) = f6;
    *(f32*)RMX_AT(t3, 0x44, scale.vec.f.y) = f6;
    *(f32*)RMX_AT(t3, 0x48, scale.vec.f.z) = f6;
    *(f32*)RMX_AT(t3, 0x1C, translate.vec.f.x) = f2;
    *(f32*)RMX_AT(t3, 0x20, translate.vec.f.y) = f4;
    *(f32*)RMX_AT(t3, 0x24, translate.vec.f.z) = f0;
    gcDrawDObjTreeDLLinksForGObj(gobj);
}
