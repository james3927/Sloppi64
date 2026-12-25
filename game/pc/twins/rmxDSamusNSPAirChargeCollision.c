/* SRD twin of src/remix/callee/rmxDSamusNSPAirChargeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 87d711b4d70f6ec2ff07193969ba2f41a599371b691024e3f9cf6b083ef4f14d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): DSamusNSP.air_charge_collision_ (0x80547DD8), rmxDSamusNSPAirChargeCollision from src/remix/verified/dsamus_nsp_charge_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDSamusNSPGroundChargeTransition from src/remix/verified/b2_02_dsamusnsp_ground_charge_transition.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDSamusNSPGroundChargeTransition srd_pull_rmxDSamusNSPAirChargeCollision_rmxDSamusNSPGroundChargeTransition
#endif
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftdef.h>
#include <it/item.h>
#include <PR/os.h>
void rmxDSamusNSPGroundChargeTransition(GObj *gobj);
sb32 rmxDSamusNSPAirChargeCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftSamusSpecialNSetChargeShotPosition(fp);
    return mpCommonProcFighterLanding(fighter_gobj, rmxDSamusNSPGroundChargeTransition);
}

// ---- pulled in: rmxDSamusNSPGroundChargeTransition from src/remix/verified/b2_02_dsamusnsp_ground_charge_transition.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_B2_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxDSamusNSPGroundChargeTransition(GObj *gobj)
{
    FTStruct *fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));
    s32 char_id;
    s32 status_id;

    mpCommonSetFighterGround(fp);
    char_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (char_id == 0x08 || char_id == 0x30)
        status_id = 0x133; /* Action.KIRBY.DSCharging */
    else
        status_id = 0xDF;  /* DSamus NSP_Ground_Charge */
    ftMainSetStatus(gobj, status_id, RMX_AM(RMX_B2_F32, gobj, 0x78, anim_frame), 1.0F, 0x802);

    char_id = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (char_id == 0x08 || char_id == 0x30)
        RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage); /* ftKirbyCopySamusSpecialNProcDamage */
    else
        RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)RMX_VS(0x8015D338, ftSamusSpecialNProcDamage); /* ftSamusSpecialNProcDamage */
}
