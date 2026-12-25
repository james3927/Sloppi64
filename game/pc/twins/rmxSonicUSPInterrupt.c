/* SRD twin of src/remix/callee/rmxSonicUSPInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1579b6286317c6a7b80e2a34948239d299ac20542f0c8c7d261e3a22b8f59271
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicUSP.interrupt_ (0x805603E8), rmxSonicUSPInterrupt from src/remix/verified/sonic_usp_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH35_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftmain.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH35_H_ */
sb32 rmxSonicUSPInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag1 != 0)
    {
        if (ftCommonAttackAirCheckInterruptCommon(fighter_gobj) != FALSE)
        {
            return TRUE;
        }

        return ftCommonJumpAerialCheckInterruptCommon(fighter_gobj);
    }

    return FALSE;
}
