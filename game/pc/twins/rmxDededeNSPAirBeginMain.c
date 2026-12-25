/* SRD twin of src/remix/callee/rmxDededeNSPAirBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f4710b9d2543f220f7db0392db6b2f2ac80dafc2a85ac558f344cacfdef9e902
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): DededeNSP.air_begin_main_ (0x8056CEE4), rmxDededeNSPAirBeginMain from src/remix/verified/dedede_nsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDededeNSPAirLoopInitial from src/remix/verified/bs_008_dededensp_air_loop_initial.c, rmxDededeNSPAbsorbSetup from src/remix/verified/bulk037_dededensp_p0.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeNSPAirLoopInitial srd_pull_rmxDededeNSPAirBeginMain_rmxDededeNSPAirLoopInitial
#define rmxDededeNSPAbsorbSetup srd_pull_rmxDededeNSPAirBeginMain_rmxDededeNSPAbsorbSetup
#endif
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <mp/mpcommon.h>
#include <sys/objtypes.h>
void rmxDededeNSPAirLoopInitial(GObj *gobj);
void rmxDededeNSPAirBeginMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxDededeNSPAirLoopInitial);
}

// ---- pulled in: rmxDededeNSPAirLoopInitial from src/remix/verified/bs_008_dededensp_air_loop_initial.c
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
void rmxDededeNSPAirLoopInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    ftMainSetStatus(gobj, (*(s32 *)RMX_AT(fp, 8, fkind) == 0x40) ? 0xF1 : 0x175, 0.0F, 1.0F, 0x824);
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
