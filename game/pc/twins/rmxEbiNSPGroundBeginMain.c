/* SRD twin of src/remix/callee/rmxEbiNSPGroundBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9c60398101f3c398eacd4d62e3a8152729b65f8ba9593aae87cee1f39842de34
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): EbiNSP.ground_begin_main_ (0x8057B01C), rmxEbiNSPGroundBeginMain from src/remix/verified/ebi_nsp_ground_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxEbiNSPGroundEndInitial from src/remix/verified/bulk045_ebinsp_p1.c, rmxEbiNSPGroundWaitInitial from src/remix/verified/bulk045_ebinsp_p1.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxEbiNSPGroundEndInitial srd_pull_rmxEbiNSPGroundBeginMain_rmxEbiNSPGroundEndInitial
#define rmxEbiNSPGroundWaitInitial srd_pull_rmxEbiNSPGroundBeginMain_rmxEbiNSPGroundWaitInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH43_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <PR/os.h>
#include <PR/gu.h>
void rmxEbiNSPGroundWaitInitial(GObj *gobj);
void rmxEbiNSPGroundEndInitial(GObj *gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH43_H_ */
void rmxEbiNSPGroundBeginMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Check if moveset script has opened the decision window (temp variable 2 / flag1) */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        /* If B button is held, transition to charge wait state */
        if (fp->input.pl.button_hold & B_BUTTON)
        {
            rmxEbiNSPGroundWaitInitial(fighter_gobj);
        }
        else
        {
            /* B button released: transition to projectile/attack release state */
            rmxEbiNSPGroundEndInitial(fighter_gobj);
        }
    }
}

// ---- pulled in: rmxEbiNSPGroundEndInitial from src/remix/verified/bulk045_ebinsp_p1.c
#include <ft/ftparam.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include "rmx.h"
#define RMX_E_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
void rmxEbiNSPGroundEndInitial(GObj *gobj)
{
    s32 kind = RMX_AM(RMX_E_S32, ftGetStruct(gobj), 0x0008, fkind);
    s32 action = 235;

    if ((kind == 8) || (kind == 0x30))
    {
        action = 423;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
}

// ---- pulled in: rmxEbiNSPGroundWaitInitial from src/remix/verified/bulk045_ebinsp_p1.c
void rmxEbiNSPGroundWaitInitial(GObj *gobj)
{
    s32 kind = RMX_AM(RMX_E_S32, ftGetStruct(gobj), 0x0008, fkind);
    s32 action = 230;

    if ((kind == 8) || (kind == 0x30))
    {
        action = 418;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0x0800);
    ftMainPlayAnimEventsAll(gobj);
}
