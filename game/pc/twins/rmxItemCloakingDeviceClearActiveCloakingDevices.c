/* SRD twin of src/remix/callee/rmxItemCloakingDeviceClearActiveCloakingDevices.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c3c73a6a01761675bdab60f0bad7c5f16912076f41a0fbb67fc5d0ecd2041c58
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.CloakingDevice.clear_active_cloaking_devices_ (0x80445EB4), rmxItemCloakingDeviceClearActiveCloakingDevices from src/remix/verified/b2_109_item_clear_active_cloaking_devices.c.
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#include "rmx.h"
#ifdef PORT
#include <ft/ftremix/ftremixenvcolor.h>
extern void *srd_home_rmxItemCloakingDeviceCloakedPlayers(void);
RMX_CLOAK_DECL();
#else
extern u8 rmxItemCloakingDeviceCloakedPlayers[];
#endif
#ifdef PORT
extern void *srd_home_rmxCharEnvColorOverrideTable(void);
#else
extern u8 rmxCharEnvColorOverrideTable[];
#endif
#ifdef PORT
extern void *srd_home_rmxCharEnvColorStateTable(void);
#else
extern u8 rmxCharEnvColorStateTable[];
#endif
void rmxItemCloakingDeviceClearActiveCloakingDevices(void)
{
#ifdef PORT
    u32 *override_table = srd_home_rmxCharEnvColorOverrideTable();
#else
    u32 *override_table = (u32 *)rmxCharEnvColorOverrideTable;
#endif
#ifdef PORT
    const FTRemixEnvColorState *state_table = srd_home_rmxCharEnvColorStateTable();
#else
    u32 *state_table = (u32 *)rmxCharEnvColorStateTable;
#endif
    s32 i;

    RMX_CLOAK_WORD(srd_home_rmxItemCloakingDeviceCloakedPlayers()) = 0;
    RMX_CLOAK_COMMIT()

    for (i = 0; i < 4; i++)
    {
        u32 state = state_table[i];

        if (state == 0) /* CharEnvColor.state.NORMAL */
        {
            override_table[i] = 0;
        }
        else if (state == 2) /* CharEnvColor.state.NONE */
        {
            override_table[i] = 0xFFFFFF01U;
        }
        else if (state == 3) /* CharEnvColor.state.DARK */
        {
            override_table[i] = 0x000000FFU;
        }
        else /* CharEnvColor.state.CLOAKED (1) or other */
        {
            override_table[i] = 0xFFFFFF10U;
        }
    }
}
