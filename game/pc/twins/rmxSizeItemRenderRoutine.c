/* SRD twin of src/remix/callee/rmxSizeItemRenderRoutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4ffe4a042897493ec6765dca41d77187efd8533acbb137961083d14540f171cf
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Size.item.render_routine_ (0x80506848), rmxSizeItemRenderRoutine from src/remix/verified/bulk330_size.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define Size_multiplier_table ((f32 *)RMX_RA(0x80504F54))
void rmxSizeItemRenderRoutine(GObj *item_gobj)
{
    GObj *item_gobj_local;
    ITStruct *item_struct;
    GObj *player_gobj;
    FTStruct *player_struct;
    s32 port;
    ITAttributes *item_attributes;
    f32 size_mult;
    s32 ecb_top;
    s32 ecb_center;
    s32 ecb_bottom;
    s32 ecb_width;
    f32 f_top;
    f32 f_center;
    f32 f_bottom;
    f32 f_width;

    itDisplayColAnimOPAProcDisplay(item_gobj);

    item_gobj_local = item_gobj;
    item_struct = item_gobj_local->user_data.p;
    player_gobj = *(GObj **)RMX_AT(item_struct, 0x8, owner_gobj);
    player_struct = player_gobj->user_data.p;
    port = RMX_IX(player_struct, 0xD, player, 0);
    size_mult = Size_multiplier_table[port];
    item_attributes = *(void **)RMX_AT(item_struct, 0x2D4, attr);

    ecb_top = *(s16 *)RMX_AT(item_attributes, 0x2A, map_coll_top);
    ecb_center = *(s16 *)RMX_AT(item_attributes, 0x2C, map_coll_center);
    ecb_bottom = *(s16 *)RMX_AT(item_attributes, 0x2E, map_coll_bottom);
    ecb_width = *(s16 *)RMX_AT(item_attributes, 0x30, map_coll_width);

    f_top = (f32)ecb_top;
    f_center = (f32)ecb_center;
    f_bottom = (f32)ecb_bottom;
    f_width = (f32)ecb_width;

    f_top *= size_mult;
    f_center *= size_mult;
    f_bottom *= size_mult;
    f_width *= size_mult;

    *(f32 *)RMX_AT(item_struct, 0x70, coll_data.map_coll.top) = f_top;
    *(f32 *)RMX_AT(item_struct, 0x74, coll_data.map_coll.center) = f_center;
    *(f32 *)RMX_AT(item_struct, 0x78, coll_data.map_coll.bottom) = f_bottom;
    *(f32 *)RMX_AT(item_struct, 0x7C, coll_data.map_coll.width) = f_width;
}
