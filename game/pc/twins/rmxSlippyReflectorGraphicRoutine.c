/* SRD twin of src/remix/callee/rmxSlippyReflectorGraphicRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: cce11a748cf42cacda73ccd5339610658c2f0fa84c6adba22980343443dde056
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Wolf.slippy_reflector_graphic_routine (0x805560BC), rmxSlippyReflectorGraphicRoutine from src/remix/verified/binb_wolf_slippy_reflector.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSlippyReflectorGraphicSubroutine srd_pull_rmxSlippyReflectorGraphicRoutine_rmxSlippyReflectorGraphicSubroutine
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
void rmxSlippyReflectorGraphicSubroutine(GObj *effect_gobj, s32 anim_id)
{
#ifdef PORT
    /* The native setter resolves the fighter file and applies the relocated animation. */
    efManagerFoxReflectorSetAnimID(effect_gobj, anim_id);
#else
    u8 *ep = (u8 *)effect_gobj->user_data.p;
    u32 *offsets = (u32 *)0x805561E4;
    u32 file_base = *(u32 *)0x804C6F00;

    *(s32 *)(ep + 0x18) = anim_id;
    gcAddAnimJointAll(effect_gobj, (AObjEvent32 **)(offsets[anim_id] + file_base), 0.0F);
    gcPlayAnimAll(effect_gobj);
#endif
}
void rmxSlippyReflectorGraphicRoutine(GObj *effect_gobj)
{
    EFStruct *ep = (EFStruct *)effect_gobj->user_data.p;

    gcPlayAnimAll(effect_gobj);

    if (effect_gobj->anim_frame <= 0.0F)
    {
        switch (*(s32 *)RMX_AT(ep, 0x18, effect_vars.reflector.index))
        {
        case 1:
            break;

        case 0:
        case 2:
            rmxSlippyReflectorGraphicSubroutine(effect_gobj, 1);
            break;

        case 3:
            efManagerSetPrevStructAlloc((EFStruct *)ep);
            gcEjectGObj(effect_gobj);
            return;
        }
    }

    if (*(s32 *)RMX_AT(ep, 0x1C, effect_vars.reflector.status) != 4)
    {
        rmxSlippyReflectorGraphicSubroutine(effect_gobj, *(s32 *)RMX_AT(ep, 0x1C, effect_vars.reflector.status));
        *(s32 *)RMX_AT(ep, 0x1C, effect_vars.reflector.status) = 4;
    }
}
