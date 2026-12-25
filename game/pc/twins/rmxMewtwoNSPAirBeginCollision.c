/* SRD twin of src/remix/callee/rmxMewtwoNSPAirBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 296cd20d2e8c1f726bdb232e5013afc4c7871dfdf57f5ae6fd90c4e00b2acfb0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoNSP.air_begin_collision_ (0x80559498), rmxMewtwoNSPAirBeginCollision from src/remix/verified/mewtwo_sheik_nsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoNSPGroundBeginTransition srd_pull_rmxMewtwoNSPAirBeginCollision_rmxMewtwoNSPGroundBeginTransition
#endif
#include <ft/fighter.h>
#include "rmx.h"
extern void ftKirbyCopySamusSpecialNProcDamage(GObj *fighter_gobj);
extern void ftSamusSpecialNProcDamage(GObj *fighter_gobj);
#define RMX_FKIND_JKIRBY 0x30
#define RMX_IS_KIRBY(fp) (((fp)->fkind == nFTKindKirby) || ((fp)->fkind == RMX_FKIND_JKIRBY))
static void rmxSetNSPProcDamage(FTStruct *fp)
{
    if (RMX_IS_KIRBY(fp))
    {
        fp->proc_damage = ftKirbyCopySamusSpecialNProcDamage;
    }
    else fp->proc_damage = ftSamusSpecialNProcDamage;
}
static void rmxNSPGroundTransition(GObj *fighter_gobj, s32 kirby_status, s32 status, u32 flags)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterGround(fp);
    if (RMX_IS_KIRBY(fp))
    {
        status_id = kirby_status;
    }
    else status_id = status;
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, flags);
    rmxSetNSPProcDamage(fp);
}
void rmxMewtwoNSPGroundBeginTransition(GObj *fighter_gobj) /* 0x80559564 */
{
    rmxNSPGroundTransition(fighter_gobj, 0x14a, 0xde, 0x2);
}
void rmxMewtwoNSPAirBeginCollision(GObj *fighter_gobj) /* 0x80559498 */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxMewtwoNSPGroundBeginTransition);
}
