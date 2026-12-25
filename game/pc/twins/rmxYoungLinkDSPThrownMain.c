/* SRD twin of pc/units/t9/rmxYoungLinkDSPThrownMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 91c9ae71fd4ef286510568f8dc6fd2fa83f5a598d54f3fc8b2838aaa752ba42f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): YoungLinkDSP.thrown_main_ (0x805424B0), rmxYoungLinkDSPThrownMain from src/remix/verified/bulk350_younglinkdsp.c.
// verified-sha256-lf: 30fbc8c1710399692c68d2f76d183567e1a70dd8cc34e5aad8c957ff2c42ee38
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
#ifdef PORT
#include <it/itfighter/itlinkbomb.h>
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void rmxYoungLinkDSPEndFgm(GObj *item_gobj);
sb32 rmxYoungLinkDSPThrownMain(GObj *volatile arg0)
{
    volatile sb32 ret;
#ifndef PORT /* IDO frame padding only */
    volatile s32 pad[4]; /* Original frame 0x30, no saved s registers. */

    (void)pad[0];
#endif
    ret = itLinkBombFallProcUpdate(arg0);
    rmxYoungLinkDSPEndFgm(arg0);
    return ret;
}
