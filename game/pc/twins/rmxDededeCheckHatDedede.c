/* SRD twin of pc/callee/rmxDededeCheckHatDedede.c (callee twin, written by make_callee.py).
 * source-sha256-lf: cd7ee9d79e78149bcfde619216b9ad9694900ff5b0720aecd41fb0c5b776b807
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Dedede.check_hat_dedede_ (0x805700A0), rmxDededeCheckHatDedede from src/remix/verified/turbo_dedede_check_hat_dedede.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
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

#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))

s32 rmxDededeCheckHatDedede(FTStruct *fp)
{
    s32 fkind = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);

    if (fkind == 0x40)
    {
        return 0x40;
    }
    if (fkind == 0)
    {
        return 1;
    }
    return 0;
}
