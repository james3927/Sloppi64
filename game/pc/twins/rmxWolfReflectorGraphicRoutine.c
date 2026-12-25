/* SRD twin of src/remix/callee/rmxWolfReflectorGraphicRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a68479905ea30c684760c41e83e9b1dc98830c2a879fc93ee7242e81c65705c3
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Wolf.wolf_reflector_graphic_routine (0x80555F4C), rmxWolfReflectorGraphicRoutine from src/remix/verified/binb_wolf_reflector_gfx.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxWolfReflectorGraphicSubroutine srd_pull_rmxWolfReflectorGraphicRoutine_rmxWolfReflectorGraphicSubroutine
#endif
#ifndef PORT
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#include <ft/fighter.h>
#ifdef PORT
#include <ef/effect.h>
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxWolfReflectorGraphicSubroutine(GObj *effect_gobj, s32 index)
{
#ifdef PORT
    /* The native setter resolves the fighter file and applies the relocated animation. */
    efManagerFoxReflectorSetAnimID(effect_gobj, index);
#else
    u8 *ep = (u8 *)effect_gobj->user_data.p;
    u32 offset;
    u32 file_base;

    *(s32 *)(ep + 0x18) = index;
    offset = ((u32 *)0x80556074)[index];
    file_base = *(u32 *)0x804BC020;

    gcAddAnimJointAll(effect_gobj, (AObjEvent32 **)(file_base + offset), 0.0F);
    gcPlayAnimAll(effect_gobj);
#endif
}
void rmxWolfReflectorGraphicRoutine(GObj *effect_gobj)
{
    EFStruct *ep = (EFStruct *)effect_gobj->user_data.p;
    s32 state;
    s32 next_index;

    gcPlayAnimAll(effect_gobj);

    if (*(f32 *)RMX_AT(effect_gobj, 0x78, anim_frame) <= 0.0F)
    {
        state = *(s32 *)RMX_AT(ep, 0x18, effect_vars.reflector.index);
        if ((state == 0) || (state == 2))
        {
            rmxWolfReflectorGraphicSubroutine(effect_gobj, 1);
        }
        else if (state == 3)
        {
            efManagerSetPrevStructAlloc((EFStruct *)ep);
            gcEjectGObj(effect_gobj);
            return;
        }
    }

    next_index = *(s32 *)RMX_AT(ep, 0x1C, effect_vars.reflector.status);
    if (next_index != 4)
    {
        rmxWolfReflectorGraphicSubroutine(effect_gobj, next_index);
        *(s32 *)RMX_AT(ep, 0x1C, effect_vars.reflector.status) = 4;
    }
}
