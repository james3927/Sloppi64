/* SRD twin of src/remix/hook-parents/wpProcessProcWeaponMain.c (written by make_twin.py).
 * source-sha256-lf: a2827e5045b8a88d3e6a93326472cf891acabbb017a62034ffe00e41cc4d6db4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpProcessProcWeaponMain -> BSR's wpProcessProcWeaponMain through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpProcessProcWeaponMain (wp/wpprocess.c, ovl3 vram 0x801662BC, rom 0x0E0CFC, 728 bytes).
// Folded Remix 2.0.1 patch (the ROM diff against the base ROM is exactly these 2 words):
//   0x80166450  j 0x8048F100 Hazards.blast_zone_destroy_prevent (src/Hazards.asm:6190, 64 B) over `cvt.s.w f16, f10`
//   0x80166454  `cvt.s.w f16, f10` (moved into the delay slot; the displaced `c.lt.s f2, f16` is the fragment's first word)
// At the first blast-zone test (translate->y < map_bound_bottom) the fragment checks wp->kind (0xC(a2)) == 0x2A, the
// Chain Chomp stage-hazard weapon (Hazards.asm: "prevents Chain Chomp weapon ... from being destroyed when traversing
// stage blast zones"): if so it skips all six bound tests and jumps to the proc_map block (0x80166530, with v0 =
// wp->proc_map from 0x27C(a2) in the delay slot); otherwise it returns to 0x80166458 with the compare flag set.
//
// Register contract (0x80166430..0x80166530 and 0x8048F100..0x8048F13C): reads a2 (= wp) and the parent's f2/f16; it
// spills and restores t0/t1 in 16 bytes below sp and writes v0 only on the skip path, where the parent reads it next.
// No caller live-in or live-out.
#include <wp/weapon.h>
#include <it/item.h>
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_WP_KIND_CHAIN_CHOMP 0x2A

// The asm calls proc_update, proc_dead and proc_map with a2 = wp still live (vanilla register allocation), and one
// Remix callback relies on it: Hazards.chainchomp_hitbox_main_ (0x8048EFC0, the Chain Chomp's proc_update) does
// `sw a2, 12(sp)` and later `lw t8, 12(sp); lw t7, 0x268(t8)`, i.e. reads wp from a2. The C therefore passes wp as a
// third argument (a2) on all three calls; a1 is not set by the asm before these calls (whatever the previous callee
// left), so the C passes 0 there. Closed scan of 79 callbacks (every WPDesc reaching wpManagerMakeWeapon, incl. the
// descs behind Remix j-detour a1 helpers, and every constant store to the three slots) for reads of a1, a2, a3, v0,
// v1, at, t0-t9 before writing them: none reads a1; a2 only the Chain Chomp; a3 only as the vararg spill in
// syDebugPrintf, reached from vanilla 0x80169D08 via mpCollisionCheckExistLineID on its invalid-line error path, whose
// format consumes only the line id. So a1/a3 carry no value any callback uses (docs/review/s8-fold-2026-12-08.md).
typedef sb32 (*RmxWeaponProc)(GObj *weapon_gobj, s32 unused, WPStruct *wp);
#define RMX_WP_CALL(proc, weapon_gobj, wp) (((RmxWeaponProc)(proc))((weapon_gobj), 0, (wp)))

void rmxHP_wpProcessProcWeaponMain(GObj *weapon_gobj)
{
    WPStruct *wp = wpGetStruct(weapon_gobj);

    if (!(wp->is_hitlag_weapon))
    {
        Vec3f *translate;

        gcPlayAnimAll(weapon_gobj);

        if (wp->proc_update != NULL)
        {
            if (RMX_WP_DISPATCH(wp->proc_update, weapon_gobj, wp) != FALSE)
            {
                wpMainDestroyWeapon(weapon_gobj);
                return;
            }
        }
        translate = &DObjGetStruct(weapon_gobj)->translate.vec.f;

        wp->coll_data.pos_prev = *translate;

        translate->x += wp->physics.vel_air.x;
        translate->y += wp->physics.vel_air.y;
        translate->z += wp->physics.vel_air.z;

        wp->coll_data.pos_diff.x = translate->x - wp->coll_data.pos_prev.x;
        wp->coll_data.pos_diff.y = translate->y - wp->coll_data.pos_prev.y;
        wp->coll_data.pos_diff.z = translate->z - wp->coll_data.pos_prev.z;

        if
        (
            (wp->ga == nMPKineticsGround) &&
            (wp->coll_data.floor_line_id != -1) &&
            (wp->coll_data.floor_line_id != -2) &&
            (mpCollisionCheckExistLineID(wp->coll_data.floor_line_id) != FALSE)
        )
        {
            mpCollisionGetSpeedLineID(wp->coll_data.floor_line_id, &wp->coll_data.vel_speed);

            translate->x += wp->coll_data.vel_speed.x;
            translate->y += wp->coll_data.vel_speed.y;
            translate->z += wp->coll_data.vel_speed.z;
        }
        else wp->coll_data.vel_speed.x = wp->coll_data.vel_speed.y = wp->coll_data.vel_speed.z = 0.0F;

        // Hazards.blast_zone_destroy_prevent (0x8048F100): the Chain Chomp skips the blast-zone tests
        if (wp->kind != RMX_WP_KIND_CHAIN_CHOMP)
        {
            if
            (
                (translate->y < gMPCollisionGroundData->map_bound_bottom) ||
                (translate->x > gMPCollisionGroundData->map_bound_right)  ||
                (translate->x < gMPCollisionGroundData->map_bound_left)   ||
                (translate->y > gMPCollisionGroundData->map_bound_top)    ||
                (translate->z < -20000.0F)                                ||
                (translate->z > 20000.0F)
            )
            {
                if ((wp->proc_dead == NULL) || (RMX_WP_DISPATCH(wp->proc_dead, weapon_gobj, wp) != FALSE))
                {
                    wpMainDestroyWeapon(weapon_gobj);
                    return;
                }
            }
        }
        if (wp->proc_map != NULL)
        {
            wp->coll_data.mask_prev = wp->coll_data.mask_curr;
            wp->coll_data.mask_curr = 0;
            wp->coll_data.is_coll_end = FALSE;
            wp->coll_data.mask_stat = 0;
            wp->coll_data.mask_unk = 0;

            if (RMX_WP_DISPATCH(wp->proc_map, weapon_gobj, wp) != FALSE)
            {
                wpMainDestroyWeapon(weapon_gobj);
                return;
            }
        }
        wpProcessUpdateHitPositions(weapon_gobj);
        wpProcessUpdateAttackRecords(weapon_gobj);
    }
}
