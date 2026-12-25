/* SRD twin of src/remix/callee/rmxItemWaddleDeeRemoveMinionCheck.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7e2b7ee9542ebe37d0b7daffaf2734717d661ea65c0eda051a3aa0af28f85814
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.WaddleDee.remove_minion_check_ (0x8044CB04), rmxItemWaddleDeeRemoveMinionCheck from src/remix/verified/b2_116_item_remove_minion_check.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
#include <it/itremix/itremixwaddledee.h>
#include <it/itmap.h>
#include <mp/mpprocess.h>
#include <gm/gmcollision.h>
#include <stddef.h>
#endif
#include "rmx.h"
#ifdef PORT
extern GObj *sFTRemixDededeDSPFieldMinions[][2];
static void *srdFirstMinion(void) { return &sFTRemixDededeDSPFieldMinions[0][0]; }
static void *srdSecondMinion(void) { return &sFTRemixDededeDSPFieldMinions[0][1]; }
extern sb32 ftRemixDededeDSPIsLinked(GObj *, s32);
#endif
void rmxItemWaddleDeeRemoveMinionCheck(GObj *item_gobj)
{
    ITStruct *ip;
    GObj *owner_gobj;
    FTStruct *owner_fp;
    GObj *slot1;
    GObj *slot2;
    ITStruct *old_ip;

    ip = *(void **)(RMX_AT(item_gobj, 0x84, user_data.p));
    owner_gobj = *(void **)RMX_AT(ip, 0x8, owner_gobj);
#ifdef PORT
    if (!owner_gobj || !ftRemixDededeDSPIsLinked(owner_gobj, nGCCommonLinkIDFighter)) return;
#endif
    owner_fp = *(void **)RMX_AT(owner_gobj, 0x84, user_data.p);

    slot1 = RMX_FWMA(RMX_FP_PTR, GObj *, owner_fp, 0xADC, srdFirstMinion, 2 * sizeof(GObj *));
#ifdef PORT
    if (slot1 == NULL || !ftRemixDededeDSPIsLinked(slot1, nGCCommonLinkIDItem))
#else
    if (slot1 == NULL)
#endif
    {
        RMX_FWMA(RMX_FP_PTR, GObj *, owner_fp, 0xADC, srdFirstMinion, 2 * sizeof(GObj *)) = item_gobj;
        return;
    }

    slot2 = RMX_FWMA(RMX_FP_PTR, GObj *, owner_fp, 0xAE0, srdSecondMinion, 2 * sizeof(GObj *));
#ifdef PORT
    if (slot2 == NULL || !ftRemixDededeDSPIsLinked(slot2, nGCCommonLinkIDItem))
#else
    if (slot2 == NULL)
#endif
    {
        RMX_FWMA(RMX_FP_PTR, GObj *, owner_fp, 0xAE0, srdSecondMinion, 2 * sizeof(GObj *)) = item_gobj;
        return;
    }

    old_ip = *(void **)RMX_AT(slot1, 0x84, user_data.p);
    RMX_AM(RMX_IT_S32, old_ip, 0x2C0, lifetime) = 1;
    RMX_FWMA(RMX_FP_PTR, GObj *, owner_fp, 0xADC, srdFirstMinion, 2 * sizeof(GObj *)) = RMX_FWMA(RMX_FP_PTR, GObj *, owner_fp, 0xAE0, srdSecondMinion, 2 * sizeof(GObj *));
    RMX_FWMA(RMX_FP_PTR, GObj *, owner_fp, 0xAE0, srdSecondMinion, 2 * sizeof(GObj *)) = item_gobj;
}
