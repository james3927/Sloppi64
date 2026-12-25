/* SRD twin of src/remix/hook-parents/ftMainUpdateAbsorbStatWeapon.c (written by make_twin.py).
 * source-sha256-lf: 4d2945422add0c3b2a05c7f2ae906cdd783ad277c6e7e39022dfe13dbf3f3fd6
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainUpdateAbsorbStatWeapon -> BSR's ftMainUpdateAbsorbStatWeapon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainUpdateAbsorbStatWeapon (vanilla 0x800E3308, ovl2, ROM 0x05EB08, 272 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c (a fighter absorbs a projectile: Ness PSI Magnet and the Remix
// absorbers), with every Remix 2.0.1 patch inside it folded in. ROM diff base vs Remix over the parent: exactly
// these six words (three patch sites, all inside the `!can_not_heal` block).
//
//   0x800E33AC  PianoDSP.absorb_behaviour_ (Piano/PianoSpecial.asm:1099)  jal 0x805525EC, delay `mtc1 t8, f8` (vanilla).
//               Re-executes `lw t9, 0x2C(s0)`. fkind == PIANO (0x36): ra += 0x14 and _piano (0x80552608): heal is
//               trunc(damage * 0.75), and fp+0xADC (Piano's bonus ammo, f32) += damage * 0x3EAAAAAB (1/3), capped
//               at 5.0; returns to 0x800E33C8 (the subu), skipping the 2x multiply. Other fkinds return to 0x800E33B4.
//   0x800E33B4  Lucas.psi_magnet_multiplier_ (Lucas/Lucas.asm:672)  j 0x8054B80C, delay `cvt.s.w f0, f8` (vanilla).
//               f10 = f0 + f0 (vanilla), but fkind == LUCAS (0x26): f10 = f0 * 2.5 (0x40200000); back to 0x800E33BC.
//               It saves and restores t1, t2, f2 below sp (nothing the parent keeps).
//   0x800E33DC  PokemonAnnouncer.recovery_announcement_magnet_ (PokemonAnnouncer.asm:1540)  j 0x80510C94, nop.
//               If toggle_announcer_() == 0: announcer_main_(STANDARD 3, 1, recovery_call) and, when it returns
//               v0 == 0, play FGM v1 (func_800269C0). Then the vanilla `lbu t4, 0xD(s0); lui t3, 0x800A`, back to
//               0x800E33E4. It saves/restores v0 (the clamped percent), a0, a1, a2, v1, t1: none are live after it.
//
// announcer_main_ returns two values (v0 = 0 when the call is to be made, v1 = FGM ID). The C declares it as
// returning u64: under the o32 ABI (big endian) that is v0 = high word, v1 = low word (read through a union;
// a shift would call __ull_rshift).
//
// Live-in registers: none. The fragments read s0 = fp (the parent's `move s0, a2`), f8 = damage and f0 (set by the
// parent or its delay slots), ra (the Piano jal's own link). One caller: ftMainSearchHitWeapon, jal at
// 0x800E53C0 (ROM 0x060BC0); no Remix code calls or tail-jumps to the parent; no pointer table holds it.
// The only Remix `j` into the parent's interior are the Lucas and announcer returns (0x800E33BC, 0x800E33E4).
// Callee side: no Remix patch in wpMainGetStaledDamage or wpProcessUpdateHitInteractStats. The Remix routines the
// announcer calls read only their arguments (toggle_announcer_: none; announcer_main_ STANDARD: a0, a1, a2).
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_FTKIND_LUCAS 0x26
#define RMX_FTKIND_PIANO 0x36

#define RMX_PIANO_BONUS_AMMO(fp) (*(f32*)((uintptr_t)(fp) + 0xADC))  // Piano's bonus_ammo (PianoSpecial.asm)

extern alSoundEffect* RMX_XN(func_800269C0_275C0)(u16);

// Remix routines and data (bound by the manifest's data_syms)
extern s32 rmxPokemonAnnouncerToggleAnnouncer(void);                       // PokemonAnnouncer.toggle_announcer_
extern u64 rmxPokemonAnnouncerMain(s32 type, s32 count, void *calls);      // PokemonAnnouncer.announcer_main_ (v0:v1)
extern u8 rmxPokemonAnnouncerRecoveryCall[];                               // PokemonAnnouncer.recovery_call

void rmxHP_ftMainUpdateAbsorbStatWeapon(WPStruct *wp, WPAttackColl *wp_attack_coll, FTStruct *fp, GObj *fighter_gobj)
{
    s32 damage = wpMainGetStaledDamage(wp);
    s32 heal;
    s32 percent;

    wpProcessUpdateHitInteractStats(wp, wp_attack_coll, fighter_gobj, nGMHitTypeAbsorb, 0);

    wp->absorb_gobj = fighter_gobj;

    fp->absorb_lr = (DObjGetStruct(fighter_gobj)->translate.vec.f.x < DObjGetStruct(wp->weapon_gobj)->translate.vec.f.x) ? +1 : -1;

    if (!(wp_attack_coll->can_not_heal))
    {
        if (fp->fkind == RMX_FTKIND_PIANO)          // PianoDSP.absorb_behaviour_._piano
        {
            f32 fdamage = damage;
            f32 ammo;

            heal = (s32)(fdamage * 0.75F);

            ammo = RMX_FWM1(RMX_PIANO_BONUS_AMMO, f32, fp, 0xADC) + (fdamage * 0.33333334F);

            if (5.0F <= ammo)
            {
                ammo = 5.0F;
            }
            RMX_FWM1(RMX_PIANO_BONUS_AMMO, f32, fp, 0xADC) = ammo;
        }
        else if (fp->fkind == RMX_FTKIND_LUCAS)     // Lucas.psi_magnet_multiplier_
        {
            heal = (s32)(damage * 2.5F);
        }
        else heal = (s32)(damage * 2.0F);

        percent = fp->percent_damage - heal;
        fp->percent_damage = percent;

        if (percent < 0)
        {
            fp->percent_damage = 0;
            percent = 0;
        }
        if (rmxPokemonAnnouncerToggleAnnouncer() == 0) // PokemonAnnouncer.recovery_announcement_magnet_
        {
            union { u64 d; struct { u32 v0, v1; } w; } call;

            call.d = rmxPokemonAnnouncerMain(3, 1, rmxPokemonAnnouncerRecoveryCall);

            if (call.w.v0 == 0)
            {
                func_800269C0_275C0(call.w.v1);
            }
        }
        gSCManagerBattleState->players[fp->player].stock_damage_all = percent;
    }
}
