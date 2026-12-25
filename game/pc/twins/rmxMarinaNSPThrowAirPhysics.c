/* SRD twin of src/remix/callee/rmxMarinaNSPThrowAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ce801ef0f4b656e168b6f66e6add4c63a1b78f9fa38089d97d6c1b279dc316f1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaNSP.throw_air_physics_ (0x80568ECC), rmxMarinaNSPThrowAirPhysics from src/remix/verified/bulk086_marinansp_p2.c.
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
void rmxMarinaNSPThrowAirPhysics(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) != 0) {
        ((void (*)(GObj *))RMX_VS(0x80568EFC, ftRemixMarinaSpecialNAirThrowMovePhysics))(gobj);
    }
}
