/* SRD twin of src/remix/callee/rmxSSonicUSPAirEndInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 218ff698cb608510abb0e48714784b9da46dafd80dac1636475cecf4f145852a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SSonicUSP.air_end_interrupt_ (0x80561B2C), rmxSSonicUSPAirEndInterrupt from src/remix/verified/bs_002_ssonicusp_air_end_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#define fp (*(FTStruct **)RMX_AT(gobj, 0x84, user_data.p))
void rmxSSonicUSPAirEndInterrupt(GObj *gobj)
{
    if (*(s32 *)RMX_AT(fp, 0x180, motion_vars.flags.flag1) != 0)
    {
        ftCommonJumpProcInterrupt(gobj);
    }
}
#undef fp
