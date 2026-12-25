/* SRD twin of pc/callee/rmxItemTurnipThrowInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4e3393376325b4fa0594f35f81d100ae833381737769314bca78aa61aeb7f3d8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): Item.Turnip.throw_initial_ (0x80450EA8), rmxItemTurnipThrowInitial from src/remix/verified/b2_271_item_throw_initial.c.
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
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
extern void *srd_home_rmxItemTurnipItemStateTable(void);
#else
extern u8 rmxItemTurnipItemStateTable[];
#endif
void rmxItemTurnipThrowInitial(GObj *item_gobj)
{
#ifdef PORT
    ITStruct *ip = itGetStruct(item_gobj);

    RMX_AM(RMX_IT_S32, ip, 0x248, damage_coll.hitstatus) = 1;
    itMainSetStatus(item_gobj, srd_home_rmxItemTurnipItemStateTable(), 3);
#else
    volatile s32 pad[4];

    (void)pad[0];
    RMX_IT_S32(*(u8 **)(RMX_AT(item_gobj, 0x84, user_data.p)), 0x248) = 1;
    itMainSetStatus(item_gobj, (ITStatusDesc *)rmxItemTurnipItemStateTable, 3);
#endif
}
