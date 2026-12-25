/* SRD twin of pc/callee/rmxItemTurnipPrepickup.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6c461ad0cb534859baf01939467ac0a4ce51a9057d533d66e205903c6c112869
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.Turnip.prepickup_ (0x8045115C), rmxItemTurnipPrepickup from src/remix/verified/b2_278_item_prepickup.c.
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
extern void *srd_home_rmxItemTurnipItemStateTable(void);
#else
extern u8 rmxItemTurnipItemStateTable[];
#endif
extern void itBombHeiCommonSetHitStatusNone(GObj *item_gobj);
void rmxItemTurnipPrepickup(GObj *item_gobj)
{
    GObj *volatile *slot = (GObj *volatile *)&item_gobj;

    itBombHeiCommonSetHitStatusNone(*slot);
#ifdef PORT
    itMainSetStatus(*slot, srd_home_rmxItemTurnipItemStateTable(), 2);
#else
    itMainSetStatus(*slot, (ITStatusDesc *)rmxItemTurnipItemStateTable, 2);
#endif
}
