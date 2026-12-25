/* SRD twin of src/remix/callee/rmxPeachFloatInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0ccfa6f3328ad35afad6d0aca9ca4408d2a7ca5c52565f49eaf29aaf2a3d085a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachFloat.initial_ (0x80582FC0), rmxPeachFloatInitial from src/remix/verified/bulk104_peachfloat.c.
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
void rmxPeachFloatInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0xDE, 0.0F, 1.0F, 0);

    fp = ftGetStruct(fighter_gobj);

    *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) = 0.25F * *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) + 24.0F /* asm 0x80582fe8: lui at,0x3e80 (0.25) */;
}
