/* SRD twin of pc/callee/rmxItemWaddleDeeMinionBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c8ce764deede06641221d91b20dab7aeff85c234da6cfd5fc05481af0df71349
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): Item.WaddleDee.minion_begin_main_ (0x8044BFA4), rmxItemWaddleDeeMinionBeginMain from src/remix/verified/b2_113_item_minion_begin_main.c.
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
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
#include <it/itremix/itremixwaddledee.h>
#include <it/itmap.h>
#include <mp/mpprocess.h>
#include <gm/gmcollision.h>
#include <stddef.h>
#endif
#ifdef PORT
#include <it/itmap.h>
extern void itLinkBombCommonSetHitStatusNormal(GObj *);
extern ITStatusDesc *srdWaddleDeeStatuses(void);
#else
extern u8 rmxWaddleDeeItemStateTable[];
#endif
#include "rmx.h"
void rmxItemWaddleDeeMinionBeginMain(GObj *item_gobj)
{
#ifdef PORT
    ITStruct *ip = itGetStruct(item_gobj);

    ip->is_allow_pickup = FALSE;
#else
    ITStruct *ip = *(ITStruct **)(RMX_AT(item_gobj, 0x84, user_data.p));

    *((u8 *)ip + 0x2CE) &= 0x7F;
#endif
    RMX_AM(RMX_IT_S32, ip, 0x10C, attack_coll.attack_state) = 1;
    itMapSetAir(ip);
#ifdef PORT
    ip->multi = 0;
#else
    *(s16 *)(RMX_AT(ip, 0x33E, multi)) = 0;
#endif
    itLinkBombCommonSetHitStatusNormal(item_gobj);
#ifdef PORT
    itMainSetStatus(item_gobj, srdWaddleDeeStatuses(), 1);
#else
    itMainSetStatus(item_gobj, (ITStatusDesc *)rmxWaddleDeeItemStateTable, 1);
#endif
}
