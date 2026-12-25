/* SRD twin of src/remix/callee/rmxEbiUSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a33c016afc8a67e992208e69f721334f5e091aa97f11492252ff3cd2408cfecc
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiUSP.main_ (0x8057B6B0), rmxEbiUSPMain from src/remix/verified/ebi_usp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH57_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirby.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ef/efmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define EBI_USP_MAX_TIME                        80      /* Frame timer limit before returning to wait/fall */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH57_H_ */
void rmxEbiUSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 timer = RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait);

    /* Store incremented frame counter */
    RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) = timer + 1;

    /* Transition to idle Wait or Fall once duration limit is reached */
    if (timer >= EBI_USP_MAX_TIME)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
