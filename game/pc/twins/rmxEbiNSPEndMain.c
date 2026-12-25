/* SRD twin of src/remix/callee/rmxEbiNSPEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 348836fc33260502170fda6fae0ddfac334ef1bc8b514d6ea2bc77fdb5bb3f8a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiNSP.end_main_ (0x8057B118), rmxEbiNSPEndMain from src/remix/verified/ebi_nsp_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH21_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ef/efmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH21_H_ */
void rmxEbiNSPEndMain(GObj *fighter_gobj)
{
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
