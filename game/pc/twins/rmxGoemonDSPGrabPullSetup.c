/* SRD twin of src/remix/callee/rmxGoemonDSPGrabPullSetup.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 50f488c4f4a2fe5a460724d6ca4162f3874870dac7653c4f9270bedafd7313b9
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): GoemonDSP.grab_pull_setup_ (0x80571CF8), rmxGoemonDSPGrabPullSetup from src/remix/verified/bulk056_goemondsp_p2.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxGoemonDSPGrabPullSetup(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    RMX_CF(0x800E8098, void (*)(FTStruct *, s32), ftParamSetCaptureImmuneMask)(fp, 0x3F);
    fp = ftGetStruct(gobj);
    *(GObj **)RMX_AT(fp, 0x840, catch_gobj) = *(GObj **)RMX_AT(fp, 0x830, search_gobj);
}
