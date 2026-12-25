/* SRD twin of src/remix/callee/rmxWolfUSPInitialAir.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c0440cd0d35b7fdc59f00b15b438e6e06c2299db6e3ee97e063a21bc7ba2e9f2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): WolfUSP.initial_air (0x80554268), rmxWolfUSPInitialAir from src/remix/verified/bulk155_wolfusp.c.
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
void rmxWolfUSPInitialAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0)
    {
        mpCommonSetFighterAir(fp);
    }
    ftMainSetStatus(fighter_gobj, 0xE3, 0.0F, 1.0F, 0);

    fp = ftGetStruct(fighter_gobj);

    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 1;

    RMX_BC(u8, fp, 0x18D, ~7, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));

    RMX_AM(RMX_FP_S32, fp, 0x4C, physics.vel_air.y) = *(s32 *)&fp->attr->gravity;
}
