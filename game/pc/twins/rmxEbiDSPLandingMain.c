/* SRD twin of src/remix/callee/rmxEbiDSPLandingMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 852f39d84cdff20002cb672fa0089080de534f79c6868a606d55b73d0834aeec
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiDSP.landing_main_ (0x8057BB18), rmxEbiDSPLandingMain from src/remix/verified/bulk044_ebidsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxEbiDSPBeginRecoil srd_pull_rmxEbiDSPLandingMain_rmxEbiDSPBeginRecoil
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
extern void rmxEbiDSPBeginRecoil(GObj *fighter_gobj);
#ifndef RMX_FP_U8
#endif
void rmxEbiDSPLandingMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxEbiDSPBeginRecoil);
}
void rmxEbiDSPBeginRecoil(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0x014C, ga) == 0)
    {
        RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) = 1;
        mpCommonSetFighterAir(fp);
    }

    ftMainSetStatus(fighter_gobj, 0xF2, 0.0F, 1.0F, 0);

    fp = ftGetStruct(fighter_gobj);
    RMX_AM(RMX_FP_S32, fp, 0x004C, physics.vel_air.y) = 0x42D00000;
}
