/* SRD twin of pc/units/t9-10/rmxSonicNSPIsSuperSonic.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 27bc8e365165baa2d5ee3479ed8b6beae9c4b684ed9cd2e82cf40857f75f817b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SonicNSP.is_super_sonic (0x8055f4d8) from src/remix/verified/bulk207_sonic.c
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
s32 rmxSonicNSPIsSuperSonic(FTStruct *fp)
{
    s32 kind = RMX_AM(RMX_FP_S32, fp, 0x0008, fkind);

    if (kind == 8 || kind == 0x30)
    {
        return *(s8 *)(RMX_AT(fp, 0x0980, modelpart_status[2].modelpart_id_base)) == 0x2F;
    }
    return kind == 0x3D;
}
