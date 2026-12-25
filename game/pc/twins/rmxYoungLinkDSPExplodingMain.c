/* SRD twin of pc/units/t9/rmxYoungLinkDSPExplodingMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a8dfa0c6cc6c0a3e5b0ec8b464c011a2877e6f4e1b09de2c119c9d7da5db0adb
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): YoungLinkDSP.exploding_main_ (0x80542554), rmxYoungLinkDSPExplodingMain from src/remix/verified/turbo_ylink_dsp_exploding_main.c.
// verified-sha256-lf: a4ac8c5a92d24b91df34a94f428a2c617d8b4abfb39772a4083ae9ce867d5f41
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
extern sb32 itLinkBombExplodeProcUpdate(GObj *item_gobj);
sb32 rmxYoungLinkDSPExplodingMain(GObj *item_gobj)
{
    sb32 ret = itLinkBombExplodeProcUpdate(item_gobj);

    RMX_CF(0x80542318, void (*)(GObj *), rmxYoungLinkDSPEndFgm)(item_gobj);
    return ret;
}
