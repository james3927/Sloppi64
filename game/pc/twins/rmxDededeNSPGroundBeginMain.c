/* SRD twin of src/remix/callee/rmxDededeNSPGroundBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ccbaf0ceddcf2fa2f3f14e1bfbbb5923aa8189e9eec152ae480b313ca29e21b1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): DededeNSP.ground_begin_main_ (0x8056CEC4), rmxDededeNSPGroundBeginMain from src/remix/verified/dedede_nsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDededeNSPGroundLoopInitial from src/remix/verified/bs_007_dededensp_ground_loop_initial.c, rmxDededeNSPAbsorbSetup from src/remix/verified/bulk037_dededensp_p0.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeNSPGroundLoopInitial srd_pull_rmxDededeNSPGroundBeginMain_rmxDededeNSPGroundLoopInitial
#define rmxDededeNSPAbsorbSetup srd_pull_rmxDededeNSPGroundBeginMain_rmxDededeNSPAbsorbSetup
#endif
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <mp/mpcommon.h>
#include <sys/objtypes.h>
void rmxDededeNSPGroundLoopInitial(GObj *gobj);
void rmxDededeNSPGroundBeginMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxDededeNSPGroundLoopInitial);
}

// ---- pulled in: rmxDededeNSPGroundLoopInitial from src/remix/verified/bs_007_dededensp_ground_loop_initial.c
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxDededeNSPAbsorbSetup(GObj *fighter_gobj);
void rmxDededeNSPGroundLoopInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    ftMainSetStatus(gobj, (*(s32 *)RMX_AT(fp, 8, fkind) == 0x40) ? 0xE8 : 0x16D, 0.0F, 1.0F, 0x824);
    ftKirbySpecialNGotoSetCatchParams(gobj);
    rmxDededeNSPAbsorbSetup(gobj);
    ftMainPlayAnimEventsAll(gobj);
}

// ---- pulled in: rmxDededeNSPAbsorbSetup from src/remix/verified/bulk037_dededensp_p0.c
extern u8 absorb_struct[]; RMX_XL(absorb_struct, sFTRemixDededeNSPAbsorbColl)
void rmxDededeNSPAbsorbSetup(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    volatile s32 frame_pad[8];

    (void)frame_pad[0];
    RMX_BS(volatile u8, fp, 0x018C, 0x04, ((volatile FTStruct *)fp)->is_reflect = 1);
    *(void *volatile *)RMX_AT(fp, 0x0850, special_coll) = absorb_struct;
}
