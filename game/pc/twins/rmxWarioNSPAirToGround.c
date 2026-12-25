/* SRD twin of src/remix/callee/rmxWarioNSPAirToGround.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 59818d783b72b90ad97e5b236061c7fcd64ba3a9d2d2da74ddefa548cd269d74
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioNSP.air_to_ground_ (0x805450A8), rmxWarioNSPAirToGround from src/remix/verified/bulk240_warionsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxWarioNSPAirToGround(GObj *arg0)
{
    FTStruct *fp;
    FTStruct *temp_v0;
    s32 temp_a2;
    s32 var_a1;

    fp = ftGetStruct(arg0);
    mpCommonSetFighterGround(fp);
    temp_v0 = ftGetStruct(arg0);
    temp_a2 = temp_v0->fkind;
    if (temp_a2 == 8)
    {
        var_a1 = 0x138;
    }
    else if (temp_a2 == 0x30)
    {
        var_a1 = 0x138;
    }
    else
    {
        var_a1 = 0xDF;
    }
    ftMainSetStatus(arg0, var_a1, arg0->anim_frame, 1.0F, 3);
}
