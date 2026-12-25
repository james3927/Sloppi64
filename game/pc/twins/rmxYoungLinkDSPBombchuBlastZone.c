/* SRD twin of src/remix/callee/rmxYoungLinkDSPBombchuBlastZone.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 81a48eddacccc9a50cdd931109a23b823c00ab1295104ff8623b0b207cce5a27
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): YoungLinkDSP.bombchu_blast_zone_ (0x8054280C), rmxYoungLinkDSPBombchuBlastZone from src/remix/verified/mvp_8054280c_younglinkdsp_bombchu_blast_zone.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#ifdef PORT
extern void ftRemixYoungLinkBombchuEndFgm(GObj *);
#endif
s32 rmxYoungLinkDSPBombchuBlastZone(GObj *item_gobj)
{
    ((void (*)(GObj *))RMX_VS(0x80542318, ftRemixYoungLinkBombchuEndFgm))(item_gobj);
    return 1;
}
