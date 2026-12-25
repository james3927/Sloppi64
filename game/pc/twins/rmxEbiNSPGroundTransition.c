/* SRD twin of src/remix/callee/rmxEbiNSPGroundTransition.c (callee twin, written by make_callee.py).
 * source-sha256-lf: af849659b36f917824837b9c5e165da354c37745f287dfbaff238906dd4c865b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiNSP.ground_transition_ (0x8057B224), rmxEbiNSPGroundTransition from src/remix/verified/bulk045_ebinsp_p2.c.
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
#ifdef PORT
#include "remix/remix_ram_image.h"
/* EbiNSP.cycle_length_table: five floats, from the player's ROM. */
#define cycle_length_table ((const f32 *)remix_ram_image_resolve(0x8057b554U))
#else
extern f32 cycle_length_table[];
#endif
void rmxEbiNSPGroundTransition(GObj *gobj, s32 target, s32 a2_in)
{
    f32 frame = 0.0F;
    s32 cur = ftGetStruct(gobj)->status_id;

    if ((cur != 230) && (a2_in != 230))
    {
        f32 mult = gobj->anim_frame / cycle_length_table[cur - 230];

        frame = (f32)(s32)(mult * cycle_length_table[target - 230]);
    }
    ftMainSetStatus(gobj, target, frame, 1.0F, 0x0802);
}
