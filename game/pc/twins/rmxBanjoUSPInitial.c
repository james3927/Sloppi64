/* SRD twin of src/remix/callee/rmxBanjoUSPInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9fc7087c8c85282c995fccd0226691b98136106ce6e4014e509cddee6e82a2c6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): BanjoUSP.initial_ (0x80578570), rmxBanjoUSPInitial from src/remix/verified/bulk006_banjousp.c.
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
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxBanjoUSPInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0)
    {
        RMX_FWMA(RMX_FP_S32, s32, fp, 0xB2C, srdBsrBanjoUSPIsGrounded, 4) = 1;
        mpCommonSetFighterAir((void *)fp);
    }
    else
    {
        RMX_FWMA(RMX_FP_S32, s32, fp, 0xB2C, srdBsrBanjoUSPIsGrounded, 4) = 0;
    }

    *(void (**)(GObj *))RMX_AT(fp, 0xA0C, proc_status) = (void (*)(GObj *))RMX_VS(0x801605FC, ftCaptainSpecialHiProcStatus);

    ftMainSetStatus(gobj, 0xEF, 0.0F, 1.0F, 0);

    fp = ftGetStruct(gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
    RMX_FWMA(RMX_FP_S32, u16, fp, 0xB18, srdBsrBanjoUSPButtonPressBuffer, 2) = 0;

    ftMainPlayAnimEventsAll(gobj);
}
