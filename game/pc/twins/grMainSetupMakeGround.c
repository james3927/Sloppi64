/* SRD twin of src/remix/hook-parents/grMainSetupMakeGround.c (written by make_twin.py).
 * source-sha256-lf: dab41b0ba376f6e96de48de9670e15286c6386a38df7a7a84c30fec9bddb907d
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_grMainSetupMakeGround -> BSR's grMainSetupMakeGround through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: grMainSetupMakeGround (ovl2 0x801056C0, ROM 0x080EC0, 160 bytes; one caller, grCommonSetupInitAll
// jal @ 0x8010568C). Remix 2.0.1 changes 6 words (exact 6/6 ROM word-diffs):
//  - Stages.id_fix_2_ (j @ 0x801056D4 -> 0x80454424, 112 B; inline 0x801056D8 slti -> nop, 0x801056EC
//    lw t9,-0x17C0(t9) -> lw t9,0(t9)): first calls PokemonAnnouncer.toggle_announcer_ and, if it returns 0,
//    PokemonAnnouncer.announcer_setup_. Then the "run a stage function" test becomes: gkind < 9, or gkind >= 0x29 and
//    Stages.function_table[gkind] != 0. The vanilla table dGRMainSetupProcMakeList is replaced by
//    Stages.function_table (lui/ori t9; lw t9, 0(t9)).
//  - Stages.bonus_fix_1_ (jal @ 0x80105720 -> 0x80454520, 100 B; inline 0x80105724 slti -> nop, 0x80105728
//    jal sc1PBonusStageInitBonus2 -> b 0x8010574C): replaces the gkind >= 0x1D / >= 0x11 chain with
//    Stages.class_table[gkind]: 0 = nothing, 3 (BTT) = sc1PBonusStageMakeBonus1Ground, otherwise
//    sc1PBonusStageInitBonus2.
//
// Stages.function_table (0x8045693C, 0xD8 words, one per gkind) holds four kinds of word:
//  - 0x801056F8 (75 Remix stages): the parent's own `b epilogue` after the jalr, a no-op. The asm jalr lands there
//    with the parent's frame still up, so the epilogue returns to the parent's caller. The C returns.
//  - 0x80491448 Hazards.crash_btt_setup (gkind 0xCB) and 0x804914D8 Hazards.crash_btp_setup (gkind 0xCE): they do NOT
//    return to the jalr. Each ends `li v0, 0xCB / 0xCE; j 0x80105700`, re-entering the parent's Bonus3 / class chain
//    on the parent's frame (closed 64 MB ROM scan: the only two j into the parent's interior besides the id_fix_2_
//    return). A C caller cannot call them, so both bodies are folded here (table_frags) and the C falls through to
//    the same chain with the same constant. Their register loads after the gcMakeGObjSPAfter call (a0 = gobj, a1 =
//    0x30(sp), a2 = 4 then 0, a3 = 0x1C, t6 = -1, t7 = *gGRCommonStruct, t8 = 0x28(sp)) feed no call and no store
//    outside their own frame: dead.
//  - every other word (vanilla gr*MakeGround, 19 Remix stage set-up routines): a plain call.
//
// Register contract (reverse live-in, read from the ROM): v1 = gkind must be live at the stage-function call.
// grCastleMakeGround (0x8010B4AC, gkind 0x00/0x43/0x47/0x48/0x61/0x62/0x6B/0x6C/0x7C/0x96/0xC9) calls
// Hazards.peach_bumper_ (0x8048B83C), which branches on v1 == 0x43/0x6B/0x6C/0x96/0xC9 without setting it: the asm
// parent's `lbu v1, 1(t6)` at 0x801056D0 is still in v1 (toggle_announcer_ writes only v0; announcer_setup_ saves
// and restores every register). The C reads gkind AFTER the announcer calls and keeps it in one variable up to the
// call; the build must show `lbu v1, 1(t6)` with no later write to v1 before the `jalr` (checked in the object, see
// docs/lanes/hook-parents.gate-grMainSetupMakeGround.txt). Reading it later is the same value: toggle_announcer_
// stores nothing outside its frame; announcer_setup_ stores only to its frame and to 0x805116E4.., and calls
// gcMakeGObjSPAfter; neither writes gSCManagerBattleState or the battle state. No callee-saved register is used, so
// s0 reaches sc1PBonusStageInitBonus2 unchanged (Hazards.sonic_btp_setup reads s0 on BTP_SONIC if the stage has no
// bumper).
//
// Stack depth (why this parent is not RDRAM-exact on every path, and cannot be as one IDO C function): the asm
// calls the stage function and grBonus3MakeGround 0x18 below the entry sp, but the announcer routines and the two
// bonus routines 0x28 below it (each fragment opens its own 0x10 frame). Callees leave stack addresses in globals
// (sc1PBonusStageInitBonus2: sSYDmaMesg, sSYDmaVpkBuffer, sLBRelocExternFileIDs) or read stale stack words
// (grBonus3MakeGround path), so the depth is visible in RDRAM. Reading gkind after the announcer calls also removes
// the spill slot: the build has the vanilla frame (-0x18, ra at 0x14(sp)), exact for the stage-function and Bonus3
// calls (the MVP path); the Stages.bonus_fix_1_ calls then run 0x10 shallower than the asm.
#include <gr/ground.h>
#include <sc/scene.h>
#include <sys/objman.h>
#include "rmx.h"

#ifdef PORT
#include <gr/grremix/grremixstage.h>
#include <if/ifremixannouncer.h>
extern GObj *(*dGRMainSetupProcMakeList[])(void);
#else
extern u32 rmxStagesFunctionTable[];      // Stages.function_table
extern u8 rmxStagesClassTable[];          // Stages.class_table
extern u32 rmxAnnouncerToggle(void);      // PokemonAnnouncer.toggle_announcer_
extern void rmxAnnouncerSetup(void);      // PokemonAnnouncer.announcer_setup_
extern void rmxCrashBttMain(GObj*);       // Hazards.crash_btt_main
extern void rmxCrashBtpMain(GObj*);       // Hazards.crash_btp_main
extern u32 rmxCrashBttCollectedOneUp;     // Hazards.crash_btt_collected_one_up
extern u32 rmxCrashBtpCollectedOneUp;     // Hazards.crash_btp_collected_one_up
extern void rmxGrMainNoop(void);          // 0x801056F8: parent return path
extern void rmxCrashBttSetup(void);       // Hazards.crash_btt_setup
extern void rmxCrashBtpSetup(void);       // Hazards.crash_btp_setup

#define RMX_FN_NOOP      ((u32)rmxGrMainNoop)
#define RMX_FN_CRASH_BTT ((u32)rmxCrashBttSetup)
#define RMX_FN_CRASH_BTP ((u32)rmxCrashBtpSetup)
#define RMX_GR_WORD(o)   (*(u32*)((u8*)&gGRCommonStruct + (o)))

// 0x801056C0

#endif
void rmxHP_grMainSetupMakeGround(void)
{
    s32 gkind;
#ifdef PORT
    ifRemixAnnouncerSetup();
#else
    u32 fn_word;

    // Stages.id_fix_2_
    if (rmxAnnouncerToggle() == 0)
    {
        rmxAnnouncerSetup();
    }

#endif
    gkind = gSCManagerBattleState->gkind;   // after the calls: no spill, vanilla frame, v1 = gkind (see above)

#ifdef PORT
    if (grRemixIsCustomKind(gkind))
    {
        grRemixMakeGround();
        return;
    }
    if (gkind < 9)
    {
        GObj *(*make_ground)(void) = dGRMainSetupProcMakeList[gkind];
        make_ground();
        return;
    }
#else
    if ((gkind < 9) || ((gkind >= 0x29) && (rmxStagesFunctionTable[gkind] != 0)))
    {
        fn_word = rmxStagesFunctionTable[gkind];

        if (fn_word == RMX_FN_NOOP)
        {
            return;
        }
        if (fn_word == RMX_FN_CRASH_BTT)
        {
            // Hazards.crash_btt_setup (0x80491448), then `li v0, 0xCB; j 0x80105700`
            RMX_GR_WORD(0x60) = 0;
            gcMakeGObjSPAfter(0x3F2, rmxCrashBttMain, 1, 0x80000000);
            rmxCrashBttCollectedOneUp = 0;
            gkind = 0xCB;
        }
        else if (fn_word == RMX_FN_CRASH_BTP)
        {
            // Hazards.crash_btp_setup (0x804914D8), then `li v0, 0xCE; j 0x80105700`
            RMX_GR_WORD(0x60) = 0;
            gcMakeGObjSPAfter(0x3F2, rmxCrashBtpMain, 1, 0x80000000);
            rmxCrashBtpCollectedOneUp = 0;
            gkind = 0xCE;
        }
        else
        {
            ((void (*)(void))fn_word)();    // v1 = gkind here (see the register contract above)
            return;
        }
    }

#endif
    if (gkind == nGRKindBonus3)
    {
        grBonus3MakeGround();
    }
    else
    {
#ifdef PORT
        if (gkind >= nGRKindBonus2Start)
        {
            sc1PBonusStageInitBonus2();
        }
        else if (gkind >= nGRKindBonus1Start)
        {
            sc1PBonusStageMakeBonus1Ground();
        }
#else
        // Stages.bonus_fix_1_
        u8 cls = rmxStagesClassTable[gkind];

        if (cls != 0)
        {
            if (cls == 3)
            {
                sc1PBonusStageMakeBonus1Ground();
            }
            else
            {
                sc1PBonusStageInitBonus2();
            }
        }
#endif

    }
}
