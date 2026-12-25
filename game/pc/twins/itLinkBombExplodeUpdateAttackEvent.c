/* SRD twin of src/remix/hook-parents/itLinkBombExplodeUpdateAttackEvent.c (written by make_twin.py).
 * source-sha256-lf: fe06d43104ef7b6aa1a1366d048cd2691ee8473c04f45ccca08385a60e3ea7b4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_itLinkBombExplodeUpdateAttackEvent -> BSR's itLinkBombExplodeUpdateAttackEvent through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: itLinkBombExplodeUpdateAttackEvent (vanilla 0x801863AC, ovl3, ROM 0x100DEC, 236 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/it/itfighter/itlinkbomb.c, with the one Remix 2.0.1 patch folded in:
//
//   0x801863B0  LinkShared.bomb_explosion_  (src/linkshared.asm:414), fragment 0x8053AE64, 84 bytes.
//               Replaces `lui t6, 0x8019; lw t6, -0x493c(t6)` (dItLinkBombItemDesc.p_file): p_file now comes from the
//               item description chosen by the owner's character id at ip+0x100 (YLINK / ELINK / JLINK have their
//               own; anything else uses dItLinkBombItemDesc), so the attack events are read from that Link's file.
//
// Live-ins: the fragment reads v0 = itGetStruct(item_gobj), set by the parent. No external live-ins. Leaf function.
// Other Remix routines also jump into this parent after the site (0x801863B8, from 0x8044BF9C, 0x8044E6B4,
// 0x8044F77C, 0x805576B4: they pick their own item description first). They keep running the original code there,
// which this injection (entry jump only) leaves in place.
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

void rmxHP_itLinkBombExplodeUpdateAttackEvent(GObj *item_gobj)
{
    ITStruct *ip = itGetStruct(item_gobj);
    ITDesc *desc;
    ITAttackEvent *ev;

    // LinkShared.bomb_explosion_ (src/linkshared.asm:414)
    switch (RMX_AM1(RMX_IT_OWNER_FTKIND, s32, ip, coll_data.cliff_id, 0))
    {
    case RMX_FTKIND_YLINK: desc = &rmxYLinkBombDesc; break;
    case RMX_FTKIND_ELINK: desc = &rmxELinkBombDesc; break;
    case RMX_FTKIND_JLINK: desc = &rmxJLinkBombDesc; break;
    default: desc = &dItLinkBombItemDesc; break;
    }

    ev = itGetAttackEvent(*desc, RMX_LL(llLinkMainBombAttackEvents));

    if (ip->multi == ev[ip->event_id].timer)
    {
        ip->attack_coll.angle = RMX_ANGLE10(ev[ip->event_id].angle);
        ip->attack_coll.damage = ev[ip->event_id].damage;
        ip->attack_coll.size = ev[ip->event_id].size;

        ip->attack_coll.can_rehit_item = TRUE;
        ip->attack_coll.can_hop = FALSE;
        ip->attack_coll.can_reflect = FALSE;
        ip->attack_coll.can_setoff = FALSE;

        ip->attack_coll.element = nGMHitElementFire;

        ip->event_id++;

        if (ip->event_id == 4)
            ip->event_id = 3;
    }
}
