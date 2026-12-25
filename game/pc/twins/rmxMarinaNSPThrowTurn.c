/* SRD twin of src/remix/callee/rmxMarinaNSPThrowTurn.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4e1b53dffaf3f664fe2cc0621b7c18fa839dea702ff58a93feb8ca2e009b9bff
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaNSP.throw_turn_ (0x80568C80), rmxMarinaNSPThrowTurn from src/remix/verified/bulk086_marinansp_p1.c.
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
#ifdef PORT
/* Radians, rounded to single precision once, as the N64 routine has them. */
#define PI_RADIANS 3.14159265358979323846
#define HALF_TURN ((f32)PI_RADIANS)
#define QUARTER_TURN ((f32)(PI_RADIANS / 2.0))
#endif
void rmxMarinaNSPThrowTurn(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 timer = RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait);
    s32 lr;
    f32 f16;
    f32 f4;
#ifndef PORT
    volatile s32 pad[2];

    (void)pad[0];
#endif
    if (timer != 0) {
        lr = RMX_AM(RMX_FP_S32, fp, 0x0044, lr);
        timer = timer - 1;
        RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = timer;
#ifdef PORT
        /* Marina turns half a circle over eight ticks and ends a quarter turn from the camera, on the side she faces. */
        f16 = HALF_TURN;
        f4 = (lr == 1) ? QUARTER_TURN : -QUARTER_TURN;
#else
        if (lr == 1) {
            f16 = *(f32 *)0x8018C230;
            f4 = *(f32 *)0x8018C234;
        } else {
            f16 = *(f32 *)0x8018C238;
            f4 = *(f32 *)0x8018C23C;
        }
#endif
        DObjGetStruct(gobj)->rotate.vec.f.y = f4 - (((f32)timer / 8.0F) * f16);
    }
}
