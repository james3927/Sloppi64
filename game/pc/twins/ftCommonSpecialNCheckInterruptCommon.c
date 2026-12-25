/* SRD twin of src/remix/hook-parents/ftCommonSpecialNCheckInterruptCommon.c (written by make_twin.py).
 * source-sha256-lf: ad765554fd2cd3fd4069819c92d46214adfc6b67373fd347abc9dd87ab4301c0
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonSpecialNCheckInterruptCommon -> BSR's ftCommonSpecialNCheckInterruptCommon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonSpecialNCheckInterruptCommon (vanilla 0x80151098, ovl3, ROM 0x0CBAD8, 200 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommonspecialn.c, with the Remix 2.0.1 patches folded in:
//
//   0x801510C0  PokemonAnnouncer.ground_specials_announcement_ (src/PokemonAnnouncer.asm:1930, fragment 0x80511048,
//               188 bytes), `j`: runs after `button_tap & button_mask_b` is nonzero and BEFORE `attr->is_have_specialn`.
//               Calls toggle_announcer_(); if 0, rolls syUtilsRandIntRange(0x14); if 0, calls
//               announcer_main_(3, 3, &attack_calls); if v0 == 0, plays FGM v1 via func_800269C0_275C0.
//   0x80151120/30  Inline table patch: dFTCommonSpecialNStatusList -> Character.ground_nsp.table (0x80498680).
//   0x80151134  VsStats.increment_special_tracker (src/VsStats.asm:240, fragment 0x804E6598, 72 bytes), `jal` with
//               `addiu at, r0, 0x10` (NSP): increments VsStats.usp_tracker[4 + fp->player] before calling proc(fighter_gobj).
//
// Live-ins: none.
#include <ft/fighter.h>
#include "rmx.h"

#ifdef PORT
#include <if/ifremixannouncer.h>
#include <mn/mnvsmode/mnremixvsstats.h>
#include "fighter_registry.h"
#else
extern alSoundEffect* func_800269C0_275C0(u16);
extern s32 rmxAnnouncerToggle(void);                    // PokemonAnnouncer.toggle_announcer_
extern u64 rmxAnnouncerMain(s32, s32, u32*);            // PokemonAnnouncer.announcer_main_
extern u32 rmxAttackCalls;                              // PokemonAnnouncer.attack_calls
extern void (*rmxGroundNspTable[])(GObj*);              // Character.ground_nsp.table
extern s32 rmxSpecialTracker[];                         // VsStats.usp_tracker
#endif

// 0x80151098
sb32 rmxHP_ftCommonSpecialNCheckInterruptCommon(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    if (fp->input.pl.button_tap & fp->input.button_mask_b)
    {
#ifdef PORT
        if (attr->is_have_specialn && ifRemixAnnouncerIsActive())
#else
        // PokemonAnnouncer.ground_specials_announcement_ (runs before attr->is_have_specialn)
        if (rmxAnnouncerToggle() == 0)
#endif
        {
            if (syUtilsRandIntRange(0x14) == 0)
            {
#ifdef PORT
                ifRemixAnnouncerPlayCall(nIFRemixAnnouncerCallAttack);
#else
                union
                {
                    u64 both;
                    struct { u32 v0; u32 v1; } reg;
                } call;

                call.both = rmxAnnouncerMain(3, 3, &rmxAttackCalls);

                if (call.reg.v0 == 0)
                {
                    func_800269C0_275C0(call.reg.v1);
                }
#endif
            }
        }
        if (attr->is_have_specialn)
        {
            if ((fp->input.pl.stick_range.y < FTCOMMON_SPECIALHI_STICK_RANGE_MIN) && (fp->input.pl.stick_range.y > FTCOMMON_SPECIALLW_STICK_RANGE_MIN))
            {
                void (*proc)(GObj*);
#ifdef PORT
                /* The host counts neutral specials by enum. */
#else
                volatile s32 at;
#endif

                if ((fp->input.pl.stick_range.x * fp->lr) < FTCOMMON_SPECIALN_TURN_STICK_RANGE_MIN)
                {
                    ftParamSetStickLR(fp);
                }
#ifdef PORT
                mnRemixVSStatsCountSpecial(fp->player, nMNRemixVSStatsSpecialNeutral);
                proc = port_fighter_special_handler(fp->fkind, PORT_FIGHTER_SPECIAL_N);
                if (proc != NULL)
                {
                    proc(fighter_gobj);
                }
#else
                proc = rmxGroundNspTable[fp->fkind];
                at = 0x10;
                (*(s32*)((u8*)rmxSpecialTracker + at + ftGetStruct(fighter_gobj)->player * 4))++;
                proc(fighter_gobj);
#endif

                return TRUE;
            }
        }
    }
    return FALSE;
}
