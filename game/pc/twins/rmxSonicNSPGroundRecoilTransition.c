/* SRD twin of pc/units/t9-10/rmxSonicNSPGroundRecoilTransition.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e1ee91fd61c70ecd1f11ad26d06bf42939d488c30918811040f54988e3b40c72
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SonicNSP.ground_recoil_transition_ (0x805600d8) from src/remix/verified/bulk207_sonic.c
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_SONIC_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxSonicNSPGroundRecoilTransition(GObj *gobj)
{
    FTStruct *fp;
    s32 kind;
    s32 action;
    volatile s32 stack_pad[12]; /* Original frame: 0x50 bytes. */

    (void)stack_pad[0];
    mpCommonSetFighterGround(RMX_AM(RMX_FP_PTR, gobj, 0x0084, user_data.p));
    fp = RMX_AM(RMX_FP_PTR, gobj, 0x0084, user_data.p);
    kind = RMX_AM(RMX_FP_S32, fp, 0x0008, fkind);
    if (kind == 8)
    {
        action = 0x163;
    }
    else if (kind == 0x30)
    {
        action = 0x163;
    }
    else
    {
        action = 0x102;
    }
    ftMainSetStatus(gobj, action, RMX_AM(RMX_SONIC_F32, gobj, 0x0078, anim_frame), 1.0F, 1);
}
