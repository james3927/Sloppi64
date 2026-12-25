/* SRD twin of src/remix/m6/rmxBGMAlternateMusic.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: f0314631730ca76f2f892bc74b16c67651ce94860334740f07dc8799d6363a64
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class B): BGM.alternate_music_ (0x80486168, 484 B), a register-convention callee (no arguments;
// $a0, $a1, $t0, $v0 and $ra restored). It picks the stage track: the stage's default (Stages.default_music_track_table,
// 1-based, 0 = keep), or an alternate (Stages.alternate_music_table, 3 per stage) when a button is held
// (Joypad.check_buttons_all_: 8 keeps the default, 2/1/4 pick 0/1/2), else the salty-runback track, else by a
// 0..99 roll (<65 default, 65-80 first, 81-90 second, >=91 third). It writes BGM.default_track, BGM.current_track,
// the battle state +0x7C and BGM.random_disabled (its frame word sp+28).
// The five calls go through thunks with the fragment's stack depth (sp-32) and return addresses. The registers the
// fragment sets before each jal, and those it reads back from the callee ($t0 after check_buttons_all_, $a1 after the
// roll), go through the register image.
#ifdef PORT
#include <sc/scene.h>
#include <stdint.h>
#include <string.h>
#endif
#include <PR/ultratypes.h>
#include "rmx.h"

#define RMX_REG_AT 0
#define RMX_REG_A0 3
#define RMX_REG_A1 4
#define RMX_REG_A2 5
#define RMX_REG_A3 6
#define RMX_REG_T0 7

typedef s32 (*RmxThunk)(u32, u32, u32, u32);

extern s32 rmxBGMCheckButtons8(u32, u32, u32, u32);   // Joypad.check_buttons_all_, returns to 0x804861F0
extern s32 rmxBGMCheckButtons2(u32, u32, u32, u32);   // returns to 0x80486214
extern s32 rmxBGMCheckButtons1(u32, u32, u32, u32);   // returns to 0x80486238
extern s32 rmxBGMCheckButtons4(u32, u32, u32, u32);   // returns to 0x8048625C
extern s32 rmxBGMRandom(u32, u32, u32, u32);          // func_80018994 (random 0..a0-1), returns to 0x804862A4
extern u32 rmxShimRegs_rmxShim_BGMAlternateMusic[];

#ifdef PORT
extern void *srd_home_rmxBGMSceneData(void);
extern void *srd_home_rmxBGMBattleState(void);
extern void *srd_home_rmxStagesDefaultMusic(void);
extern void *srd_home_rmxStagesAltMusic(void);
#else
extern u8 *rmxBGMSceneData;          // *0x800A50E8; +1 is the stage id
extern u8 *rmxBGMBattleState;        // *0x80131300; +0x7C is the track
extern s16 rmxStagesDefaultMusic[];  // Stages.default_music_track_table
extern u8 rmxStagesAltMusic[];       // Stages.alternate_music_table (s16[4] per stage)
#endif
extern s32 rmxBGMDefaultTrack;       // BGM.default_track
extern s32 rmxBGMRandomDisabled;     // BGM.random_disabled
extern s32 rmxBGMCurrentTrack;       // BGM.current_track
extern u32 rmxTogglesPreserveSalty[];   // Toggles.entry_preserve_salty_song
extern s32 rmxGameEndIsSaltyRunback;    // GameEnd.is_salty_runback

// one check_buttons_all_ call as the fragment makes it: $t0 = $a1 saved across it, $a0 = mask, $a1 = 1, $a2 = 0
static s32 rmxCheck(RmxThunk fn, u32 *regs, u32 mask, s32 *track)
{
    s32 v;

    regs[RMX_REG_T0] = *track;
    regs[RMX_REG_A0] = mask;
    regs[RMX_REG_A1] = 1;
    regs[RMX_REG_A2] = 0;
    v = fn(mask, 1, 0, regs[RMX_REG_A3]);
    *track = regs[RMX_REG_T0];   // move a1, t0
    return v;
}

void rmxBGMAlternateMusic(u32 *frame)
{
    u32 *regs = rmxShimRegs_rmxShim_BGMAlternateMusic;
#ifdef PORT
    u8 *state = *(u8 **)srd_home_rmxBGMBattleState();
    s32 track;
    memcpy(&track, state + 0x7C, sizeof(track));
    SCBattleState *battle = *(SCBattleState **)srd_home_rmxBGMSceneData();
    const s16 *defaults = srd_home_rmxStagesDefaultMusic();
    s32 def = defaults[battle->gkind];
#else
    u8 *state = rmxBGMBattleState;
    s32 track = *(s32 *)(state + 0x7C);
    s32 def = rmxStagesDefaultMusic[rmxBGMSceneData[1]];
#endif
    s32 sel;
    s32 v;

    if (def != 0)
    {
        track = def - 1;
#ifdef PORT
        memcpy(state + 0x7C, &track, sizeof(track));
#else
        *(s32 *)(state + 0x7C) = track;
#endif
    }
    rmxBGMDefaultTrack = track;
#ifdef PORT
    regs[RMX_REG_AT] = (u32)(uintptr_t)&rmxBGMDefaultTrack;
#else
    regs[RMX_REG_AT] = (u32)&rmxBGMDefaultTrack;
#endif
    frame[7] = 1;
    if (rmxCheck(rmxBGMCheckButtons8, regs, 8, &track) != 0)
    {
        goto save;
    }
    sel = 0;
    if (rmxCheck(rmxBGMCheckButtons2, regs, 2, &track) != 0)
    {
        goto get;
    }
    sel = 2;
    if (rmxCheck(rmxBGMCheckButtons1, regs, 1, &track) != 0)
    {
        goto get;
    }
    sel = 4;
    if (rmxCheck(rmxBGMCheckButtons4, regs, 4, &track) != 0)
    {
        goto get;
    }
    frame[7] = 0;
    if (rmxTogglesPreserveSalty[1] == 0)
    {
        regs[RMX_REG_T0] = 0x80480000;   // the beqz delay slot (lui t0, 0x8048)
    }
    else
    {
        regs[RMX_REG_T0] = rmxGameEndIsSaltyRunback;
        if (rmxGameEndIsSaltyRunback != 0)
        {
            track = rmxBGMCurrentTrack;
            goto save;
        }
    }
    regs[RMX_REG_A0] = 100;
    regs[RMX_REG_A1] = track;
    v = rmxBGMRandom(100, track, regs[RMX_REG_A2], regs[RMX_REG_A3]);
    track = regs[RMX_REG_A1];         // $a1 as the roll left it
    if (v < 65)
    {
        goto save;
    }
    sel = (v >= 91) ? 4 : (v >= 81) ? 2 : 0;
get:
#ifdef PORT
    {
        const s16 (*alternates)[4] = srd_home_rmxStagesAltMusic();
        battle = *(SCBattleState **)srd_home_rmxBGMSceneData();
        v = alternates[battle->gkind][sel / 2];
    }
#else
    v = *(s16 *)(rmxStagesAltMusic + rmxBGMSceneData[1] * 8 + sel);
#endif
    if (v != -1)
    {
        track = v;
    }
    else
    {
        frame[7] = 0;
    }
save:
    rmxBGMCurrentTrack = track;
#ifdef PORT
    state = *(u8 **)srd_home_rmxBGMBattleState();
    memcpy(state + 0x7C, &track, sizeof(track));
#else
    *(s32 *)(rmxBGMBattleState + 0x7C) = track;
#endif
    rmxBGMRandomDisabled = frame[7];
}
