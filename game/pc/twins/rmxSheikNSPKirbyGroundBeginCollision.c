/* SRD twin of src/remix/callee/rmxSheikNSPKirbyGroundBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 37b55a293fde35458357efbc59d82999493f4c50b4f46dc4cfa4c109e145c436
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.kirby_ground_begin_collision_ (0x80565AF8), rmxSheikNSPKirbyGroundBeginCollision from src/remix/verified/kirby_nsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikNSPAirBeginTransition srd_pull_rmxSheikNSPKirbyGroundBeginCollision_rmxSheikNSPAirBeginTransition
#endif
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <mp/mpcommon.h>
#include <gm/gmdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include "rmx.h"
#define FTKIND_KIRBY                        nFTKindKirby
#define FTKIND_JKIRBY                       48
#define SHEIK_ACTION_NSP_AIR_BEGIN          237 /* draft 233 */
#define KIRBY_ACTION_SHEIK_NSP_AIR_BEGIN    361 /* draft 360 */
void rmxSheikNSPAirBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterAir(fp);
    ftPhysicsClampAirVelXMax(fp);

    if ((fp->fkind == FTKIND_KIRBY) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = KIRBY_ACTION_SHEIK_NSP_AIR_BEGIN;
    }
    else
    {
        status_id = SHEIK_ACTION_NSP_AIR_BEGIN;
    }

    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, FTSTATUS_PRESERVE_COLANIM);

    if ((fp->fkind == FTKIND_KIRBY) || (fp->fkind == FTKIND_JKIRBY))
    {
        fp->proc_damage = ftKirbyCopySamusSpecialNProcDamage;
    }
    else
    {
        fp->proc_damage = ftSamusSpecialNProcDamage;
    }
}
void rmxSheikNSPKirbyGroundBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxSheikNSPAirBeginTransition);
}
