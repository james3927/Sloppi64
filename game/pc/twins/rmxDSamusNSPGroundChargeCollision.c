/* SRD twin of src/remix/callee/rmxDSamusNSPGroundChargeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2e101583421ec86c2397075ec0ad203dc5b87fa794292c927d3e369d43ca5f49
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): DSamusNSP.ground_charge_collision_ (0x80547CD8), rmxDSamusNSPGroundChargeCollision from src/remix/verified/dsamus_nsp_charge_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDSamusNSPAirChargeTransition from src/remix/verified/bs_081_dsamusnsp_air_charge_transition.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDSamusNSPAirChargeTransition srd_pull_rmxDSamusNSPGroundChargeCollision_rmxDSamusNSPAirChargeTransition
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
void rmxDSamusNSPAirChargeTransition(GObj *gobj);
sb32 rmxDSamusNSPGroundChargeCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftSamusSpecialNSetChargeShotPosition(fp);
    return mpCommonProcFighterOnEdge(fighter_gobj, rmxDSamusNSPAirChargeTransition);
}

// ---- pulled in: rmxDSamusNSPAirChargeTransition from src/remix/verified/bs_081_dsamusnsp_air_charge_transition.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxDSamusNSPAirChargeTransition(GObj *gobj)
{
    FTStruct *fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));

    mpCommonSetFighterAir((FTStruct *)fp);
    ftPhysicsClampAirVelXMax((FTStruct *)fp);
    ftMainSetStatus(gobj, ((*(s32 *)RMX_AT(fp, 8, fkind) == 8) || (*(s32 *)RMX_AT(fp, 8, fkind) == 0x30)) ? 0x1AD : 0xE7, *(f32 *)(RMX_AT(gobj, 0x78, anim_frame)), 1.0F, 0x802);
    if ((*(s32 *)RMX_AT(fp, 8, fkind) == 8) || (*(s32 *)RMX_AT(fp, 8, fkind) == 0x30))
    {
        *(void (**)(GObj *))RMX_AT(fp, 0x9EC, proc_damage) = (void (*)(GObj *))RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage); /* ftKirbyCopySamusSpecialNProcDamage */
    }
    else
    {
        *(void (**)(GObj *))RMX_AT(fp, 0x9EC, proc_damage) = (void (*)(GObj *))RMX_VS(0x8015D338, ftSamusSpecialNProcDamage); /* ftSamusSpecialNProcDamage */
    }
}
