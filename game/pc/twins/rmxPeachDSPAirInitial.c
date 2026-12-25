/* SRD twin of src/remix/callee/rmxPeachDSPAirInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c7144e642e98b4ac2093fb7366247dd9ac067635d0f533a93db3c4042cb7d474
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachDSP.air_initial_ (0x80583320), rmxPeachDSPAirInitial from src/remix/verified/b2_12_peachdsp_air_initial.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxPeachDSPAirInitial(GObj *gobj)
{
    FTStruct *fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));
    GObj *item_gobj = *(GObj **)RMX_AT(fp, 0x84C, item_gobj);

    if (item_gobj != NULL)
    {
        ITStruct *ip = *(ITStruct **)RMX_AT(item_gobj, 0x84, user_data.p);

        if (*(s32 *)RMX_AT(ip, 0xC, kind) == 0x4B)
        {
            ftCommonItemThrowSetStatus(gobj, 0x76);
        }
    }
}
