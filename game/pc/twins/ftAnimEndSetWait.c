/* SRD twin of src/remix/hook-parents/ftAnimEndSetWait.c (written by make_twin.py).
 * source-sha256-lf: adcd322a1b184a6cb2e506fa1484b3ccd9fb2e75994dea3d3c9e268616407ec1
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftAnimEndSetWait -> BSR's ftAnimEndSetWait through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftAnimEndSetWait (vanilla 0x800D94C4, ovl2, ROM 0x054CC4, 36 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftanimend.c, with one Remix 2.0.1 patch folded in:
//
//   0x800D94D0  ChargeSmashAttacks.smash_attack_main (src/ChargeSmashAttacks.asm:47, fragment 0x805154BC, 52 bytes), `j`:
//               Checks the word at DObjGetStruct(fighter_gobj)+0x78 (anim_speed bits): if 0, skips
//               ftAnimEndCheckSetStatus and goes straight to ChargeSmashAttacks.smash_attack_logic(fighter_gobj).
//               Otherwise runs ftAnimEndCheckSetStatus(fighter_gobj, ftCommonWaitSetStatus); if it returns FALSE
//               (did not transition to Wait), calls ChargeSmashAttacks.smash_attack_logic(fighter_gobj).
//
// Live-ins: none (a0 = fighter_gobj; ftAnimEndCheckSetStatus preserves a0 on its return-FALSE path).
#include <ft/fighter.h>
#include "rmx.h"

extern sb32 ftAnimEndCheckSetStatus(GObj *fighter_gobj, void (*proc_status)(GObj*));
extern void rmxChargeSmashLogic(GObj *fighter_gobj);  // ChargeSmashAttacks.smash_attack_logic

// 0x800D94C4
void rmxHP_ftAnimEndSetWait(GObj *fighter_gobj)
{
    if (*(s32*)(RMX_AT(DObjGetStruct(fighter_gobj), 0x78, anim_speed)) != 0)
    {
        if (ftAnimEndCheckSetStatus(fighter_gobj, ftCommonWaitSetStatus) != FALSE)
        {
            return;
        }
    }
    rmxChargeSmashLogic(fighter_gobj);
}
