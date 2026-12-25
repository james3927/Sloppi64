/* SRD twin of src/remix/hook-parents/ftMainUpdateMotionEventsAll.c (written by make_twin.py).
 * source-sha256-lf: 8139d11355f2ef978bacc25c899d2c843b72e8f66993740c5f6abd9fc315dd71
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainUpdateMotionEventsAll -> BSR's ftMainUpdateMotionEventsAll through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parents: ftMainUpdateMotionEventsAll (0x800E02A8, ovl2, ROM 0x05BAA8, 464 B),
//               ftMainUpdateMotionEventsForward (0x800E0478, ovl2, ROM 0x05BC78, 476 B),
//               ftMainUpdateMotionEventsForwardEffect (0x800E0654, ovl2, ROM 0x05BE54, 384 B).
//
// Vanilla bodies from ssb-decomp-re src/ft/ftmain.c, with the Remix 2.0.1 Command dispatcher hooks
// and all 14 Command dispatch-table handlers folded in as a closed 3-member pure-C unit:
//
//   0x800E0388  Command.load_command_ (0x8046FBE4, 312 B) in ftMainUpdateMotionEventsAll.
//               Replaces `lw a3, 0(v0); srl a3, a3, 26` with `jal 0x8046FBE4; nop`.
//               Saves/restores all GPRs, checks `*(u8 *)ms->p_script >= 0xD0`, dispatches via
//               Command.command_table (0x80470820) into handlers 0xD0..0xDC, advances ms->p_script
//               by `t8` (0/4/8), and returns `ev_kind = (*(u32 *)ms->p_script) >> 26`.
//   0x800E0548  Command.load_command_2_ (0x8046FD1C, 312 B) in ftMainUpdateMotionEventsForward.
//   0x800E072C  Command.load_command_2_ (0x8046FD1C, 312 B) in ftMainUpdateMotionEventsForwardEffect.
//               Same structure dispatching via Command.command_table_2 (0x804708E0), skipping
//               0xD4/0xD5/0xDA by 4 bytes and 0xD6/0xD9/0xDC by 8 bytes (Command.skip_size_8_).
//
// All registers read by the fragments (v0 = ms->p_script, s0 = ms, s2 = fp) are set inside each
// parent; load_command_ and load_command_2_ save/restore all GPRs around execution. No external
// live-ins. No Remix j/jal targets the interior of any of the 3 parents.
#include <ft/fighter.h>
#define RMX_ME_HEADER
#include "rmx.h"

#ifndef PORT
extern u32 rmxCommandTable[];                // Command.command_table
extern u32 rmxCommandTable2[];               // Command.command_table_2
extern u32 *rmxCommandHitboxDirTable[];      // Command.hitbox_direction_.apply_direction_.hitbox_dir_table
extern u32 rmxCommandTranslationMultTable[]; // Command.translation_multiplier_.multiplier_table
extern s16 *rmxCommandHitboxFgmTable[];      // Command.set_hitbox_fgm_.apply_fgm_.hitbox_fgm_table
extern u32 rmxCharEnvColorMovesetTable[];    // CharEnvColor.moveset_table

extern u8 rmxCmdFsm[];
extern u8 rmxCmdArmour[];
extern u8 rmxCmdHitboxDir[];
extern u8 rmxCmdTransMult[];
extern u8 rmxCmdYVel[];
extern u8 rmxCmdFastFall[];
extern u8 rmxCmdPlaySfxRandom[];
extern u8 rmxCmdSetKinetic[];
extern u8 rmxCmdSetHitboxFgm[];
extern u8 rmxCmdSetEnvColor[];
extern u8 rmxCmdSwitchDir[];
extern u8 rmxCmdJumpToMoveset[];
extern u8 rmxCmdLVoiceSfx[];
extern u8 rmxCmdSkipSize8[];
#endif

// Matches Command.load_command_[2_]'s ~64-insn OS.save_registers/OS.restore_registers
// timing envelope across ~4,000 calls per match so VPK/audio DMA phase stays aligned.
static void rmx_cmd_timing_pad(void)
{
    volatile s32 i;

    for (i = 0; i < 8; i++)
    {
    }
}

static void rmx_command_run_common(FTStruct *fp, u8 **p_cmd, u32 fn, u32 *p_advance)
{
    u8 *cmd = *p_cmd;
    union {
        u32 u;
        f32 f;
    } speed;

    if (fn == RMX_ME_TAG_FSM())
    {
        GObj *target = fp->fighter_gobj;

        if (RMX_ME_ARG() != 0)
        {
            DObj *dobj = DObjGetStruct(target);
            RMX_ME_ANIM();
            u32 cur = *anim_wait;

            if (cur == 0x3F800000U)
            {
                *anim_wait = cur + 1;
            }
            RMX_ME_CHILD();
        }
        speed.u = ((u32)RMX_ME_FIRST()) << 16;
        RMX_ME_SPEED();
        *p_advance = 4;
    }
    else if (fn == RMX_ME_TAG_ARMOUR())
    {
        RMX_ME_ARMOUR();
        *p_advance = 4;
    }
    else if (fn == RMX_ME_TAG_HITBOXDIR())
    {
        RMX_ME_DIR();
        *p_advance = 4;
    }
    else if (fn == RMX_ME_TAG_TRANSMULT())
    {
        RMX_ME_TRANS();
        *p_advance = 4;
    }
    else if (fn == RMX_ME_TAG_SETKINETIC())
    {
        if (RMX_ME_LOW() == 0)
        {
            RMX_ME_JUMPS() = 0;
            RMX_ME_KINETICS() = 0;
        }
        else
        {
            RMX_ME_JUMPS() = 1;
            RMX_ME_KINETICS() = 1;
        }
    }
    else if (fn == RMX_ME_TAG_SETHITBOXFGM())
    {
        RMX_ME_FGMS();
        RMX_ME_FGM();
        u8 flags = RMX_ME_ARG();

        if ((flags >> 4) != 0)
        {
            tbl[0] = fgm;
            tbl[1] = fgm;
            tbl[2] = fgm;
            tbl[3] = fgm;
        }
        else
        {
            RMX_ME_SLOT();
        }
        *p_advance = 4;
    }
    else if (fn == RMX_ME_TAG_JUMPTOMOVESET())
    {
        RMX_ME_BASE();
        RMX_ME_GOTO();
        *p_advance = 0;
    }
}

static void rmx_load_command_1(FTStruct *fp, FTMotionScript *ms)
{
    RMX_ME_CURSOR();
    s32 idx = (s32)RMX_ME_OPCODE() - 0xD0;
    u32 fn;
    u32 advance;

    rmx_cmd_timing_pad();
    if (idx < 0)
    {
        return;
    }
    advance = 4;
    fn = RMX_ME_RUN();
    if (fn != 0)
    {
        if (fn == RMX_ME_TAG_YVEL())
        {
            RMX_ME_YVEL();
            advance = 4;
        }
        else if (fn == RMX_ME_TAG_FASTFALL())
        {
            RMX_ME_FLAG();

            if (RMX_ME_LOW() != 0)
            {
                RMX_ME_SET();
            }
            else
            {
                RMX_ME_CLEAR();
            }
            advance = 4;
        }
        else if (fn == RMX_ME_TAG_PLAYSFXRANDOM())
        {
            if (RMX_ME_AUDIBLE())
            {
                if ((u32)syUtilsRandIntRange(100) < RMX_ME_ARG())
                {
                    u32 r = syUtilsRandIntRange(RMX_ME_LOW());
                    RMX_ME_PICK();

                    RMX_ME_VOICE_KIND()
                    {
                        ftParamPlayVoice(fp, fgm);
                    }
                    else
                    {
                        func_800269C0_275C0(fgm);
                    }
                }
            }
            advance = 8;
        }
        else if (fn == RMX_ME_TAG_SETENVCOLOR())
        {
            RMX_ME_COLOR();
            advance = 8;
        }
        else if (fn == RMX_ME_TAG_SWITCHDIR())
        {
            RMX_ME_SWITCH();
        }
        else if (fn == RMX_ME_TAG_LVOICESFX())
        {
            u16 fgm = RMX_ME_FIRST();

            if ((RMX_ME_HELD()) != 0)
            {
                fgm = RMX_ME_SECOND();
            }
            RMX_ME_TAUNT();
        }
        else
        {
            rmx_command_run_common(fp, &cmd, fn, &advance);
        }
    }
    RMX_ME_NEXT();
}

static void rmx_load_command_2(FTStruct *fp, FTMotionScript *ms)
{
    RMX_ME_CURSOR();
    s32 idx = (s32)RMX_ME_OPCODE() - 0xD0;
    u32 fn;
    u32 advance;

    rmx_cmd_timing_pad();
    if (idx < 0)
    {
        return;
    }
    advance = 4;
    fn = RMX_ME_SKIP();
    if (fn != 0)
    {
        if (fn == RMX_ME_TAG_SKIPSIZE8())
        {
            advance = 8;
        }
        else
        {
            rmx_command_run_common(fp, &cmd, fn, &advance);
        }
    }
    RMX_ME_NEXT();
}

// 0x800E02A8
void rmxHP_ftMainUpdateMotionEventsAll(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    RMX_ME_COUNT()
        FTMotionScript *ms = &fp->motion_scripts[0][i];
        u32 ev_kind;

        if (ms->p_script != NULL)
        {
            if (ms->script_wait != F32_MAX)
            {
                ms->script_wait -= DObjGetStruct(fighter_gobj)->anim_speed;
            }
            while (TRUE)
            {
                if (ms->p_script == NULL)
                {
                    break;
                }
                else
                {
                    if (ms->script_wait == F32_MAX)
                    {
                        if (DObjGetStruct(fighter_gobj)->anim_speed <= fighter_gobj->anim_frame)
                        {
                            break;
                        }
                        else ms->script_wait = -fighter_gobj->anim_frame;
                    }
                    else if (ms->script_wait > 0.0F)
                    {
                        break;
                    }
                    RMX_ME_LOOP();
                    ev_kind = ftMotionEventCast(ms, FTMotionEventMakeEffect1)->opcode;

                    if ((ev_kind == nFTMotionEventEffect || ev_kind == nFTMotionEventEffectItemHold) && (fp->is_events_forward))
                    {
                        ftMotionEventAdvance(ms, FTMotionEventMakeEffect);
                    }
                    else ftMainParseMotionEvent(fighter_gobj, fp, ms, ev_kind);
                }
            }
        }
    }
    if (!(fp->is_events_forward))
    {
        for (i = 0; i < ARRAY_COUNT(fp->motion_scripts); i++)
        {
            fp->motion_scripts[1][i] = fp->motion_scripts[0][i];
        }
    }
}

// 0x800E0478
void rmxHP_ftMainUpdateMotionEventsForward(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 i;

    for (i = 0; i < ARRAY_COUNT(fp->motion_scripts[0]); i++)
    {
        FTMotionScript *ms = &fp->motion_scripts[0][i];
        u32 ev_kind;

        if (ms->p_script != NULL)
        {
            if (ms->script_wait != F32_MAX)
            {
                ms->script_wait -= DObjGetStruct(fighter_gobj)->anim_speed;
            }
            while (TRUE)
            {
                if (ms->p_script == NULL)
                {
                    break;
                }
                else
                {
                    if (ms->script_wait == F32_MAX)
                    {
                        if (DObjGetStruct(fighter_gobj)->anim_speed <= fighter_gobj->anim_frame)
                        {
                            break;
                        }
                        else ms->script_wait = -fighter_gobj->anim_frame;
                    }
                    else if (ms->script_wait > 0.0F)
                    {
                        break;
                    }
                    RMX_ME_FORWARD();
                    ev_kind = ftMotionEventCast(ms, FTMotionEventDefault)->opcode;

                    switch (ev_kind)
                    {
                    case nFTMotionEventClearAttackCollID:
                    case nFTMotionEventClearAttackCollAll:
                    case nFTMotionEventSetAttackCollDamage:
                    case nFTMotionEventSetAttackCollSize:
                    case nFTMotionEventSetAttackCollSoundLevel:
                    case nFTMotionEventRefreshAttackCollID:
                    case nFTMotionEventPlayFGM:
                    case nFTMotionEventPlayLoopSFXStoreInfo:
                    case nFTMotionEventStopLoopSFX:
                    case nFTMotionEventPlayVoiceStoreInfo:
                    case nFTMotionEventPlayLoopVoiceStoreInfo:
                    case nFTMotionEventPlayFGMStoreInfo:
                    case nFTMotionEventPlaySmashVoice:
                    case nFTMotionEventSetFlag0:
                    case nFTMotionEventSetFlag1:
                    case nFTMotionEventSetFlag2:
                    case nFTMotionEventSetAirJumpAdd:
                    case nFTMotionEventSetAirJumpMax:
                    case nFTMotionEventSetColAnim:
                    case nFTMotionEventResetColAnim:
                    case nFTMotionEventMakeRumble:
                    case nFTMotionEventStopRumble:
                    case nFTMotionEventSetAfterImage:
                        ftMotionEventAdvance(ms, FTMotionEventDefault);
                        break;

                    case nFTMotionEventEffect:
                    case nFTMotionEventEffectItemHold:
                        ftMotionEventAdvance(ms, FTMotionEventMakeEffect);
                        break;

                    case nFTMotionEventMakeAttackColl:
                    case nFTMotionEventMakeAttackCollScaled:
                        ftMotionEventAdvance(ms, FTMotionEventMakeAttack);
                        break;

                    case nFTMotionEventSetAttackCollOffset:
                        ftMotionEventAdvance(ms, FTMotionEventSetAttackOffset);
                        break;

                    default:
                        ftMainParseMotionEvent(fighter_gobj, fp, ms, ev_kind);
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < ARRAY_COUNT(fp->motion_scripts[0]); i++)
    {
        fp->motion_scripts[1][i] = fp->motion_scripts[0][i];
    }
}

// 0x800E0654
void rmxHP_ftMainUpdateMotionEventsForwardEffect(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 i;

    for (i = 0; i < ARRAY_COUNT(fp->motion_scripts[1]); i++)
    {
        FTMotionScript *ms = &fp->motion_scripts[1][i];
        u32 ev_kind;

        if (ms->p_script != NULL)
        {
            if (ms->script_wait != F32_MAX)
            {
                ms->script_wait -= DObjGetStruct(fighter_gobj)->anim_speed;
            }
            while (TRUE)
            {
                if (ms->p_script == NULL)
                {
                    break;
                }
                else
                {
                    if (ms->script_wait == F32_MAX)
                    {
                        if (DObjGetStruct(fighter_gobj)->anim_speed <= fighter_gobj->anim_frame)
                        {
                            break;
                        }
                        else ms->script_wait = -fighter_gobj->anim_frame;
                    }
                    else if (ms->script_wait > 0.0F)
                    {
                        break;
                    }
                    RMX_ME_FORWARD();
                    ev_kind = ftMotionEventCast(ms, FTMotionEventDefault)->opcode;

                    switch (ev_kind)
                    {
                    case nFTMotionEventEnd:
                    case nFTMotionEventSyncWait:
                    case nFTMotionEventAsyncWait:
                    case nFTMotionEventSetDamageThrown:
                    case nFTMotionEventLoopBegin:
                    case nFTMotionEventLoopEnd:
                    case nFTMotionEventSubroutine:
                    case nFTMotionEventReturn:
                    case nFTMotionEventGoto:
                    case nFTMotionEventPauseScript:
                    case nFTMotionEventEffect:
                    case nFTMotionEventEffectItemHold:
                        ftMainParseMotionEvent(fighter_gobj, fp, ms, ev_kind);
                        break;

                    case nFTMotionEventMakeAttackColl:
                    case nFTMotionEventMakeAttackCollScaled:
                        ftMotionEventAdvance(ms, FTMotionEventMakeAttack);
                        break;

                    case nFTMotionEventSetAttackCollOffset:
                    case nFTMotionEventSetThrow:
                    case nFTMotionEventSetParallelScript:
                        ftMotionEventAdvance(ms, FTMotionEventDouble);
                        break;

                    case nFTMotionEventSetDamageCollPartID:
                        ftMotionEventAdvance(ms, FTMotionEventSetDamageCollPartID);
                        break;

                    default:
                        ftMotionEventAdvance(ms, FTMotionEventDefault);
                        break;
                    }
                }
            }
        }
    }
}
