/* SRD twin of src/remix/callee/rmxSheikNSPNeedleMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e0e6a14024157b52bea0946eebbada5f7aea0c230a139cc292cfa32bec2ff495
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SheikNSP.needle_main_ (0x80566654), rmxSheikNSPNeedleMain from src/remix/verified/bulk124_sheiknsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#include "rmx.h"
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define needle_properties_struct ((f32 *)RMX_RA(0x80566710))
s32 rmxSheikNSPNeedleMain(GObj *weapon_gobj)
{
    void *wp = RMX_AM(RMX_FP_PTR, weapon_gobj, 0x84, user_data.p);

    if (RMX_CF(0x80167FE8, s32 (*)(void *), wpMainDecLifeCheckExpire)(wp) != 0)
    {
        f32 *pos = (f32 *)RMX_AT(DObjGetStruct(weapon_gobj), 0x1C, translate.vec.f);

        RMX_CF(0x800FF648, void (*)(f32 *, f32), efManagerDustExpandSmallMakeEffect)(pos, 1.0F);

        return 1;
    }

    RMX_CF(0x80168088, void (*)(void *, f32, f32), wpMainApplyGravityClampTVel)(
        wp,
        needle_properties_struct[3],
        needle_properties_struct[1]
    );

    return 0;
}
