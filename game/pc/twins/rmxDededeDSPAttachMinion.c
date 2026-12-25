/* SRD twin of src/remix/callee/rmxDededeDSPAttachMinion.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9dfb0b2204a155f11100b862809e0c6b2800822f3f5029d4992c8dffb37dc40c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeDSP.attach_minion_ (0x8056E3A0), rmxDededeDSPAttachMinion from src/remix/verified/bulk034_dedededsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT
#include "rmx_n64.h"
#endif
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <it/itremix/itremixwaddledee.h>
#include <it/itremix/itremixwaddledoo.h>
#include <it/itremix/itremixgordo.h>
/* The host exposes a constructor for each descriptor. */
#define RMX_WADDLE_DEE_ITEM_INFO itRemixWaddleDeeStageSetting
#define RMX_WADDLE_DOO_ITEM_INFO itRemixWaddleDooMakeItem
#else
#define RMX_WADDLE_DEE_ITEM_INFO ((u8 *)0x8044B7DC)
#define RMX_WADDLE_DOO_ITEM_INFO ((u8 *)0x8044CBD8)
#define RMX_GORDO_ITEM_INFO ((u8 *)0x8044D308)
#define rmxItemWaddleDeeStageSetting ((GObj* (*)(GObj *, u8 *, Vec3f *, Vec3f *))0x8044B8D0)
#define rmxItemGordoStageSetting ((GObj* (*)(GObj *, u8 *, Vec3f *, Vec3f *))0x8044D37C)
#endif
#include "rmx.h"
void rmxDededeDSPAttachMinion(GObj *gobj)
{
    struct {
        Vec3f pos;
        s32 pad1;
        GObj *gobj_copy;
        s32 pad2;
        Vec3f offset;
    } locals;
    GObj *item;
#ifdef PORT
    GObj *(*item_info)(GObj *, Vec3f *, Vec3f *, u32);
#else
    u8 *item_info;
#endif
    s32 charge;
    FTStruct *fp;

    locals.gobj_copy = gobj;

    fp = RMX_AM(RMX_FP_PTR, gobj, 0x84, user_data.p);
    RMX_AM(RMX_FP_PTR, fp, 0x09EC, proc_damage) = (void *)RMX_VS(0x8056DDA8, ftRemixDededeDSPOnHit);

    RMX_CF(0x8015D35C, void (*)(FTStruct *, Vec3f *), ftSamusSpecialNGetChargeShotPosition)(fp, &locals.pos);

    charge = RMX_FWM(RMX_FP_S32, s32, RMX_AM(RMX_FP_PTR, *(GObj * volatile *)&locals.gobj_copy, 0x84, user_data.p), 0x0AE4);

    locals.offset.x = 0.0F;
    locals.offset.y = 65.0F;
    locals.offset.z = 0.0F;

    item_info = RMX_WADDLE_DEE_ITEM_INFO;
    if (charge == 0)
    {
        goto create_minion;
    }

    item_info = RMX_WADDLE_DOO_ITEM_INFO;
    if (charge == 1)
    {
        goto create_minion;
    }

#ifdef PORT
    item = itRemixGordoMakeItem(locals.gobj_copy, &locals.pos, &locals.offset, 0);
#else
    item = rmxItemGordoStageSetting(*(GObj * volatile *)&locals.gobj_copy, RMX_GORDO_ITEM_INFO, &locals.pos, &locals.offset);
#endif
    goto end;

create_minion:
#ifdef PORT
    item = item_info(locals.gobj_copy, &locals.pos, &locals.offset, 0);
#else
    item = rmxItemWaddleDeeStageSetting(*(GObj * volatile *)&locals.gobj_copy, item_info, &locals.pos, &locals.offset);
#endif
end:
    RMX_FWMA(RMX_FP_PTR, GObj *, fp, 0x0B20, srdBsrDededeDSPMinion, sizeof(GObj *)) = item;
}
