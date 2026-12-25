/* SRD twin of src/remix/callee/rmxMarinaNSPThrowAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d47bdf5e6f96faa73f80c2b440b1bb4a663307ca93e5275bb07174170bd9c89c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaNSP.throw_air_collision_ (0x805690B0), rmxMarinaNSPThrowAirCollision from src/remix/verified/bulk087_marinansp_p1.c.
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
/* The asm caller tests v0 after 0x800DE934. Its epilogue preserves
 * mpCommonProcFighterLanding's return, which the C wrapper discards. */
#ifdef PORT
#define MARINA_THROW_LANDED(gobj) mpCommonProcFighterLanding((gobj), mpCommonSetFighterWaitOrLanding)
#else
#define MARINA_THROW_LANDED(gobj) RMX_CF(0x800DE934, s32 (*)(GObj *), mpCommonProcFighterWaitOrLanding)(gobj)
#endif
void rmxMarinaNSPThrowAirCollision(GObj *gobj)
{
    if (MARINA_THROW_LANDED(gobj) != 0) {
        RMX_CF(0x80149AC8, void (*)(GObj *), ftCommonCatchCaptureSetStatusRelease)(gobj);
    }
}
