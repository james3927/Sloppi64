/* SRD twin of src/remix/callee/rmxSheikNSPGroundBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5b3b53ba1a2417fdda6480945cf319a9c9f08b27e56f11835bef073da6ec5a10
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.ground_begin_collision_ (0x80565AD0), rmxSheikNSPGroundBeginCollision from src/remix/verified/mewtwo_sheik_nsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
static void rmxNSPAirTransition(GObj *fighter_gobj, s32 kirby_status, s32 status, u32 flags)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterAir(fp);
    ftPhysicsClampAirVelXMax(fp);
    if (RMX_IS_KIRBY(fp))
    {
        status_id = kirby_status;
    }
    else status_id = status;
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, flags);
    rmxSetNSPProcDamage(fp);
}
void rmxSheikNSPAirBeginTransition(GObj *fighter_gobj) /* 0x80565b48 */
{
    rmxNSPAirTransition(fighter_gobj, 0x169, 0xed, 0x2);
}
void rmxSheikNSPGroundBeginCollision(GObj *fighter_gobj) /* 0x80565ad0 */
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxSheikNSPAirBeginTransition);
}
