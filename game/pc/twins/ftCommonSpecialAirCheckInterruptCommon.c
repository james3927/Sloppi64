/* SRD twin of src/remix/hook-parents/ftCommonSpecialAirCheckInterruptCommon.c (written by make_twin.py).
 * source-sha256-lf: db399c9b821d5e9c7b8dc1d0e2a04d75e46ef6fda3f84209792a6e0f0d948fa4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonSpecialAirCheckInterruptCommon -> BSR's ftCommonSpecialAirCheckInterruptCommon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonSpecialAirCheckInterruptCommon (vanilla 0x80150F08, ovl3, ROM 0x0CB948, 344 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommonspecialair.c, with the Remix 2.0.1 patches folded in:
//
//   0x80150F10  SonicUSP.action_check_patch_ (src/Sonic/SonicSpecial.asm:1398, fragment 0x80560450, 44 bytes), `j`:
//               If fp->fkind == 0x3B (SONIC) and *(s32*)((u8*)fp + 0xADC) != 0, returns FALSE early.
//   0x80150F38  PokemonAnnouncer.air_specials_announcement_ (src/PokemonAnnouncer.asm:1857, fragment 0x80510F84,
//               196 bytes), `j`: runs after `button_tap & button_mask_b` is nonzero and BEFORE ftHammerCheckHoldHammer.
//               Calls toggle_announcer_(); if 0, rolls syUtilsRandIntRange(0x14); if 0, calls
//               announcer_main_(3, 3, &attack_calls); if v0 == 0, plays FGM v1 via func_800269C0_275C0.
//   0x80150F74/84, FB8/C8, 1024/34  Inline table patches: Character.air_usp.table (0x804981D0),
//               Character.air_dsp.table (0x80498360), Character.air_nsp.table (0x80498040).
//   0x80150F88, FCC, 1038  VsStats.increment_special_tracker (src/VsStats.asm:216/222/228, fragment 0x804E6598,
//               72 bytes), `jal` with `at = 0x00 (USP) / 0x20 (DSP) / 0x10 (NSP)`: increments
//               *(s32*)((u8*)VsStats.usp_tracker + at + fp->player * 4) before calling proc(fighter_gobj).
//
// Live-ins: none.
#include <ft/fighter.h>
#include "rmx.h"

#ifdef PORT
#include <if/ifremixannouncer.h>
#include <mn/mnvsmode/mnremixvsstats.h>
#include "fighter_registry.h"
#include <ft/ftremix/ftremixhooks.h>
#else
#define RMX_FKIND_SONIC 0x3B

extern alSoundEffect* func_800269C0_275C0(u16);
extern s32 rmxAnnouncerToggle(void);                    // PokemonAnnouncer.toggle_announcer_
extern u64 rmxAnnouncerMain(s32, s32, u32*);            // PokemonAnnouncer.announcer_main_
extern u32 rmxAttackCalls;                              // PokemonAnnouncer.attack_calls
extern void (*rmxAirUspTable[])(GObj*);                 // Character.air_usp.table
extern void (*rmxAirDspTable[])(GObj*);                 // Character.air_dsp.table
extern void (*rmxAirNspTable[])(GObj*);                 // Character.air_nsp.table
extern s32 rmxSpecialTracker[];                         // VsStats.usp_tracker
#endif

// 0x80150F08
sb32 rmxHP_ftCommonSpecialAirCheckInterruptCommon(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr;

    // SonicUSP.action_check_patch_ (SonicSpecial.asm:1398)
#ifdef PORT
    if (ftRemixSonicUSPIsUpSpecialUsed(fp))
#else
    if ((fp->fkind == RMX_FKIND_SONIC) && (*(s32*)((u8*)fp + 0xADC) != 0))
#endif
    {
        return FALSE;
    }
    attr = fp->attr;

    if (fp->input.pl.button_tap & fp->input.button_mask_b)
    {
        // PokemonAnnouncer.air_specials_announcement_ (runs before ftHammerCheckHoldHammer)
#ifdef PORT
        if (ifRemixAnnouncerIsActive())
#else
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
        if (ftHammerCheckHoldHammer(fighter_gobj) == FALSE)
        {
            void (*proc)(GObj*);
#ifdef PORT
            /* The native tracker uses a special enum. */
#else
            volatile s32 at;
#endif

            if (fp->input.pl.stick_range.y >= FTCOMMON_SPECIALHI_STICK_RANGE_MIN)
            {
                if (attr->is_have_specialairhi)
                {
#ifdef PORT
                    mnRemixVSStatsCountSpecial(fp->player, nMNRemixVSStatsSpecialUp);
                    proc = port_fighter_special_handler(fp->fkind, PORT_FIGHTER_SPECIAL_AIR_HI);
                    if (proc != NULL)
                    {
                        proc(fighter_gobj);
                    }
#else
                    proc = rmxAirUspTable[fp->fkind];
                    at = 0x00;
                    (*(s32*)((u8*)rmxSpecialTracker + at + ftGetStruct(fighter_gobj)->player * 4))++;
                    proc(fighter_gobj);
#endif

                    return TRUE;
                }
            }
            else if (fp->input.pl.stick_range.y <= FTCOMMON_SPECIALLW_STICK_RANGE_MIN)
            {
                if (attr->is_have_specialairlw)
                {
#ifdef PORT
                    mnRemixVSStatsCountSpecial(fp->player, nMNRemixVSStatsSpecialDown);
                    proc = port_fighter_special_handler(fp->fkind, PORT_FIGHTER_SPECIAL_AIR_LW);
                    if (proc != NULL)
                    {
                        proc(fighter_gobj);
                    }
#else
                    proc = rmxAirDspTable[fp->fkind];
                    at = 0x20;
                    (*(s32*)((u8*)rmxSpecialTracker + at + ftGetStruct(fighter_gobj)->player * 4))++;
                    proc(fighter_gobj);
#endif

                    return TRUE;
                }
            }
            else if (attr->is_have_specialairn)
            {
                if ((fp->input.pl.stick_range.x * fp->lr) < FTCOMMON_SPECIALN_TURN_STICK_RANGE_MIN)
                {
                    ftParamSetStickLR(fp);
                }
#ifdef PORT
                mnRemixVSStatsCountSpecial(fp->player, nMNRemixVSStatsSpecialNeutral);
                proc = port_fighter_special_handler(fp->fkind, PORT_FIGHTER_SPECIAL_AIR_N);
                if (proc != NULL)
                {
                    proc(fighter_gobj);
                }
#else
                proc = rmxAirNspTable[fp->fkind];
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
