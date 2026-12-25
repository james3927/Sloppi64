/* SRD twin of pc/callee/rmxItemFranklinBadgeClearActiveFranklinBadges.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 662a31b179d4c7ba2da8827793a227933c48a0d03be0a719467b166683392ca4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.FranklinBadge.clear_active_franklin_badges_ (0x80448E4C), rmxItemFranklinBadgeClearActiveFranklinBadges from src/remix/verified/rc_80448e4c_item_franklinbadge_clear_active_franklin_badges.c.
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
extern void *srd_home_rmxFranklinBadgeStates(void);
extern sb32 *srdBsrBadgeResetSlot(void *states, s32 port);
#define BADGE_SLOT(i) (*srdBsrBadgeResetSlot(table, i))
#else
#define BADGE_SLOT(i) table[i]
#endif

void rmxItemFranklinBadgeClearActiveFranklinBadges(void)
{
#ifdef PORT
    void *table = srd_home_rmxFranklinBadgeStates();
#else
    u32 *table = (u32 *)RMX_DH(0x80448F24, rmxFranklinBadgeStates, 0);
#endif

    BADGE_SLOT(0) = 0;
    BADGE_SLOT(1) = 0;
    BADGE_SLOT(2) = 0;
    BADGE_SLOT(3) = 0;
}
