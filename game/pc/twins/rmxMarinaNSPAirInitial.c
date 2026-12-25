/* SRD twin of src/remix/callee/rmxMarinaNSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2b05cfea9f9718baca97a60c19019f0335a7fdaf5f72507b50c9cdc3c39a4ff2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaNSP.air_initial_ (0x80568904), rmxMarinaNSPAirInitial from src/remix/verified/bulk085_marinansp.c.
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
#define RMX_FP_U8(fp, off) (*(u8 *)((u8 *)(fp) + (off)))
void rmxMarinaNSPAirInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 char_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    s32 action_id;

    if (char_id == 8)
    {
        action_id = 0x184;
    }
    else if (char_id == 0x30)
    {
        action_id = 0x184;
    }
    else
    {
        action_id = 0xE6;
    }
    
    ftMainSetStatus(fighter_gobj, action_id, 0.0F, 1.0F, 0);
    ftYoshiSpecialNSetCatchParams(fp, (void (*)(GObj *))RMX_VS(0x80568A04, ftRemixMarinaSpecialNAirPullSetStatus));
    ftMainPlayAnimEventsAll(fighter_gobj);
    
    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
#ifdef PORT
    RMX_BC(u8, fp, 0x18D, ~7, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
#else
    RMX_BW(u8, fp, 0x18D, (u8)((u32)fp & 7U));
#endif
}
