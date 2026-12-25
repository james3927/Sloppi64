/* SRD twin of src/remix/callee/rmxPeachFloatMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d33524eaca6c58bce8f957cd49ece2151a87d15ed65fb83b44352d4ea929a619
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachFloat.main_ (0x80583014), rmxPeachFloatMain from src/remix/verified/peach_float_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH43_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH43_H_ */
void rmxPeachFloatMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* If float timer has reached terminal tick (1), transition to falling */
    if (RMX_AM(RMX_FP_S32, fp, 0x0ADC, passive_vars.mario.is_expend_tornado) == 1)
    {
        ftCommonFallSetStatus(fighter_gobj);
    }
}
