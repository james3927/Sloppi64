/* SRD twin of src/remix/hook-parents/itLinkBombExplodeWaitUpdateScale.c (written by make_twin.py).
 * source-sha256-lf: 77c13272c067c0071e831e3942c1fd0970da8b60cbe7a7eb876fce4e25ba5356
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_itLinkBombExplodeWaitUpdateScale -> BSR's itLinkBombExplodeWaitUpdateScale through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: itLinkBombExplodeWaitUpdateScale (vanilla 0x801859C0, ovl3, ROM 0x100400, 192 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/it/itfighter/itlinkbomb.c, with the one Remix 2.0.1 patch folded in:
//
//   0x801859DC  LinkShared.bomb_flash_  (src/linkshared.asm:382), fragment 0x8053AE0C, 88 bytes.
//               Replaces `lw t6, -0x493c(t6)` (dItLinkBombItemDesc.p_file) and the following `lhu a2, 0x354(v1)`:
//               p_file now comes from the item description chosen by the owner's character id at ip+0x100
//               (YLINK / ELINK / JLINK have their own; anything else uses dItLinkBombItemDesc), so the bloat scales
//               are read from that Link's file.
//
// Live-ins: the fragment reads v1 = itGetStruct(item_gobj), set by the parent on every path to the site. No external
// live-ins. The parent is a leaf.
#include <it/item.h>
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

#define RMX_FTKIND_YLINK 0x1F // Character.id.YLINK
#define RMX_FTKIND_ELINK 0x23 // Character.id.ELINK
#define RMX_FTKIND_JLINK 0x27 // Character.id.JLINK
#define RMX_IT_OWNER_FTKIND(ip) (*(s32*)((u8*)(ip) + 0x100)) // character id Remix stores in the item struct

extern ITDesc dItLinkBombItemDesc;
extern ITDesc rmxYLinkBombDesc; // YoungLinkDSP.item_info_array
extern ITDesc rmxELinkBombDesc; // LinkShared.bomb_struct_elink
extern ITDesc rmxJLinkBombDesc; // LinkShared.bomb_struct_jlink

void rmxHP_itLinkBombExplodeWaitUpdateScale(GObj *item_gobj)
{
    DObj *dobj = DObjGetStruct(item_gobj);
    ITStruct *ip = itGetStruct(item_gobj);

    if (ip->item_vars.linkbomb.scale_int == 0)
    {
        ITDesc *desc;
        f32 *scales;
        s32 scale_id;

        // LinkShared.bomb_flash_ (src/linkshared.asm:382)
        switch (RMX_AM1(RMX_IT_OWNER_FTKIND, s32, ip, coll_data.cliff_id, 0))
        {
        case RMX_FTKIND_YLINK: desc = &rmxYLinkBombDesc; break;
        case RMX_FTKIND_ELINK: desc = &rmxELinkBombDesc; break;
        case RMX_FTKIND_JLINK: desc = &rmxJLinkBombDesc; break;
        default: desc = &dItLinkBombItemDesc; break;
        }

        scales = (f32*) ((uintptr_t)*desc->p_file + (intptr_t)RMX_LL(llLinkMainBombBloatScales));
        scale_id = (ip->item_vars.linkbomb.scale_id > ITLINKBOMB_SCALE_INDEX_REWIND) ?
                   (ITLINKBOMB_SCALE_INDEX_MAX - ip->item_vars.linkbomb.scale_id) :
                   ip->item_vars.linkbomb.scale_id;

        if (ip->is_hold)
        {
            dobj->child->scale.vec.f.x = dobj->child->scale.vec.f.y = scales[scale_id];
        }
        else dobj->scale.vec.f.x = dobj->scale.vec.f.y = scales[scale_id];

        ip->item_vars.linkbomb.scale_int = ITLINKBOMB_SCALE_INT;

        if (ip->item_vars.linkbomb.scale_id >= ITLINKBOMB_SCALE_INDEX_MAX)
        {
            ip->item_vars.linkbomb.scale_id = 0;
        }
        else ip->item_vars.linkbomb.scale_id += 1;
    }
    ip->item_vars.linkbomb.scale_int--;
}
