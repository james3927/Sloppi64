/* SRD twin of src/remix/callee/rmxConkerDSPInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 86a019698d2f5d89f2e8641dc02f2370d5448140280b5c174d4e7d1e11f6b7c5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): ConkerDSP.initial_ (0x80556FB0), rmxConkerDSPInitial from src/remix/verified/bulk200_conker.c.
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
void rmxConkerDSPInitial(GObj *volatile gobj)
{
    FTStruct *fp = *(void **)RMX_AT(gobj, 0x84, user_data.p);
    s32 status_id = 0xEC;

    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_FWMO(RMX_FP_S32, s32, fp, 0xB20, 0x0B18) = 0x14;
    RMX_FWMO(RMX_FP_S32, s32, fp, 0xB28, 0x0B1C) = 0;
    if (RMX_FWM(RMX_FP_S32, s32, fp, 0xADC) != 0)
    {
        status_id = 0xEF;
    }

    /* Target the 0x28 frame, with fp at 0x24 and gobj in its argument home.
     * The zero fifth argument occupies 0x10(sp), and 1.0F is 0x3F800000. */
    ftMainSetStatus(gobj, status_id, 0.0F, 1.0F, 0);
    RMX_BS(u8, fp, 0x192, 0x80, (fp->is_special_interrupt = 1));
    ftMainPlayAnimEventsAll(gobj);
}
