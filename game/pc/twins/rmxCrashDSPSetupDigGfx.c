/* SRD twin of pc/callee/rmxCrashDSPSetupDigGfx.c (T9-9, extracted with make_callee.py).
 * source-sha256-lf: 25c64db5d84e95b125fc3a2f006c5d2d5460fd9f1685aa1b50c1966e9371ffb6 */
// SRD callee unit (make_callee.py): CrashDSP.setup_dig_gfx_ (0x80581080), rmxCrashDSPSetupDigGfx from src/remix/verified/b2_103_crashdsp_setup_dig_gfx.c.
#ifndef PORT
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
#ifdef PORT
extern GObj **rmxCrashDigGfxSlot(FTStruct *fp);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
GObj *rmxCrashDSPSetupDigGfx(FTStruct *fp)
{
    GObj *gfx;
    XObj *rs;

    RMX_BS(u8, fp, 0x18F, 0x10, (fp->is_effect_attach = TRUE));
#ifdef PORT
    gfx = *rmxCrashDigGfxSlot(fp);
#else
    gfx = *(GObj **)((u8 *)fp + 0xB1C);
#endif
    rs = *(XObj **)RMX_AT((*(DObj **)RMX_AT(gfx, 0x74, obj)), 0x5C, xobjs[1]);
    *(u8 *)RMX_AT(rs, 4, kind) = 0x1C;
    return gfx;
}
