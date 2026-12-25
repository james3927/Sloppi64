/* SRD twin of src/remix/callee/rmxSonicDSPAirJumpInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d03b301edf0e60ca989d427675e7b3ff8efdd4f1489e6814a1f875cc2abdcc2a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.air_jump_initial_ (0x805612E4), rmxSonicDSPAirJumpInitial from src/remix/verified/bulk138_sonicdsp.c.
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxSonicDSPAirJumpInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    mpCommonSetFighterAir(ftGetStruct(fighter_gobj));
    ftMainSetStatus(fighter_gobj, 0xFB, 0.0F, 1.0F, 0);

    fp = ftGetStruct(fighter_gobj);

    RMX_AM(RMX_FP_S32, fp, 0x4C, physics.vel_air.y) = (RMX_AM(RMX_FP_S32, fp, 0x8, fkind) == 0x3D) ? 0x42960000 : 0x42780000;

    efManagerDustHeavyDoubleMakeEffect(RMX_AM(RMX_FP_PTR, fp, 0x78, coll_data.p_translate), 1, 1.0F);
}
