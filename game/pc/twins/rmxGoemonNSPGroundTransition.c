/* SRD twin of pc/callee/rmxGoemonNSPGroundTransition.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6648b1df1cc2b47306f469976b174c5ea03bc90bd50da016218348156fe63761
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.ground_transition_ (0x805708E0), rmxGoemonNSPGroundTransition from src/remix/verified/bulk059_goemonnsp_p0.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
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
#define RMX_G_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
/* ground_interrupt_ never sets a2, so the asm's a2 test reads whatever the interrupt dispatcher left there. On the
 * console that is never the wait status: BSR's port (target == wait falls through to the scaled start frame) syncs on
 * real matches, while this test fed a2 = target (the t9 shim) restarted the wait cycle at frame 0 and desynced the
 * rng (ship gate cluster A, 14 replays, Goemon NSP wait / back walk). The PC treats the stale a2 as not the wait. */
#ifdef PORT
#define RMX_GOEMON_STALE_A2_IS_WAIT(a2) ((void)(a2), 0)
#else
#define RMX_GOEMON_STALE_A2_IS_WAIT(a2) ((a2) == 0xE6)
#endif
void rmxGoemonNSPGroundTransition(GObj *gobj, s32 arg1, s32 arg2)
{
    FTStruct *fp;
    f32 current_frame;
    f32 current_cycle_length;
    f32 target_cycle_length;
    f32 multiplier;
    f32 starting_frame_f;
    s32 current_action;
    s32 starting_frame;
    f32 *cycle_length_table;

    current_frame = gobj->anim_frame;
    cycle_length_table = (f32 *)RMX_RA(0x80570D1C);
    fp = ftGetStruct(gobj);
    current_action = RMX_AM(RMX_G_S32, fp, 0x24, status_id);

    if (current_action == 0xE6)
    {
        starting_frame = 0;
    }
    else if (RMX_GOEMON_STALE_A2_IS_WAIT(arg2)) /* the asm tests a2 here (stale register), not a1 */
    {
        starting_frame = 0;
    }
    else
    {
        current_cycle_length = cycle_length_table[current_action - 0xE6];
        target_cycle_length = cycle_length_table[arg1 - 0xE6];
        multiplier = current_frame / current_cycle_length;
        starting_frame_f = multiplier * target_cycle_length;
        starting_frame = (s32)starting_frame_f;
    }

    ftMainSetStatus(gobj, arg1, (f32)starting_frame, 1.0F, 0x802);
}
