/* SRD twin of src/remix/callee/rmxMewtwoNSPKirbyGroundBeginCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4dae80febdecd514ea64cec4bb2e7060a88531eda0232f79d5578970507e4a30
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoNSP.kirby_ground_begin_collision_ (0x80559470), rmxMewtwoNSPKirbyGroundBeginCollision from src/remix/verified/kirby_nsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoNSPAirBeginTransition srd_pull_rmxMewtwoNSPKirbyGroundBeginCollision_rmxMewtwoNSPAirBeginTransition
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
#define MTWO_ACTION_NSP_AIR_BEGIN           225 /* li 0xe1; draft 227 */
#define KIRBY_ACTION_MTWO_NSP_AIR_BEGIN     333 /* li 0x14d; draft 332 */
void rmxMewtwoNSPAirBeginTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterAir(fp);
    ftPhysicsClampAirVelXMax(fp);

    if ((fp->fkind == FTKIND_KIRBY) || (fp->fkind == FTKIND_JKIRBY))
    {
        status_id = KIRBY_ACTION_MTWO_NSP_AIR_BEGIN;
    }
    else
    {
        status_id = MTWO_ACTION_NSP_AIR_BEGIN;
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
void rmxMewtwoNSPKirbyGroundBeginCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnFloor(fighter_gobj, rmxMewtwoNSPAirBeginTransition);
}
