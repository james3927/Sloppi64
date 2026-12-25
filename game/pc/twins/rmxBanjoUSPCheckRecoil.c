/* SRD twin of src/remix/callee/rmxBanjoUSPCheckRecoil.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 852a907a7b8538f90e9f4f4be11f2a2b6482561003358633cceed69f82cc22da
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoUSP.check_recoil_ (0x805789A0), rmxBanjoUSPCheckRecoil from src/remix/verified/bulk006_banjousp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxBanjoUSPBeginRecoil from src/remix/verified/w3_8057869c_banjousp_begin_recoil.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxBanjoUSPBeginRecoil srd_pull_rmxBanjoUSPCheckRecoil_rmxBanjoUSPBeginRecoil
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxBanjoUSPBeginRecoil(GObj *fighter_gobj);
void rmxBanjoUSPCheckRecoil(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) != 0)
    {
        rmxBanjoUSPBeginRecoil(gobj);

        fp = ftGetStruct(gobj);
        RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;

        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = -20.0F * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
        *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) = 48.0F;
    }
}

// ---- pulled in: rmxBanjoUSPBeginRecoil from src/remix/verified/w3_8057869c_banjousp_begin_recoil.c
void rmxBanjoUSPBeginRecoil(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->ga == nMPKineticsGround)
    {
        mpCommonSetFighterAir(fp);
    }
    ftMainSetStatus(fighter_gobj, 0xF2, 0.0F, 1.0F, 3);
}
