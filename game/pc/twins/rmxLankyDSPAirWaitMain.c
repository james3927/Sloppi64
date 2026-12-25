/* SRD twin of src/remix/callee/rmxLankyDSPAirWaitMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 14dd855a15bf0ac23e387609970bbb77783b46695dabfcbb4faa47413676b134
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyDSP.air_wait_main_ (0x8058A09C), rmxLankyDSPAirWaitMain from src/remix/verified/lanky_dsp_air_wait_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxLankyDSPEndInitial from src/remix/verified/bulk073_lankydsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxLankyDSPEndInitial srd_pull_rmxLankyDSPAirWaitMain_rmxLankyDSPEndInitial
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftfox/ftfoxfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include <math.h>
#define LANKY_DSP_STICK_DOWN_THRESHOLD          (-39)
void rmxLankyDSPEndInitial(GObj *fighter_gobj);
#ifdef PORT
extern void ftRemixLankyDSPCancelSetStatus(GObj *, sb32);
static void rmxLankyDSPCancelInitial(GObj *g, sb32 jump)
{
    ftRemixLankyDSPCancelSetStatus(g, jump);
}
#else
extern void rmxLankyDSPCancelInitial(GObj *fighter_gobj, sb32 jumpsquat_flag);
#endif
void rmxLankyDSPAirWaitMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 stick_y = fp->input.pl.stick_range.y;
    u16 buttons = fp->input.pl.button_tap;

    /* 1. Down Special end check: down stick + B button exits handstand */
    if ((stick_y < LANKY_DSP_STICK_DOWN_THRESHOLD) && (buttons & B_BUTTON))
    {
        rmxLankyDSPEndInitial(fighter_gobj);
        return;
    }

    /* 2. Cancel check: A or B button cancels handstand into DSPCancel */
    if (buttons & (B_BUTTON | A_BUTTON))
    {
        rmxLankyDSPCancelInitial(fighter_gobj, FALSE);
        return;
    }

    /* 3. Aerial jump check: check if mid-air jump was input */
    ftCommonJumpAerialCheckInterruptCommon(fighter_gobj);
}

// ---- pulled in: rmxLankyDSPEndInitial from src/remix/verified/bulk073_lankydsp.c
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_LDSP_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxLankyDSPEndInitial(GObj *fighter_gobj)
{
    GObj *volatile saved_gobj = fighter_gobj;
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;
    union
    {
        u32 u;
        f32 f;
    } boost;
    volatile s32 pad[4];

    /* Keep the saved object in memory and pad the original 0x30 frame. */
    (void)pad[0];
    if (RMX_AM(RMX_FP_S32, fp, 0x014C, ga) == 0)
    {
        status_id = 0xED;
    }
    else
    {
        status_id = 0xF8;
    }
    boost.u = 0x41800000 | (RMX_AM(RMX_FP_U32, fp, 0x0044, lr) & 0x80000000);
    RMX_AM(RMX_LDSP_F32, fp, 0x0048, physics.vel_air.x) = RMX_AM(RMX_LDSP_F32, fp, 0x0048, physics.vel_air.x) + boost.f;
    RMX_AM(RMX_LDSP_F32, fp, 0x004C, physics.vel_air.y) = RMX_AM(RMX_LDSP_F32, fp, 0x004C, physics.vel_air.y) * 0.375F;

    /* The fifth argument is explicitly zero at 0x10(sp). */
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(saved_gobj);

    /* Preserve both otherwise-unused object/struct reloads after the call. */
    (void)*(FTStruct *volatile *)RMX_AT(saved_gobj, 0x0084, user_data.p);
    (void)*(FTStruct *volatile *)RMX_AT(saved_gobj, 0x0084, user_data.p);
}
