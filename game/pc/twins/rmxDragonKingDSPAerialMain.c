/* SRD twin of src/remix/callee/rmxDragonKingDSPAerialMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: accdbb68027534554d4fb347d2df821237d2223e0077f97c4024a903c8a0aca0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingDSP.aerial_main_ (0x8057DE1C), rmxDragonKingDSPAerialMain from src/remix/verified/dedede_dragonking_special_anim_end.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDragonKingDSPLoopInitial from src/remix/verified/bulk039_dragonkingdsp_r3.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDragonKingDSPLoopInitial srd_pull_rmxDragonKingDSPAerialMain_rmxDragonKingDSPLoopInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH29_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftanimend.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <gm/gmdef.h>
#include <PR/os.h>
void rmxDragonKingDSPLoopInitial(GObj *gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH29_H_ */
void rmxDragonKingDSPAerialMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxDragonKingDSPLoopInitial);
}

// ---- pulled in: rmxDragonKingDSPLoopInitial from src/remix/verified/bulk039_dragonkingdsp_r3.c
#include <ft/fttypes.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxDragonKingDSPLoopInitial(GObj *gobj)
{
    FTStruct *fp;

    ftMainSetStatus(gobj, 0x00E7, 0.0F, 1.0F, 1);
    ftMainPlayAnimEventsAll(gobj);

    fp = ftGetStruct(gobj);
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
}
