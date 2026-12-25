/* SRD twin of src/remix/callee/rmxLankyUSPEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 59b9fff9208b2eed27f21f936c435447e3442dd19dbee619c87133b4b0e4456c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.end_main_ (0x80589650), rmxLankyUSPEndMain from src/remix/verified/bs_030_lankyusp_end_main.c.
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
void rmxLankyUSPEndMain(GObj *gobj)
{
    if (*(f32 *)(RMX_AT(gobj, 0x78, anim_frame)) <= 0.0F)
    {
        ftCommonFallSpecialSetStatus(gobj, 1.0F, 0, 1, 0, 0.375F, 0);
    }
}
