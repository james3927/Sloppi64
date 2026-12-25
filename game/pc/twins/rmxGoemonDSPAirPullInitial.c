/* SRD twin of src/remix/callee/rmxGoemonDSPAirPullInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 189105803f869ee364f5f4bedadb2eee0da0d82c78ae711b42b4bcf476423071
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonDSP.air_pull_initial_ (0x80571A18), rmxGoemonDSPAirPullInitial from src/remix/verified/bulk056_goemondsp_p1.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxGoemonDSPGrabPullSetup from src/remix/verified/bulk056_goemondsp_p2.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonDSPGrabPullSetup srd_pull_rmxGoemonDSPAirPullInitial_rmxGoemonDSPGrabPullSetup
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxGoemonDSPGrabPullSetup(GObj *gobj);
void rmxGoemonDSPAirPullInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    ftMainSetStatus(gobj, 0xF5, (f32)RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1), 1.0F, 2);
    ftMainPlayAnimEventsAll(gobj);
    rmxGoemonDSPGrabPullSetup(gobj);
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x48, physics.vel_air.x) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x4C, physics.vel_air.y) = 0;
#ifdef PORT
    func_800269C0_275C0(0x13);
#else
    RMX_CF(0x800269C0, void (*)(u32), func_800269C0_275C0)(0x13);
#endif
}

// ---- pulled in: rmxGoemonDSPGrabPullSetup from src/remix/verified/bulk056_goemondsp_p2.c
void rmxGoemonDSPGrabPullSetup(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    RMX_CF(0x800E8098, void (*)(FTStruct *, s32), ftParamSetCaptureImmuneMask)(fp, 0x3F);
    fp = ftGetStruct(gobj);
    *(GObj **)RMX_AT(fp, 0x840, catch_gobj) = *(GObj **)RMX_AT(fp, 0x830, search_gobj);
}
