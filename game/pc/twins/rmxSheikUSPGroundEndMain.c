/* SRD twin of src/remix/callee/rmxSheikUSPGroundEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: aeeb171c83562c406f4fe08f44e6f2f94c29768ed08dfdec5d6492641bcd8eb1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SheikUSP.ground_end_main_ (0x80565648), rmxSheikUSPGroundEndMain from src/remix/verified/bulk127_sheikusp_p1.c.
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_S_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
void rmxSheikUSPGroundEndMain(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    u8 bits = RMX_BR(u8, fp, 0x18D) & 0xFE;

    if (RMX_AM(RMX_S_S32, fp, 0x0184, motion_vars.flags.flag2) != 0)
    {
        bits = bits | 1;
    }
    RMX_BW(u8, fp, 0x18D, bits); /* end_invisibility_ */
    ftAnimEndSetWait(gobj);
}
