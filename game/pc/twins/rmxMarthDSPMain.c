/* SRD twin of src/remix/callee/rmxMarthDSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8744b3cda9e3a27e67887a378664ee5b9c27af7a1d18634cc8020daeb49437ce
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarthDSP.main_ (0x8055D1F0), rmxMarthDSPMain from src/remix/verified/marth_dsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMarthDSPGroundAttackInitial from src/remix/verified/b2_60_marthdsp_ground_attack_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarthDSPGroundAttackInitial srd_pull_rmxMarthDSPMain_rmxMarthDSPGroundAttackInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH55_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define MARTH_DSP_ARMOR_HP                      0x48000000 /* Unbreakable armor value (131072.0F) */
#define HALF_PI32                               1.5707964F /* 0x3FC90FDB: 90 degrees in radians (0x8013FE90) */
void rmxMarthDSPGroundAttackInitial(GObj *gobj);
#ifdef PORT
extern void MarthDSP_air_attack_initial_(GObj *fighter_gobj); RMX_XL(MarthDSP_air_attack_initial_, srdBsrMarthDSPAirAttackInitial)
static void rmxMarthDSPAirAttackInitial(GObj *fighter_gobj)
{
    MarthDSP_air_attack_initial_(fighter_gobj);
}
#else
extern void rmxMarthDSPAirAttackInitial(GObj *fighter_gobj);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH55_H_ */
void rmxMarthDSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Modulate super armor based on counter window flag */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        /* Set unbreakable armor during active counter window */
        RMX_AM(RMX_FP_U32, fp, 0x07E8, knockback_resist_status) = MARTH_DSP_ARMOR_HP;
    }
    else
    {
        /* Armor disabled during startup and recovery */
        RMX_AM(RMX_FP_U32, fp, 0x07E8, knockback_resist_status) = 0;
    }

    /* 2. Check if a hit was received during counter stance */
    if (RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) != 0)
    {
        DObj *topn = fp->joints[nFTPartsJointTopN];

        /* Align facing direction and root model rotation toward incoming attack */
        fp->lr = RMX_AM(RMX_FP_S32, fp, 0x07FC, damage_lr);
        topn->rotate.vec.f.y = (f32)fp->lr * HALF_PI32;

        /* Dispatch counter attack based on kinetic environment */
        if (fp->ga == nMPKineticsGround)
        {
            rmxMarthDSPGroundAttackInitial(fighter_gobj);
        }
        else
        {
            rmxMarthDSPAirAttackInitial(fighter_gobj);
        }

        return;
    }

    /* 3. If counter stance animation completed, return to wait or fall */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}

// ---- pulled in: rmxMarthDSPGroundAttackInitial from src/remix/verified/b2_60_marthdsp_ground_attack_initial.c
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
extern void counter_announcement_(GObj *gobj); RMX_XL(counter_announcement_, srdBsrMarthCounterAnnouncement)
void rmxMarthDSPGroundAttackInitial(GObj *gobj)
{
    counter_announcement_(gobj);
    ftMainSetStatus(gobj, 0xF0, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
}
