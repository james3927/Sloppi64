/* SRD twin of pc/units/t9-10/rmxSonicNSPMoveInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0ba89cc2fec7fde5a02a9d05469a5e39dd9de1dba0009669334b81969cac9cea
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SonicNSP.move_initial_ (0x8055f9f8) from src/remix/verified/bulk139_sonicnsp_p1.c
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxSonicNSPMoveInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 kind = RMX_AM(RMX_FP_S32, fp, 0x0008, fkind);
    s32 action;
    union { f32 f; u32 u; } ang;
    volatile s32 pad[4];

    (void)pad[0];
    if ((kind == 8) || (kind == 0x30)) {
        if (*(s8 *)(RMX_AT(fp, 0x0980, modelpart_status[2].modelpart_id_base)) != 0x2F) {
            action = 0x15F;
        } else {
            action = 0x1C8;
        }
    } else {
        action = 0xFE;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    ang.u = 0xBEBBA861;
    RMX_FWM(RMX_FP_U32, u32, fp, 0x0B20) = 0xBEBBA861;
    *(f32 *)(RMX_BYTE_PTR(DObj, *(u8 **)(RMX_AT((*(GObj **)(RMX_AT(fp, 4, fighter_gobj))), 0x74, obj)), 0x38, rotate.vec.f.z)) = (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr) * ang.f;
    RMX_FWM(RMX_FP_S32, s32, fp, 0x0B28) = 12;
}
