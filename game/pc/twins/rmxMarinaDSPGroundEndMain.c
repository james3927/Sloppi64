/* SRD twin of src/remix/callee/rmxMarinaDSPGroundEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f59a85e9fe68893c0629fce8ead2a26177b5a4fb7cae58f9e0c726bdba88e82f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaDSP.ground_end_main_ (0x80569BB4), rmxMarinaDSPGroundEndMain from src/remix/verified/marina_dsp_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarinaDSPGroundPullInitial from src/remix/verified/bulk083_marinadsp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaDSPGroundPullInitial srd_pull_rmxMarinaDSPGroundEndMain_rmxMarinaDSPGroundPullInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH17_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
void rmxMarinaDSPGroundPullInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH17_H_ */
void rmxMarinaDSPGroundEndMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->input.pl.button_tap & B_BUTTON)
    {
        rmxMarinaDSPGroundPullInitial(fighter_gobj);
        return;
    }

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}

// ---- pulled in: rmxMarinaDSPGroundPullInitial from src/remix/verified/bulk083_marinadsp.c
#include <ft/fttypes.h>
#include <ft/ftparam.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_S16(fp, off) (*(s16 *)((u8 *)(fp) + (off)))
void rmxMarinaDSPGroundPullInitial(GObj *fighter_gobj)
{
    s32 action;
    s32 fgm_id;

    if (RMX_AMS(RMX_FP_S32, ftGetStruct(fighter_gobj), 0x0ADC, passive_vars, 0) == 0)
    {
        action = 0x103;
    }
    else
    {
        action = 0x102;
    }

    ftMainSetStatus(fighter_gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);

    if ((RMX_AM(RMX_FP_S16, ftGetStruct(fighter_gobj), 0x01BC, input.pl.button_hold) & RMX_AM(RMX_FP_S16, ftGetStruct(fighter_gobj), 0x01BA, input.button_mask_l)) != 0)
    {
        fgm_id = 0x43C;
    }
    else
    {
        fgm_id = 0x420;
    }
#ifdef PORT
    (void)func_800269C0_275C0((u16)fgm_id);
#else
    RMX_CF(0x800269C0, void (*)(s32), func_800269C0_275C0)(fgm_id);
#endif

    RMX_AM(RMX_FP_S32, ftGetStruct(fighter_gobj), 0x017C, motion_vars.flags.flag0) = 0;
}
