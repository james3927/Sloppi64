/* SRD twin of src/remix/hook-parents/ftMainProcPhysicsMapDefault.c (practice_overlay_layout.py).
 * source-sha256-lf: ac3ce5a4a1f0f000e6b0b31689157f59d173addef964b04e1f4d9a2f1c0c87de
 * PC runs only the Toggles.guard of Practice.overlay_colour_ [0x80493228, 0x80493250). */
#ifdef PORT
#include <PR/ultratypes.h>
#include "rmx.h"

#undef rmxTogglePracticeOverlay
extern void *srd_home_rmxTogglePracticeOverlay(void);
#define rmxTogglePracticeOverlay ((const s32 *)srd_home_rmxTogglePracticeOverlay())

s32 rmxPracticeOverlayEnabled(void)
{
#else
// Hook parent: ftMainProcPhysicsMapDefault (ft/ftmain.c, ovl2 vram 0x800E2604, rom 0x05DE04, 92 bytes).
// Folded Remix 2.0.1 patch (the ROM diff against the base ROM is exactly these 2 words):
//   0x800E260C  j 0x80493220 Practice.overlay_colour_ (src/Practice.asm:26, 472 B up to its `nop` at 0x804933F4; the
//               two per-player flag words after it are data) over `lw v0, 0x84(a0)`; nop over `lw t6, 0x844(v0)`
//               (both re-run as the fragment's first two words). Returns `j 0x800E2614`.
// With Toggles.entry_practice_overlay off (value 0, ROM default) the fragment only re-runs the two loads. With it on it
// picks an overlay colour from the fighter state (written to fp+0xA68, with bit 31 of fp+0xA88 set) and keeps two
// per-player byte flags (Practice.overlay_colour_.flag_overlay / .flag_perfect_land):
//   flag_overlay[player] set: clear it and bit 31 of fp+0xA88 first.
//   any of the bytes fp+0x5AF, 0x5B7, 0x5BB != 1: 0x0000FFFF if ((b-1)|...) & 2, else 0x00FF00FF.
//   else fp+0x7EC != 0 (hitstun): 0xFF0000FF if the halfword fp+0xB1A != 0, else none.
//   else halfword fp+0x18C & 0x480: 0x00FFFFFF.
//   else by status (fp+0x24): 0x0A stand: 0xFFFF00FF unless flag_perfect_land[player]; 0x12 turn: frame (fp+0x1C) >=
//   3 if byte fp+0x0B == 3 else >= 5; 0x1F: frame >= 4; 0x20: frame >= 8; then 0xFFFF00FF; any other status: none.
//   Always last: flag_perfect_land[player] = (u8)fp+0x14C (ga).
// Register contract (0x800E2604..0x800E265C and 0x80493220..0x804933F4): reads a0; v0 = fp and t6 = fp+0x844 are
// re-run by the fragment; it spills at and t0-t4 below sp and restores them. No caller live-in, no live-out.
// Static: `li t2, 7` at 0x80493390 (delay slot of the _turn `beq`) is dead (t2 is next written by `lui t2, 0x8000` at
// _store or restored at _skip), listed as dead_consts 0x7.
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <it/item.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include <sys/controller.h>

extern s32 rmxTogglePracticeOverlay[];  // Toggles.entry_practice_overlay (+4: value)
extern u8 rmxOverlayFlagPerfectLand[];  // Practice.overlay_colour_.flag_perfect_land (4 bytes)
extern u8 rmxOverlayFlagOverlay[];      // Practice.overlay_colour_.flag_overlay (4 bytes)

#define RMX_FP(type, off) (*(type *)((u8 *)fp + (off)))

void rmxHP_ftMainProcPhysicsMapDefault(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    // Practice.overlay_colour_ (0x80493220)
#endif
    if (rmxTogglePracticeOverlay[1] != 0)
#ifdef PORT
    {
        return 1;
    }
    return 0;
}
#else
    {
        u8 *flag_overlay = &rmxOverlayFlagOverlay[fp->player];
        u8 *flag_perfect_land = &rmxOverlayFlagPerfectLand[fp->player];
        s32 vuln;
        s32 color;
        s32 min_frame;
        s32 status_id;

        if (*flag_overlay != 0)                                     // _reset_flag
        {
            *flag_overlay = 0;
            RMX_FP(u32, 0xA88) &= 0x7FFFFFFF;
        }
        vuln = (RMX_FP(u8, 0x5AF) - 1) | (RMX_FP(u8, 0x5B7) - 1) | (RMX_FP(u8, 0x5BB) - 1);

        if (vuln != 0)                                              // _check_vulnerability
        {
            color = (vuln & 2) ? 0x0000FFFF : 0x00FF00FF;
            goto store;
        }
        if (RMX_FP(s32, 0x7EC) != 0)                                // _check_knockback -> _hitstun
        {
            if (RMX_FP(u16, 0xB1A) == 0)
            {
                goto end;
            }
            color = 0xFF0000FF;
            goto store;
        }
        if (RMX_FP(u16, 0x18C) & 0x480)                             // _check_reflect_absorb
        {
            color = 0x00FFFFFF;
            goto store;
        }
        status_id = RMX_FP(s32, 0x24);                              // _check_action

        if (status_id == 0xA)                                       // _stand
        {
            if (*flag_perfect_land != 0)
            {
                goto end;
            }
            color = 0xFFFF00FF;
            goto store;
        }
        if (status_id == 0x12)                                      // _turn
        {
            min_frame = (RMX_FP(u8, 0xB) == 3) ? 3 : 5;
        }
        else if (status_id == 0x1F)
        {
            min_frame = 4;
        }
        else if (status_id == 0x20)
        {
            min_frame = 8;
        }
        else goto end;

        if (RMX_FP(s32, 0x1C) < min_frame)                          // _neutral_faf
        {
            goto end;
        }
        color = 0xFFFF00FF;                                         // _neutral

    store:
        RMX_FP(s32, 0xA68) = color;
        RMX_FP(u32, 0xA88) |= 0x80000000;
        *flag_overlay = 1;

    end:
        *flag_perfect_land = RMX_FP(s32, 0x14C);
    }
    if ((fp->capture_gobj == NULL || fp->is_catch_or_capture) && (fp->catch_gobj == NULL || !(fp->is_catch_or_capture)))
    {
        ftMainProcPhysicsMap(fighter_gobj);
    }
}
#endif
