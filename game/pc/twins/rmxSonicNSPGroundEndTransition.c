/* SRD twin of pc/units/t9-10/rmxSonicNSPGroundEndTransition.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c90d165f3c300b2a7b86724ab95a42e127633f5eee04be30f17d5df99b39f5d8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SonicNSP.ground_end_transition_ (0x8055ff50) from src/remix/verified/sonic_nsp_end_collision.c
#include <ft/fighter.h>
#include "rmx.h"
#ifdef PORT
#define rmxSonicNSPGroundEndTransition ftRemixSonicNSPGroundEndTransition
#endif
#define RMX_FKIND_JKIRBY 0x30
#define RMX_IS_KIRBY(fp) (((fp)->fkind == nFTKindKirby) || ((fp)->fkind == RMX_FKIND_JKIRBY))
void rmxSonicNSPGroundEndTransition(GObj *fighter_gobj) /* 0x8055ff50 */
{
    s32 status_id;

    mpCommonSetFighterGround(ftGetStruct(fighter_gobj));
    if (RMX_IS_KIRBY(ftGetStruct(fighter_gobj)))
    {
        status_id = 0x161;
    }
    else status_id = 0x100;
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, 1);
}
