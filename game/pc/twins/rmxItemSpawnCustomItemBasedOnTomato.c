/* SRD twin of pc/callee/rmxItemSpawnCustomItemBasedOnTomato.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bb0f713a64bba3bf5bce2dcbdeb3c33114ca84340137a1d676b7e3da42eab367
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): Item.spawn_custom_item_based_on_tomato_ (0x80445000), rmxItemSpawnCustomItemBasedOnTomato from src/remix/verified/rc_80445000_item_spawn_custom_item_based_on_tomato.c.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#define _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_

/*
 * Derived from 2gifts/smashremix-plus-extra-3ds@d7c1ece
 * Smash Remix 2.0.1 Callback Family Translations (project batch 2, 28 Nov 2026: unplanned IN/UNSURE routines that pass triage_new.py)
 *
 * Types, structs, prototypes, and constants adhering to VetriTheRetri/ssb-decomp-re conventions.
 * Self-contained: only decomp-style types and engine prototypes (no ROM bytes).
 */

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

#ifdef PORT
#include <it/itmanager.h>
#include <if/ifcommon.h>
#endif
#include "rmx.h"
#endif

#ifdef PORT
/* The port's item registry has already picked the descriptor for this ID. */
GObj *rmxItemSpawnCustomItemBasedOnTomato(GObj *parent_gobj, Vec3f *pos, Vec3f *vel, u32 flags, ITDesc *desc)
{
    GObj *item_gobj;

    item_gobj = itManagerMakeItem(parent_gobj, desc, pos, vel, flags);
#else
GObj *rmxItemSpawnCustomItemBasedOnTomato(GObj *parent_gobj, Vec3f *pos, Vec3f *vel, u32 flags, s32 pad4, s32 pad5, s32 pad6, s32 pad7, s32 pad8, s32 item_id)
{
    GObj *item_gobj;

    item_gobj = RMX_CF(0x8016E174, GObj *(*)(GObj *, void *, Vec3f *, Vec3f *, u32), itManagerMakeItem)(
        parent_gobj,
        ((void **)0x80444BA8)[item_id - 0x2D],
        pos,
        vel,
        flags
    );
#endif

    if (item_gobj != NULL)
    {
        DObj *dobj;
        ITStruct *ip;
        Vec3f translate;

        dobj = *(DObj **)RMX_AT(item_gobj, 0x74, obj);
        ip = *(ITStruct **)RMX_AT(item_gobj, 0x84, user_data.p);
        translate = *(Vec3f *)RMX_AT(dobj, 0x1C, translate.vec.f);

#ifdef PORT
        gcAddXObjForDObjFixed(dobj, 0x2E, 0);
#else
        RMX_CF(0x80008CC0, void (*)(DObj *, s32, s32), gcAddXObjForDObjFixed)(dobj, 0x2E, 0);
#endif

        *(Vec3f *)RMX_AT(dobj, 0x1C, translate.vec.f) = translate;

#ifdef PORT
        ip->is_unused_item_bool = TRUE;
        ip->arrow_gobj = ifCommonItemArrowMakeInterface(ip);
#else
        RMX_BS(u8, ip, 0x2D3, 4, ((ip)->is_unused_item_bool = 1));
        *(GObj **)(RMX_AT(ip, 0x348, arrow_gobj)) = RMX_CF(0x80111EC0, GObj *(*)(ITStruct *), ifCommonItemArrowMakeInterface)(ip);
#endif
    }

    return item_gobj;
}
