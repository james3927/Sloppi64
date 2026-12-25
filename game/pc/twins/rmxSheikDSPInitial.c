/* SRD twin of src/remix/callee/rmxSheikDSPInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ee689228686e2b208652163d347f34c175f6fc461a70f3d8b742ddbde4408541
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SheikDSP.initial_ (0x80566740), rmxSheikDSPInitial from src/remix/verified/bulk121_sheikdsp.c.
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
extern void dsp_on_hit_(void); RMX_XL(dsp_on_hit_, ftRemixSheikDSPOnHit)
void rmxSheikDSPInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0)
    {
        mpCommonSetFighterAir(fp);
    }
    ftMainSetStatus(fighter_gobj, 0xF0, 0.0F, 1.0F, 0);

    fp = ftGetStruct(fighter_gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0xADC, passive_vars.mario.is_expend_tornado) == 0)
    {
        RMX_AM(RMX_FP_U32, fp, 0x4C, physics.vel_air.y) = 0x42480000;
    }
    RMX_AM(RMX_FP_S32, fp, 0xADC, passive_vars.mario.is_expend_tornado) = 1;
    *(void **)RMX_AT(fp, 0x9EC, proc_damage) = (void *)dsp_on_hit_;
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 1;
    RMX_BC(u8, fp, 0x18D, ~7, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
}
