/* SRD twin of src/remix/callee/rmxPianoDSPCmdThrowHide.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b201b1819da9adfec2d6769e1d5e8ecde9e2754b81a7d93a2985cc701434cfd5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoDSP.cmd_throw_hide_ (0x80552318), rmxPianoDSPCmdThrowHide from src/remix/verified/piano_dsp_cmd_throw_hide.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH53_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH53_H_ */
void rmxPianoDSPCmdThrowHide(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Check animation trigger flag for swallow/bite frame */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        /* 2. Check if a victim fighter is currently captured */
        if (fp->catch_gobj != NULL)
        {
            FTStruct *victim_fp = ftGetStruct(fp->catch_gobj);

            /* 3. Render captured victim invisible while inside the piano */
            victim_fp->is_invisible = TRUE;
        }
    }
}
