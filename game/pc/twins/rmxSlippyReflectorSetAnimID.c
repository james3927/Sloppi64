/* SRD twin of pc/callee/rmxSlippyReflectorSetAnimID.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bd61f21a588456ebee10447d368c5d728ecfce3b747615d90ea3e707ea446d23
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Wolf.slippy_reflector_graphic_subroutine (0x8055618C), rmxSlippyReflectorSetAnimID from src/remix/verified/binb_wolf_slippy_reflector.c.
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
#ifdef PORT
#include <ef/effect.h>
#include <ft/ftchar/ftfox/ftfox.h>
#include <ft/ftremix/ftremixeffects.h>
#include <lb/library.h>
extern intptr_t dEFManagerFoxReflectorAnimJointOffsets[];

/* The host resolves the clone's loaded file and offsets, with Fox's
 * relocated joint as the fallback when the file is unavailable. */
void rmxSlippyReflectorSetAnimID(GObj *effect_gobj, s32 anim_id)
{
    EFStruct *ep = efGetStruct(effect_gobj);
    AObjEvent32 **fallback;

    ep->effect_vars.reflector.index = anim_id;
    fallback = lbRelocGetFileData(AObjEvent32**, gFTDataFoxSpecial2, dEFManagerFoxReflectorAnimJointOffsets[anim_id]);
    gcAddAnimJointAll(effect_gobj, ftRemixReflectorAnimJoint(effect_gobj, anim_id, fallback), 0.0F);
    gcPlayAnimAll(effect_gobj);
}
#else
void rmxSlippyReflectorGraphicSubroutine(GObj *effect_gobj, s32 anim_id)
{
    u8 *ep = (u8 *)effect_gobj->user_data.p;
    u32 *offsets = (u32 *)0x805561E4;
    u32 file_base = *(u32 *)0x804C6F00;

    *(s32 *)(ep + 0x18) = anim_id;
    gcAddAnimJointAll(effect_gobj, (AObjEvent32 **)(offsets[anim_id] + file_base), 0.0F);
    gcPlayAnimAll(effect_gobj);
}
#endif
#include "rmx.h"
