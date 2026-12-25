/* SRD twin of src/remix/hook-parents/ftKirbyCopyMarioSpecialNInitStatusVars.c (written by make_twin.py).
 * source-sha256-lf: 66d0f0a42b9724ef0a7778b5703aa1cf12465fa19bf22baffba084ee4c45cb2b
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftKirbyCopyMarioSpecialNInitStatusVars -> BSR's ftKirbyCopyMarioSpecialNInitStatusVars through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftKirbyCopyMarioSpecialNInitStatusVars (vanilla 0x80156BB8, ovl3, ROM 0x0D15F8, 24 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftchar/ftkirby/ftkirbycopymariospecialn.c, with the one Remix 2.0.1 patch
// folded in. Remix replaces 0x80156BBC (`lui t6` + `addiu t6`) with `j` + `sw r0, 0x17C(v0)` to
//
//   0x80156BBC  Fireball.Capsule.load_capsule_subroutine_  (src/Fireball.asm:457, fragment 0x80536C78, 128 bytes)
//
// which picks proc_accessory and returns to the parent's caller. IDs read from the fragment's bytes in the Remix ROM:
// KIRBY 0x08 and JKIRBY 0x30 (low byte of fkind) select Kirby's subroutine and test the copied id (0xADC) instead;
// DRL 0x4B and DRM 0x20 select Fireball.Capsule.capsule_subroutine_ (0x80536AB8). Otherwise the default is
// ftMarioSpecialNProcAccessory (0x80155E64), or ftKirbyCopyMarioSpecialNProcAccessory (0x801569D4) for Kirby.
//
// static_extra remix_body: the fragment re-runs the displaced `lui t6, 0x8015`, which the default folding drops.
#include <ft/fighter.h>
#include <ft/ftchar/ftmario/ftmario.h>
#include <ft/ftchar/ftkirby/ftkirby.h>
#include "rmx.h"

#define RMX_FTKIND_JKIRBY 0x30
#define RMX_FTKIND_DRM    0x20
#define RMX_FTKIND_DRL    0x4B
#define RMX_CAPSULE_PROC  0x80536AB8  // Fireball.Capsule.capsule_subroutine_

void rmxHP_ftKirbyCopyMarioSpecialNInitStatusVars(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    void (*proc)(GObj*) = ftMarioSpecialNProcAccessory;
    u32 id;

    fp->motion_vars.flags.flag0 = 0;

    id = RMX_IF(fp, fkind, 3, fkind, 0);                          // lbu 0xB(v0)

    if ((id == nFTKindKirby) || (id == RMX_FTKIND_JKIRBY))   // _kirby
    {
        id = fp->passive_vars.kirby.copy_id;
        proc = ftKirbyCopyMarioSpecialNProcAccessory;
    }
    if ((id == RMX_FTKIND_DRL) || (id == RMX_FTKIND_DRM))    // _capsule_check, _pill
    {
        RMX_CAPSULE_ADDR(proc, RMX_CAPSULE_PROC);
    }
    fp->proc_accessory = proc;
}
