/* SRD twin of src/remix/hook-parents/ftCommonDownBounceSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 1fd998c37104d01dea6082d4881b872822083519afd691b4feb4348f86bd851c
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDownBounceSetStatus -> BSR's ftCommonDownBounceSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parents (one manifest, two members, ovl3):
//   ftCommonDownBounceCheckUpOrDown  vanilla 0x80144398, ROM 0x0BEDD8, 144 bytes (leaf, no frame)
//   ftCommonDownBounceSetStatus      vanilla 0x80144498, ROM 0x0BEED8, 152 bytes (frame 0x28, ra + s0 = fp)
//
// Vanilla bodies from ref/ssb-decomp-re src/ft/ftcommon/ftcommondownwaitbounce.c, with every Remix 2.0.1 site in both
// folded in (analysis/hooks.csv; bytes read from roms/Smash Remix 2.0.1.z64):
//
//   0x801443CC  Sandbag.sandbag_land  (src/Sandbag/Sandbag.asm:158, fragment 0x80563DC4, 104 bytes)   member 1
//       `lw at, 8(s0)` with s0 = the CALLER's fp: fkind 0x3C (Sandbag) only. a = |joints[4]->rotate.x + pi|
//       (pi = 0x40490FD0). a <= 0.2pi (0x3F20D97C) -> status 0xE0 (Sandbag HeadStand); else 0.8pi (0x4020D97C) <= a
//       -> status 0x0A (Idle). Either way `j 0x801444E0`: into SetStatus, just before its ftMainSetStatus call,
//       skipping this function's flag and SetStatus's U/D choice. Otherwise back to 0x801443D4 (vanilla).
//       Here: member 1 returns the status (0xE0 / 0x0A) instead of the flag, and member 2 passes it to ftMainSetStatus.
//   0x801444FC  Sandbag.sandbag_land._damage_multiplier  (Sandbag.asm:165, fragment 0x80563E2C, 48 bytes)  member 2
//       jal-entered; damage_mul stays 0.5 unless fkind 0x3C and (new) status_id 0x0A or 0xE0, then 1.0 (0x3F80).
//   0x80144504  JabLock.down_initial_  (src/JabLock.asm:7, fragment 0x80512A04, 28 bytes)                  member 2
//       after attack_buffer (0xB18) = 0: if the word at Toggles.entry_jab_lock + 4 (0x804626E0) != 0, the lock bool
//       at FTStruct + 0xB28 (status_vars + 0x10) = FALSE.
//
// Rule 2 scan (ROM 0x02C00000..+4 MB, j/jal into 0x80144398..0x80144530): only the three folded fragments' jumps back
// (0x80563E1C -> 0x801443D4, 0x80563E24 -> 0x801444E0, 0x80512A18 -> 0x8014450C) and two `jal 0x80144498`
// (0x80512248, 0x80518A24: calls to member 2's entry, fine).
//
// The caller's s0 (the other caller of member 1 is ftCommonShieldBreakDownSetStatus 0x801496A4):
// Remix's fragment reads the fighter id through whatever s0 holds when member 1 runs. From member 2 that is member 2's
// fp (the same fp member 1 computes). From ShieldBreakDownSetStatus (which never sets s0) it is the s0 of the code
// that ran the proc_map callback: ftMainProcPhysicsMap keeps an address inside the fighter struct there (s1 + 0x54 /
// + 0x98, not fp), so Remix reads some FTStruct word as the "id"; it equals 0x3C only by coincidence, and then Remix
// would jump into SetStatus's body with ShieldBreakDown's 0x20 frame (crash territory).
// DECISION: on the ShieldBreakDown path this C treats the fighter as NOT Sandbag (vanilla flag, 0 or 1), whatever its
// fkind. The Sandbag check runs only when member 2 is the caller.
// How member 1 knows its caller (no global): member 2 passes its own fighter_gobj as a second argument (a1), and
// member 1 takes the Sandbag path only when a1 == a0. ShieldBreakDownSetStatus passes one argument; at its
// `jal 0x80144398` (0x801496CC) a1 holds fp (`lw a1, 0x84(a0)` at 0x801496B0; the only call before it,
// mpCommonSetFighterGround 0x800DEE98, is a leaf that does not write a1), and fp != fighter_gobj, so that path always
// gets the vanilla flag. Both of those bodies are byte-identical in Remix 2.0.1 and the base ROM, and the only callers
// of 0x80144398 are these two (decomp; the Rule 2 scan finds no Remix j/jal to it). Reading an argument the caller
// did not pass is outside C proper, but it is the same register-level live-in Remix relies on (s0), moved to a
// register whose value at the other call site is proven from the bytes.
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FKIND_SANDBAG        0x3C
#define RMX_SANDBAG_HEADSTAND    0xE0            // Sandbag Action.HeadStand
#define RMX_STATUS_IDLE          0x0A            // Action.Idle
#define RMX_PI                   3.14159012F     // 0x40490FD0 (Remix's pi, not M_PI)
#define RMX_PI_X_0_2             0.628318548F    // 0x3F20D97C
#define RMX_PI_X_0_8             2.51327419F     // 0x4020D97C
#define RMX_JABLOCK_BOOL         0xB28           // FTStruct + 0xB28: JabLock lock bool (status_vars + 0x10)

// Toggles.entry_jab_lock (data_syms); the toggle value is the word at +4.
extern s32 rmxToggleJabLock[];

// Member 1 as member 2 calls it: through the patched vanilla entry, with the caller tag in a1.
typedef s32 (*rmxDownBounceCheckFunc)(GObj*, GObj*);

// 0x80144398. Returns the vanilla flag (0 / 1), or, called from member 2 (caller_gobj == fighter_gobj) for Sandbag
// near upright / upside down, the status Remix jumps to SetStatus with (0xE0 / 0x0A).
s32 rmxHP_ftCommonDownBounceCheckUpOrDown(GObj *fighter_gobj, GObj *caller_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 rot_x = fp->joints[4]->rotate.vec.f.x;

    rot_x /= F_CST_DTOR32(360.0F);

    rot_x -= (s32)rot_x;

    // Sandbag.sandbag_land
    if ((caller_gobj == fighter_gobj) && (fp->fkind == RMX_FKIND_SANDBAG))
    {
        f32 turn = fp->joints[4]->rotate.vec.f.x + RMX_PI;

        turn = ABSF(turn);

        if (turn <= RMX_PI_X_0_2)
        {
            return RMX_SANDBAG_HEADSTAND;
        }
        if (RMX_PI_X_0_8 <= turn)
        {
            return RMX_STATUS_IDLE;
        }
    }
    if ((rot_x < -0.5F) || (rot_x > 0.0F) && (rot_x < 0.5F))
    {
        return 1;
    }
    else return 0;
}

// 0x80144498
void rmxHP_ftCommonDownBounceSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;
    f32 damage_mul;

    if (fp->ga == nMPKineticsAir)
    {
        mpCommonSetFighterGround(fp);
    }
    // Through the patched entry (0x80144398 -> member 1); a1 = fighter_gobj tags member 2 as the caller.
    status_id = RMX_DOWN_BOUNCE_CHECK(fighter_gobj);

    if (status_id == 0)
    {
        status_id = nFTCommonStatusDownBounceU;
    }
    else if (status_id == 1)
    {
        status_id = nFTCommonStatusDownBounceD;
    }
    // else: Sandbag.sandbag_land's status (Remix: a1 = 0xE0 / 0x0A, j 0x801444E0)

    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_PLAYERTAG);
    ftCommonDownBounceUpdateEffects(fighter_gobj);

    // Sandbag.sandbag_land._damage_multiplier
    damage_mul = 0.5F;

    if ((fp->fkind == RMX_FKIND_SANDBAG) && ((fp->status_id == RMX_STATUS_IDLE) || (fp->status_id == RMX_SANDBAG_HEADSTAND)))
    {
        damage_mul = 1.0F;
    }
    fp->status_vars.common.downbounce.attack_buffer = 0;

    // JabLock.down_initial_
    if (rmxToggleJabLock[1] != 0)
    {
        *(s32*) (RMX_FW(s32, fp, RMX_JABLOCK_BOOL)) = FALSE;
    }
    fp->damage_mul = damage_mul;

    ftParamVelDamageTransferGround(fp);
}
