/* SRD twin of src/remix/hook-parents/itMainSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 6623ca4653c077361658178abcc16aa639a670c5bc3334fdb5d712ca75a94a0b
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_itMainSetStatus -> BSR's itMainSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: itMainSetStatus (vanilla 0x80172EC8, ovl3, ROM 0x0ED908, 208 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/it/itmain.c, with the one Remix 2.0.1 patch folded in:
//
//   0x80172EC8  YoungLinkDSP.state_change_  (src/YoungLink/YoungLinkSpecial.asm:625), fragment 0x805427D8, 52 bytes.
//               At the parent entry: if ip->kind == 0x15 (the Link bomb item id, reused for the Bombchu) and the
//               owner's character id at ip+0x100 is YLINK (0x1F), status_desc is replaced by
//               YoungLinkDSP.item_state_table (0x80542210).
//
// Live-ins: the fragment reads a0 and a1 / a2 pass through (the parent's own arguments). No external live-ins. Remix
// code calls this function by `jal` (normal entry); the only jump into the interior is the fragment's own return
// (0x80172ED0).
#include <it/item.h>
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_ITKIND_BOMBCHU 0x15 // BOMBCHU_ID (Link bomb item id)
#define RMX_FTKIND_YLINK   0x1F // Character.id.YLINK
#define RMX_IT_OWNER_FTKIND(ip) (*(s32*)((u8*)(ip) + 0x100)) // character id Remix stores in the item struct

extern ITStatusDesc rmxYLinkBombchuStatusDescs[]; // YoungLinkDSP.item_state_table

void rmxHP_itMainSetStatus(GObj *item_gobj, ITStatusDesc *status_desc, s32 status_id)
{
    ITStruct *ip = itGetStruct(item_gobj);

    // YoungLinkDSP.state_change_ (src/YoungLink/YoungLinkSpecial.asm:625)
    if ((ip->kind == RMX_ITKIND_BOMBCHU) && (RMX_AM1(RMX_IT_OWNER_FTKIND, s32, ip, coll_data.cliff_id, 0) == RMX_FTKIND_YLINK))
    {
        status_desc = rmxYLinkBombchuStatusDescs;
    }

    ip->proc_update    = status_desc[status_id].proc_update;
    ip->proc_map       = status_desc[status_id].proc_map;
    ip->proc_hit       = status_desc[status_id].proc_hit;
    ip->proc_shield    = status_desc[status_id].proc_shield;
    ip->proc_hop       = status_desc[status_id].proc_hop;
    ip->proc_setoff    = status_desc[status_id].proc_setoff;
    ip->proc_reflector = status_desc[status_id].proc_reflector;
    ip->proc_damage    = status_desc[status_id].proc_damage;

    ip->is_thrown = FALSE;

    ip->attack_coll.stat_flags.attack_id = nFTStatusAttackIDNull;
    ip->attack_coll.stat_flags.is_smash_attack = ip->attack_coll.stat_flags.ga = ip->attack_coll.stat_flags.is_projectile = FALSE;

    ip->attack_coll.stat_count = ftParamGetStatUpdateCount();
}
