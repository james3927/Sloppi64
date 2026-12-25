/* SRD twin of src/remix/callee/rmxPianoUSPAirControl.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4f355495ceb796b3710b6d537dfc1abbe6276aca471df20e274bb691b0da93f7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PianoUSP.air_control_ (0x80551BB8), rmxPianoUSPAirControl from src/remix/verified/rc_80551bb8_pianousp_air_control.c.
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
void rmxPianoUSPAirControl(FTStruct *fp, FTAttributes *attr)
{
    f32 accel = *(f32 *)(RMX_AT(attr, 0x4C, air_accel));
    f32 clamp = *(f32 *)(RMX_AT(attr, 0x50, air_speed_max_x));

    if (*(u32 *)(RMX_AT(fp, 0x184, motion_vars.flags.flag2)) == 3)
    {
        accel = 0.01495361328125f;
    }
    RMX_CF(0x800D8FC8, void (*)(FTStruct *, s32, f32, f32), ftPhysicsClampAirVelXStickRange)(fp, 8, accel, clamp);
}
