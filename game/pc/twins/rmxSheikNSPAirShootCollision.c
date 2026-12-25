/* SRD twin of src/remix/callee/rmxSheikNSPAirShootCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a17b62bf77874136594703dc2e62d5fabf9ea6617a653f4c461d1552e48caf02
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.air_shoot_collision_ (0x80566510), rmxSheikNSPAirShootCollision from src/remix/verified/sheik_nsp_air_shoot_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikNSPGroundShootTransition srd_pull_rmxSheikNSPAirShootCollision_rmxSheikNSPGroundShootTransition
#endif
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define FTKIND_JKIRBY                           48
void rmxSheikNSPGroundShootTransition(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Switch kinetics to grounded state */
    mpCommonSetFighterGround(fp);

    /* Transition directly to LandingLight (0x001F) with hitbox preservation (0x0002) */
    ftMainSetStatus(fighter_gobj, nFTCommonStatusLandingLight, 0.0F, 1.0F, FTSTATUS_PRESERVE_COLANIM);

    /* Restore on-damage proc based on character identity */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == FTKIND_JKIRBY))
    {
        fp->proc_damage = ftKirbyCopySamusSpecialNProcDamage;
    }
    else
    {
        fp->proc_damage = ftSamusSpecialNProcDamage;
    }
}
void rmxSheikNSPAirShootCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxSheikNSPGroundShootTransition);
}
