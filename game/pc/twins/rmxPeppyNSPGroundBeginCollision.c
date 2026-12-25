/* SRD twin of src/remix/callee/rmxPeppyNSPGroundBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6095dd4229f468404446b6067cd188c8461d30faa9018b95dd9556f5179f4a3d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.ground_begin_collision_ (0x80573EB4), rmxPeppyNSPGroundBeginCollision from src/remix/verified/bs_022_peppynsp_ground_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeppyNSPAirBeginTransition from src/remix/verified/bs_031_peppynsp_air_begin_transition.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeppyNSPAirBeginTransition srd_pull_rmxPeppyNSPGroundBeginCollision_rmxPeppyNSPAirBeginTransition
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxPeppyNSPAirBeginTransition(GObj *gobj);
void rmxPeppyNSPGroundBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxPeppyNSPAirBeginTransition);
}

// ---- pulled in: rmxPeppyNSPAirBeginTransition from src/remix/verified/bs_031_peppynsp_air_begin_transition.c
void rmxPeppyNSPAirBeginTransition(GObj *gobj)
{
    FTStruct *fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));

    mpCommonSetFighterAir((FTStruct *)fp);
    ftPhysicsClampAirVelXMax((FTStruct *)fp);
    ftMainSetStatus(gobj, ((*(s32 *)RMX_AT(fp, 8, fkind) == 8) || (*(s32 *)RMX_AT(fp, 8, fkind) == 0x30)) ? 0x198 : 0xEE, *(f32 *)(RMX_AT(gobj, 0x78, anim_frame)), 1.0F, 2);
    if ((*(s32 *)RMX_AT(fp, 8, fkind) == 8) || (*(s32 *)RMX_AT(fp, 8, fkind) == 0x30))
    {
        *(void (**)(GObj *))RMX_AT(fp, 0x9EC, proc_damage) = (void (*)(GObj *))RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage); /* ftKirbyCopySamusSpecialNProcDamage */
    }
    else
    {
        *(void (**)(GObj *))RMX_AT(fp, 0x9EC, proc_damage) = (void (*)(GObj *))RMX_VS(0x8015D338, ftSamusSpecialNProcDamage); /* ftSamusSpecialNProcDamage */
    }
}
