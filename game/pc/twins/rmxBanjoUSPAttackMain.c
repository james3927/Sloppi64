/* SRD twin of src/remix/callee/rmxBanjoUSPAttackMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8035ad6767132690314aa45f145f573e0c1d1e88c55206bb72683619f5dd4b5f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoUSP.attack_main_ (0x80578830), rmxBanjoUSPAttackMain from src/remix/verified/banjo_usp_attack_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxBanjoUSPAttackEndInitial srd_pull_rmxBanjoUSPAttackMain_rmxBanjoUSPAttackEndInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH49_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define BANJO_ACTION_USP_ATTACK_END             241 /* 0x00F1: Banjo Up Special Attack End (Glide Winddown) */
#define BANJO_USP_ATTACK_TRANSITION_FRAME       39.0F /* 0x421C0000: Frame threshold for glide transition */
#define BANJO_USP_ATTACK_END_VEL_DAMP           0.5F  /* 0x3F000000: Air X velocity scaling multiplier */
void rmxBanjoUSPAttackEndInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH49_H_ */
void rmxBanjoUSPAttackEndInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    /* Transition status to USPAttackEnd */
    ftMainSetStatus(fighter_gobj, BANJO_ACTION_USP_ATTACK_END, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);

    /* Dampen horizontal air velocity by 0.5F */
    fp = ftGetStruct(fighter_gobj);
    fp->physics.vel_air.x *= BANJO_USP_ATTACK_END_VEL_DAMP;
}
void rmxBanjoUSPAttackMain(GObj *fighter_gobj)
{
    /* Check if the flight leap has reached frame 39.0F */
    if (fighter_gobj->anim_frame == BANJO_USP_ATTACK_TRANSITION_FRAME)
    {
        rmxBanjoUSPAttackEndInitial(fighter_gobj);
    }
}
