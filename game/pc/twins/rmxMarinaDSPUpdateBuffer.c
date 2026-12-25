/* SRD twin of src/remix/callee/rmxMarinaDSPUpdateBuffer.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4da1b0cbca4780ef53ca13a1a277cbd1dd1f09ccf4c09a8862d3bf9827d2f096
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaDSP.update_buffer_ (0x80569D4C), rmxMarinaDSPUpdateBuffer from src/remix/verified/bulk083_marinadsp.c.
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
#define RMX_FP_S16(fp, off) (*(s16 *)((u8 *)(fp) + (off)))
void rmxMarinaDSPUpdateBuffer(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) < 0)
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) = 0;
    }
    else if ((RMX_AM(RMX_FP_S16, fp, 0x01BE, input.pl.button_tap) & 0x4000) != 0)
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) = 1;
    }
}
