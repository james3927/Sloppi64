/* SRD twin of src/remix/hook-parents/itProcessSearchHitFighter.c (written by make_twin.py).
 * source-sha256-lf: 1541eba37672065906bab2b82212b859359f67cc9989d6f3ec74c67b6953c9fa
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_itProcessSearchHitFighter -> BSR's itProcessSearchHitFighter through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: itProcessSearchHitFighter (vanilla 0x801705C4, ovl3, ROM 0x0EB004, 712 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/it/itprocess.c, with the one Remix 2.0.1 patch inside the function folded in:
//
//   0x80170698  GoemonDSP.item_hurtbox_patch_  (src/Goemon/GoemonSpecial.asm:2763), fragment 0x805723BC, 68 bytes.
//               Replaces `sll t0, t8, 18; bltzl t0, 0x80170850; lw t6, 0x94(sp)` (the fp->is_catchstatus test) with
//               `j fragment; nop; nop`. The fragment skips the catch-status test when fp->fkind == GOEMON (0x41) and
//               fp->status_id is Goemon.Action.DSPGround (0xEF) or DSPAir (0xF4), so Goemon's down special still
//               collides with item hurtboxes while it is in a grab-flagged status.
//
// Registers the fragment reads: s7 = fp (ftGetStruct(fighter_gobj)) and t8 = the word at fp+0x190 holding the
// is_catchstatus bit (bit 13; `sll 18` moves it to the sign). Both are set by this parent on every path to the site
// (0x80170654 / 0x80170660 / 0x80170684 bnel delay slots and 0x80170694), so there are no external live-ins.
// No other Remix code jumps into this function (extension scan: only the fragment's two `j` back, 0x801706A4 and
// 0x80170850), and the callees (gmCollisionCheckFighterAttackItemDamageCollide, itProcessUpdateDamageStatFighter)
// are unpatched in the Remix ROM.
#include <it/item.h>
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_FTKIND_GOEMON            0x41   // Character.id.GOEMON
#define RMX_GOEMON_STATUS_DSPGROUND  0xEF   // Goemon.Action.DSPGround
#define RMX_GOEMON_STATUS_DSPAIR     0xF4   // Goemon.Action.DSPAir

void rmxHP_itProcessSearchHitFighter(GObj *item_gobj) // Check fighters for hit detection
{
    GObj *fighter_gobj;
    GObj *owner_gobj;
    s32 i;
    s32 k;
    s32 unused;
    s32 j;
    GObj *other_gobj;
    u32 team;
    FTAttackColl *attack_coll;
    GMHitFlags fighter_victim_flags;
    ITDamageColl *damage_coll;
    ITStruct *ip = itGetStruct(item_gobj);
    FTStruct *fp;

    if (ip->damage_coll.interact_mask & GMHITCOLLISION_FLAG_FIGHTER)
    {
        fighter_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];

        while (fighter_gobj != NULL)
        {
            if ((fighter_gobj == ip->owner_gobj) && !(ip->is_damage_all)) goto next_gobj;

            fp = ftGetStruct(fighter_gobj);

            if ((gSCManagerBattleState->is_team_battle == TRUE) && (gSCManagerBattleState->is_team_attack == FALSE) && (((fp->throw_gobj != NULL) ? fp->throw_team : fp->team) == ip->team) && !(ip->is_damage_all)) goto next_gobj;

            // GoemonDSP.item_hurtbox_patch_ (GoemonSpecial.asm:2763): `lw t0, 0x8(s7); lli at, GOEMON; bne at, t0,
            // _check_grab` then `lw t0, 0x24(s7)` against DSPGround / DSPAir, `beq ... _end` (skip the grab check).
            // _check_grab is the original `sll t0, t8, 18; bltzl t0, 0x80170850`.
            if (!((fp->fkind == RMX_FTKIND_GOEMON) &&
                  ((fp->status_id == RMX_GOEMON_STATUS_DSPGROUND) || (fp->status_id == RMX_GOEMON_STATUS_DSPAIR))) &&
                (fp->is_catchstatus)) goto next_gobj;

            k = 0;

            if ((ip->owner_gobj != NULL) && (fp->throw_gobj != NULL) && (fp->throw_gobj == ip->owner_gobj)) goto next_gobj;

            for (i = 0; i < ARRAY_COUNT(gFTMainIsDamageDetect); i++)
            {
                attack_coll = &fp->attack_colls[i];

                if (attack_coll->attack_state != nGMAttackStateOff)
                {
                    if ((ip->ga == nMPKineticsAir) && (attack_coll->is_hit_air) || (ip->ga == nMPKineticsGround) && (attack_coll->is_hit_ground))
                    {
                        fighter_victim_flags.is_interact_hurt = fighter_victim_flags.is_interact_shield = FALSE;

                        fighter_victim_flags.group_id = 7;

                        for (j = 0; j < ARRAY_COUNT(attack_coll->attack_records); j++)
                        {
                            if (item_gobj == attack_coll->attack_records[j].victim_gobj)
                            {
                                fighter_victim_flags = attack_coll->attack_records[j].victim_flags;

                                break;
                            }
                        }
                        if ((!(fighter_victim_flags.is_interact_hurt)) && (!(fighter_victim_flags.is_interact_shield)) && (fighter_victim_flags.group_id == 7))
                        {
                            gFTMainIsDamageDetect[i] = TRUE;
                            k++;

                            continue;
                        }
                    }
                }
                gFTMainIsDamageDetect[i] = FALSE;
            }
            if (k != 0)
            {
                for (i = 0; i < ARRAY_COUNT(fp->attack_colls); i++)
                {
                    damage_coll = &ip->damage_coll;

                    if (gFTMainIsDamageDetect[i] != FALSE)
                    {
                        if (ip->damage_coll.hitstatus == nGMHitStatusNone) break;

                        if (damage_coll->hitstatus == nGMHitStatusIntangible) continue;

                        if (gmCollisionCheckFighterAttackItemDamageCollide(&fp->attack_colls[i], damage_coll, item_gobj) != FALSE)
                        {
                            itProcessUpdateDamageStatFighter(fp, &fp->attack_colls[i], ip, damage_coll, fighter_gobj, item_gobj);
                        }
                    }
                }
            }
        next_gobj:
            fighter_gobj = fighter_gobj->link_next;
        }
    }
}
