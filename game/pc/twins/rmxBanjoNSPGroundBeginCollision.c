/* SRD twin of src/remix/callee/rmxBanjoNSPGroundBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ba86b20baa01993971a367cee9e339981594d102316d8c1058dabd21ccbcfecf
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoNSP.ground_begin_collision_ (0x80577B4C), rmxBanjoNSPGroundBeginCollision from src/remix/verified/banjo_nsp_ground_begin_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH45_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_BANJO                            68  /* 0x44: Banjo & Kazooie */
#define BANJO_ACTION_NSP_AIR_BEGIN              228 /* 0x00E4: Banjo Neutral Special Air Begin */
#define JKIRBY_ACTION_BANJO_NSP_AIR_BEGIN       414 /* 0x019E: Kirby Copied Banjo Neutral Special Air Begin */
void rmxBanjoNSPAirBeginTransition(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH45_H_ */
void rmxBanjoNSPAirBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    /* Switch kinetics to aerial state */
    mpCommonSetFighterAir(fp);

    /* Clamp horizontal air velocity */
    ftPhysicsClampAirVelXMax(fp);

    /* Determine aerial action ID */
    if (fp->fkind == FTKIND_BANJO)
    {
        status_id = BANJO_ACTION_NSP_AIR_BEGIN; /* 228 / 0x00E4 */
    }
    else
    {
        status_id = JKIRBY_ACTION_BANJO_NSP_AIR_BEGIN; /* 414 / 0x019E */
    }

    /* Change action to aerial egg firing startup */
    ftMainSetStatus(
        fighter_gobj,
        status_id,
        fighter_gobj->anim_frame,
        1.0F,
        FTSTATUS_PRESERVE_COLANIM /* 0x0002 */
    );
}
void rmxBanjoNSPGroundBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxBanjoNSPAirBeginTransition);
}
