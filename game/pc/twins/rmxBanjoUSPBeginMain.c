/* SRD twin of src/remix/callee/rmxBanjoUSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 05a032bbf7c91b9db0dd4f24f0767137a9dcb912388fd5a3133cfcdff21653be
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoUSP.begin_main_ (0x80578784), rmxBanjoUSPBeginMain from src/remix/verified/banjo_usp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxBanjoUSPTransitionAttack srd_pull_rmxBanjoUSPBeginMain_rmxBanjoUSPTransitionAttack
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH50_H_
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
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define BANJO_ACTION_USP_ATTACK                 240 /* 0x00F0: Banjo Up Special Attack */
#define BANJO_USP_FRAME_ATTACK_THRESHOLD        10.0F   /* Frame threshold before B attack can trigger */
#define BANJO_USP_BEGIN_LANDING_FSM             2.0F    /* Landing lag factor: 0x40000000 */
#define BANJO_USP_ATTACK_STATUS_FLAGS           (FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HIT) /* 0x0003 */
#define BANJO_B_PRESSED_HIGH_BYTE               0x40    /* High byte of B_BUTTON (0x4000) */
void rmxBanjoUSPTransitionAttack(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH50_H_ */
void rmxBanjoUSPTransitionAttack(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Reset temporary moveset status variables */
    fp->motion_vars.flags.flag0 = 0;
    fp->motion_vars.flags.flag1 = 0;
    fp->motion_vars.flags.flag2 = 0;

    /* Transition to Up Special Attack state: preserve color animation and hitboxes (0x0003) */
    ftMainSetStatus(
        fighter_gobj,
        BANJO_ACTION_USP_ATTACK,
        0.0F,
        1.0F,
        BANJO_USP_ATTACK_STATUS_FLAGS);

    /* Advance animation events */
    ftMainPlayAnimEventsAll(fighter_gobj);

    /* Initialize launch trajectory following Fox FireFox archetype (0x8015BFBC) */
    ftFoxSpecialHiHoldInitStatusVars(fighter_gobj);
}
void rmxBanjoUSPBeginMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    u32 button_press_buffer;

    /* Accumulate button tap inputs into buffer at 0x0B18 */
    RMX_BANJO_TAPS(button_press_buffer, fp);

    /* Check for attack input after frame threshold (10.0F) */
    if (fighter_gobj->anim_frame > BANJO_USP_FRAME_ATTACK_THRESHOLD)
    {
        if (button_press_buffer & BANJO_B_PRESSED_HIGH_BYTE)
        {
            rmxBanjoUSPTransitionAttack(fighter_gobj);
            return;
        }
    }

    /* Check if jump startup animation finished without attack input */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        ftCommonFallSpecialSetStatus(
            fighter_gobj,
            1.0F,
            FALSE,
            TRUE,
            FALSE,
            BANJO_USP_BEGIN_LANDING_FSM,
            FALSE);
    }
}
