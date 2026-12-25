/* SRD twin of src/remix/callee/rmxMarinaNSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: fb69932c32f148036a3ac3ecfc07a2805ca56b5e7389b80516398c74a32757d1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarinaNSP.ground_initial_ (0x80568888), rmxMarinaNSPGroundInitial from src/remix/verified/bulk085_marinansp.c.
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
void rmxMarinaNSPGroundInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 char_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    s32 action_id;

    if (char_id == 8)
    {
        action_id = 0x17F;
    }
    else if (char_id == 0x30)
    {
        action_id = 0x17F;
    }
    else
    {
        action_id = 0xE1;
    }
    
    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, 0);
    ftYoshiSpecialNSetCatchParams(fp, (void (*)(GObj *))RMX_VS(0x8056898C, ftRemixMarinaSpecialNGroundPullSetStatus));
    ftMainPlayAnimEventsAll(fighter_gobj);
    
    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
}
