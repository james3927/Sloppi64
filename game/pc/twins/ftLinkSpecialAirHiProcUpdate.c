/* SRD twin of src/remix/hook-parents/ftLinkSpecialAirHiProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: b0f622db02e9a4149c7821e2278589167beae9b192b6b126cf4a6b9d056e1216
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftLinkSpecialAirHiProcUpdate -> BSR's ftLinkSpecialAirHiProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftLinkSpecialAirHiProcUpdate (vanilla 0x80163FB0, ovl3, ROM 0x0DE9F0, 128 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftchar/ftlink/ftlinkspecialhi.c (Link's aerial Spin Attack update; Remix's
// Link clones share Link's status table and this proc), with the two Remix 2.0.1 patches inside it folded in:
//
//   0x80163FF0  YoungLink.up_special_landing_  (src/YoungLink/YoungLink.asm:260), fragment 0x80543B34, 100 bytes.
//               Replaces `lui at, 0x8019; lwc1 f8, -0x35d8(at)` (landing lag 0.65F at 0x8018CA28) with `j; nop`.
//               The fragment reloads a0 = fp from the parent's 0x28(sp) (fighter_gobj) and picks f8 by fp->fkind:
//               YLINK (0x1F) -> YoungLink.ylink_usp_landing_fsm, JLINK (0x27) -> YoungLink.jlink_usp_landing_fsm,
//               else the vanilla word at 0x8018CA28. It returns to 0x80163FF8 (the next hook site).
//   0x80163FF8  LinkShared.up_special_aerial_drift_  (src/linkshared.asm:714), fragment 0x8053B120, 40 bytes.
//               Replaces `lui a1, 0x3f19; addiu t7, r0, 1; sw t7, 0x10(sp); ori a1, a1, 0x999a` with `j; nop; nop; nop`.
//               The fragment sets a1 (drift) = 0.75F (`lui a1, 0x3F40`) when fp->fkind == JLINK, else 0.6F, then
//               runs `addiu t7, r0, 1; sw t7, 0x10(sp)` and returns to 0x80164008.
//
// Registers the fragments read: a0 = fp in the drift fragment, which the landing fragment has just set (lw a0, 0x28(sp);
// lw a0, 0x84(a0)), and 0x28(sp) = fighter_gobj, stored by this parent's prologue. No external live-ins; the parent is
// only reached through the status proc_update pointer (ABI call, a0 = fighter_gobj). No other Remix code jumps into the
// function (extension scan: only the two fragments' `j` back, 0x80163FF8 and 0x80164008). Callees: the one Remix hook in
// ftCommonFallSpecialSetStatus (PeachUSP.fall_special_patch_ at 0x80143928) reads that function's own s0; none in
// ftLinkSpecialHiDestroyWeapon.
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

#define RMX_FTKIND_YLINK  0x1F   // Character.id.YLINK
#define RMX_FTKIND_JLINK  0x27   // Character.id.JLINK

extern f32 rmxYLinkUSPLandingFSM;   // YoungLink.ylink_usp_landing_fsm (0x80543A80, 0.33F)
extern f32 rmxJLinkUSPLandingFSM;   // YoungLink.jlink_usp_landing_fsm (0x80543A84, 0.75F)


void rmxHP_ftLinkSpecialAirHiProcUpdate(GObj *fighter_gobj)
{
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        FTStruct *fp = ftGetStruct(fighter_gobj);
        f32 landing_lag;
        f32 drift;

        if (fp->status_vars.link.specialhi.spin_attack_gobj != NULL)
        {
            ftLinkSpecialHiDestroyWeapon(fp, wpGetStruct(fp->status_vars.link.specialhi.spin_attack_gobj));
        }
        // YoungLink.up_special_landing_ (YoungLink.asm:260): `lw a0, 0x28(sp); lw a0, 0x84(a0)` reloads fp from
        // fighter_gobj (also keeps our frame at vanilla's 0x28), then `lw t0, 0x8(a0); ori t1, r0, YLINK; ... beq t1, t0, _end`,
        // then JLINK, else `li a1, 0x8018CA28; lwc1 f8, 0(a1)` (the vanilla landing lag).
        fp = ftGetStruct(fighter_gobj);
        if (fp->fkind == RMX_FTKIND_YLINK)
        {
            landing_lag = rmxYLinkUSPLandingFSM;
        }
        else if (fp->fkind == RMX_FTKIND_JLINK)
        {
            landing_lag = rmxJLinkUSPLandingFSM;
        }
        else landing_lag = FTLINK_SPINATTACK_LANDING_LAG;

        // LinkShared.up_special_aerial_drift_ (linkshared.asm:714): `addiu a1, a1, -JLINK; beqzl a1, _end;
        // lui a1, 0x3F40` (0.75F), else `lui a1, 0x3F19; ori a1, a1, 0x999A` (0.6F, vanilla).
        drift = (fp->fkind == RMX_FTKIND_JLINK) ? 0.75F : FTLINK_SPINATTACK_FALLSPECIAL_DRIFT;

        ftCommonFallSpecialSetStatus(fighter_gobj, drift, FALSE, TRUE, TRUE, landing_lag, FALSE);
    }
}
