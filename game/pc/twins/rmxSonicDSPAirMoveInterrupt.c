/* SRD twin of src/remix/callee/rmxSonicDSPAirMoveInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fbd399f1706271f649ef0e9774d714ffe8e1097f891f4d0a129d8d46afea14f2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SonicDSP.air_move_interrupt_ (0x805610CC), rmxSonicDSPAirMoveInterrupt from src/remix/verified/bs_001_sonicdsp_air_move_interrupt.c.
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
void rmxSonicDSPAirMoveInterrupt(GObj *gobj)
{
    if (*(s32 *)RMX_AT(fp, 0x184, motion_vars.flags.flag2) != 0)
    {
        ftCommonJumpProcInterrupt(gobj);
    }
}
#undef fp
