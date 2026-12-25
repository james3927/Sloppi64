/* SRD twin of src/remix/hook-parents/ftCommonPassiveSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 7d0f6c3ff7a86d1c18346973ba14cc5509ecb33f37db6058a560307daefa889e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonPassiveSetStatus -> BSR's ftCommonPassiveSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonPassiveSetStatus (vanilla 0x80144660, ovl3, ROM 0x0BF0A0, 92 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommonpassive.c, with the one Remix 2.0.1 patch inside it:
//
//   0x80144670  WallTeching.track_successful_tech  (src/WallTeching.asm:65, fragment 0x8051505C)
//               `jal`, replaces `li at, 1` (done at the fragment's return `j 0x80144678`); `sw t7, 0x24(sp)` stays in
//               the delay slot. Increments VsStats.tech_success_tracker[fp->player] before the ground/air check.
//
// Rule 2 scan: the only Remix `j` into the interior of [0x80144660, 0x801446BC) is the fragment's `j 0x80144678`.
// Live-in registers: none beyond a0. The fragment reads t7 = fp, set by the parent (`lw t7, 0x84(a0)`).
#include <ft/fighter.h>
#include "rmx.h"

RMX_TECH_DECL();         // VsStats.tech_success_tracker (one word per player)

void rmxHP_ftCommonPassiveSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    // WallTeching.track_successful_tech (WallTeching.asm:65)
    RMX_TECH_COUNT(fp->player);

    if (fp->ga == nMPKineticsAir)
    {
        mpCommonSetFighterGround(fp);
    }
    ftMainSetStatus(fighter_gobj, nFTCommonStatusPassive, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftParamVelDamageTransferGround(fp);
}
