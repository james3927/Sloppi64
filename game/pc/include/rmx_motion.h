/* Decode N64 command fields from native-order script words. A command
 * consumes its own iteration on the host, including a jump to another script. */
#ifdef PORT
#include <ft/ftremix/ftremixenvcolor.h>
#include <sys/utils.h>
#include "remix/remix_ram_image.h"

extern void port_log(const char *fmt, ...);
extern void *srd_home_rmxCommandTable(void);
extern void *srd_home_rmxCommandTable2(void);
extern void *srd_home_rmxCommandHitboxDirTable(void);
extern void *srd_home_rmxCommandHitboxFgmTable(void);
extern void *srd_home_rmxCommandTranslationMultTable(void);
extern void *srd_home_rmxCharEnvColorMovesetTable(void);

static inline u32 srdMEWord(const u8 *cmd)
{
    return *(const u32 *)cmd;
}

static inline f32 srdMEFloat(const u8 *cmd)
{
    union { u32 word; f32 f; } value;
    value.word = srdMEWord(cmd) << 16;
    return value.f;
}

static inline sb32 srdMEIsCommand(FTStruct *fp, FTMotionScript *ms)
{
    return (unsigned)fp->player < MAXCONTROLLERS && (ms->p_script[0] >> 24) >= 0xD0;
}

static inline void srdMEStop(GObj *fighter, FTMotionScript *ms, s32 i)
{
    port_log("SSB64: ftMainUpdateMotionEventsAll - watchdog script=%d opcode=%u wait=%f ptr=%p frame=%f speed=%f\\n",
             i, (unsigned)(ms->p_script[0] >> 26), ms->script_wait, (void *)ms->p_script,
             fighter->anim_frame, DObjGetStruct(fighter)->anim_speed);
    ms->p_script = NULL;
}

/* NULL denotes the child-only operation. The N64 subtracts a fixed offset
 * to make TopN's child look like the root of a temporary GObj. */
static inline void srdMESpeed(FTStruct *fp, GObj *target, f32 speed)
{
    DObj *joint;
    if (target != NULL)
    {
        gcSetAnimSpeed(target, speed);
        return;
    }
    for (joint = DObjGetStruct(fp->fighter_gobj)->child; joint; joint = gcGetTreeDObjNext(joint))
        joint->anim_speed = speed;
}

static inline void srdMEDirection(FTStruct *fp, u32 word)
{
    unsigned index = (word >> 8) & 0xFF;
    if (index < 4)
        ((s32 **)srd_home_rmxCommandHitboxDirTable())[fp->player][index] = word & 0xFF;
}

static inline void srdMEClearFall(FTStruct *fp)
{
    fp->is_absorb = FALSE;
    fp->absorb_lr = 0;
    fp->is_goto_attack100 = FALSE;
    fp->is_fastfall = FALSE;
}

static inline u16 srdMESound(u32 addr)
{
    const u32 *word = (const u32 *)remix_ram_image_resolve(addr & ~3U);
    if (word == NULL) return 0xFFFF;
    return (u16)((addr & 2) ? *word : (*word >> 16));
}

static inline void srdMEColor(FTStruct *fp, u32 rgba)
{
    ((u32 *)srd_home_rmxCharEnvColorMovesetTable())[fp->player] = rgba;
    ftRemixEnvColorSetMoveset(fp->player, rgba);
}

static inline void srdMESwitch(FTStruct *fp)
{
#ifdef SRD_OVERRIDE_rmxCommandSwitchDirection
    extern void rmxCommandSwitchDirection(FTStruct *);
    rmxCommandSwitchDirection(fp);
#else
    fp->lr = -fp->lr;
#endif
}

static inline void srdMETaunt(FTStruct *fp, u8 *cmd, u16 fgm)
{
#ifdef SRD_OVERRIDE_rmxLVoiceSfx
    extern void rmxLVoiceSfx(FTStruct *, u32 *);
    (void)fgm;
    rmxLVoiceSfx(fp, (u32 *)cmd);
#else
    (void)cmd;
    ftParamPlayVoice(fp, fgm);
#endif
}

/* The dispatch tables contain 32-bit ROM code addresses used only as tags. */
#define RMX_ME_TAG_FSM() 0x804700d4U
#define RMX_ME_TAG_ARMOUR() 0x8047012cU
#define RMX_ME_TAG_HITBOXDIR() 0x804702a4U
#define RMX_ME_TAG_TRANSMULT() 0x804703a4U
#define RMX_ME_TAG_YVEL() 0x80470144U
#define RMX_ME_TAG_FASTFALL() 0x8047015cU
#define RMX_ME_TAG_PLAYSFXRANDOM() 0x80470184U
#define RMX_ME_TAG_SETKINETIC() 0x8047025cU
#define RMX_ME_TAG_SETHITBOXFGM() 0x804706b0U
#define RMX_ME_TAG_SETENVCOLOR() 0x804707d4U
#define RMX_ME_TAG_SWITCHDIR() 0x8047028cU
#define RMX_ME_TAG_JUMPTOMOVESET() 0x804707f8U
#define RMX_ME_TAG_LVOICESFX() 0x80470214U
#define RMX_ME_TAG_SKIPSIZE8() 0x80470818U
#define RMX_ME_ANIM() union { f32 f; u32 u; } anim; u32 *anim_wait = &anim.u; anim.f = dobj->anim_speed
#define RMX_ME_CHILD() dobj->anim_speed = anim.f; target = NULL
#define RMX_ME_SPEED() srdMESpeed(fp, target, speed.f)
#define RMX_ME_ARMOUR() fp->knockback_resist_status = srdMEFloat(cmd)
#define RMX_ME_DIR() srdMEDirection(fp, srdMEWord(cmd))
#define RMX_ME_TRANS() ((f32 *)srd_home_rmxCommandTranslationMultTable())[fp->player] = srdMEFloat(cmd)
#define RMX_ME_YVEL() fp->physics.vel_air.y = srdMEFloat(cmd)
#define RMX_ME_JUMPS() fp->jumps_used
#define RMX_ME_KINETICS() fp->ga
#define RMX_ME_FGMS() u16 *tbl = ((u16 (*)[4])srd_home_rmxCommandHitboxFgmTable())[fp->player]
#define RMX_ME_FGM() u16 fgm = (u16)srdMEWord(cmd)
#define RMX_ME_SLOT() if (flags < 4) tbl[flags] = fgm
#define RMX_ME_BASE() u8 *file_base = fp->data->p_file_mainmotion ? (u8 *)*fp->data->p_file_mainmotion : NULL
#define RMX_ME_GOTO() *p_cmd = file_base ? file_base + (u16)srdMEWord(cmd) : NULL
#define RMX_ME_CURSOR() u8 *cmd = (u8 *)ms->p_script
#define RMX_ME_NEXT() ms->p_script = cmd ? (u32 *)(cmd + advance) : NULL
#define RMX_ME_RUN() ((const u32 *)srd_home_rmxCommandTable())[idx]
#define RMX_ME_SKIP() ((const u32 *)srd_home_rmxCommandTable2())[idx]
#define RMX_ME_FLAG() FTStruct *ff = fp
#define RMX_ME_SET() ff->is_fastfall = TRUE
#define RMX_ME_CLEAR() srdMEClearFall(ff)
#define RMX_ME_AUDIBLE() !fp->is_muted
#define RMX_ME_PICK() u16 fgm = srdMESound(srdMEWord(cmd + 4) + r * 2)
#define RMX_ME_VOICE_KIND() if (fgm == 0xFFFF) { /* Missing sound entry. */ } else if (((srdMEWord(cmd) >> 8) & 0xFF) == 1)
#define RMX_ME_COLOR() srdMEColor(fp, srdMEWord(cmd + 4))
#define RMX_ME_SWITCH() srdMESwitch(fp)
#define RMX_ME_HELD() fp->input.pl.button_hold & fp->input.button_mask_l
#define RMX_ME_TAUNT() srdMETaunt(fp, cmd, fgm); advance = 8
#define RMX_ME_FIRST() ((u16)srdMEWord(cmd))
#define RMX_ME_SECOND() ((u16)srdMEWord(cmd + 4))
#define RMX_ME_OPCODE() (srdMEWord(cmd) >> 24)
#define RMX_ME_ARG() ((srdMEWord(cmd) >> 16) & 0xFF)
#define RMX_ME_LOW() (srdMEWord(cmd) & 0xFF)
#define RMX_ME_LOOP() if (++watchdog >= 256) { srdMEStop(fighter_gobj, ms, i); break; } if (srdMEIsCommand(fp, ms)) { rmx_load_command_1(fp, ms); continue; }
/* load_command_2_ returns into the parent's own decode of the NEXT command (lw a3, 0(v0); srl a3, 26) with no loop-top
 * check. A vanilla command next runs as usual (same as `continue`); a second custom command in a row is an opcode
 * >= 0x34 there: ForwardEffect's default skips it by 4 bytes without running it, Forward's default hands it to
 * ftMainParseMotionEvent (a no-op) and the next pass runs it. Falling through keeps both (set1#576: Slippy's
 * SpecialHiEnd D3 D0 04 must not run its D0 fsm_ in ForwardEffect). */
#define RMX_ME_FORWARD() if (srdMEIsCommand(fp, ms)) { rmx_load_command_2(fp, ms); if ((ms->p_script == NULL) || !srdMEIsCommand(fp, ms)) continue; }
#define RMX_ME_COUNT() s32 i; for (i = 0; i < ARRAY_COUNT(fp->motion_scripts); i++) { s32 watchdog = 0;
#else /* IDO */
#define RMX_ME_TAG_FSM() (u32)rmxCmdFsm
#define RMX_ME_TAG_ARMOUR() (u32)rmxCmdArmour
#define RMX_ME_TAG_HITBOXDIR() (u32)rmxCmdHitboxDir
#define RMX_ME_TAG_TRANSMULT() (u32)rmxCmdTransMult
#define RMX_ME_TAG_YVEL() (u32)rmxCmdYVel
#define RMX_ME_TAG_FASTFALL() (u32)rmxCmdFastFall
#define RMX_ME_TAG_PLAYSFXRANDOM() (u32)rmxCmdPlaySfxRandom
#define RMX_ME_TAG_SETKINETIC() (u32)rmxCmdSetKinetic
#define RMX_ME_TAG_SETHITBOXFGM() (u32)rmxCmdSetHitboxFgm
#define RMX_ME_TAG_SETENVCOLOR() (u32)rmxCmdSetEnvColor
#define RMX_ME_TAG_SWITCHDIR() (u32)rmxCmdSwitchDir
#define RMX_ME_TAG_JUMPTOMOVESET() (u32)rmxCmdJumpToMoveset
#define RMX_ME_TAG_LVOICESFX() (u32)rmxCmdLVoiceSfx
#define RMX_ME_TAG_SKIPSIZE8() (u32)rmxCmdSkipSize8
#define RMX_ME_ANIM() u32 *anim_wait = (u32 *)((u8 *)dobj + 0x78)
#define RMX_ME_CHILD() target = (GObj *)((u8 *)dobj - 0x64)
#define RMX_ME_SPEED() gcSetAnimSpeed(target, speed.f)
#define RMX_ME_ARMOUR() *(u32 *)((u8 *)fp + 0x7E8) = ((u32)((u16 *)cmd)[1]) << 16
#define RMX_ME_DIR() rmxCommandHitboxDirTable[fp->player][cmd[2]] = cmd[3]
#define RMX_ME_TRANS() rmxCommandTranslationMultTable[fp->player] = ((u32)((u16 *)cmd)[1]) << 16
#define RMX_ME_YVEL() *(u32 *)((u8 *)fp + 0x4C) = ((u32)((u16 *)cmd)[1]) << 16
#define RMX_ME_JUMPS() *(u8 *)((u8 *)fp + 0x148)
#define RMX_ME_KINETICS() *(u32 *)((u8 *)fp + 0x14C)
#define RMX_ME_FGMS() s16 *tbl = rmxCommandHitboxFgmTable[fp->player]
#define RMX_ME_FGM() s16 fgm = ((s16 *)cmd)[1]
#define RMX_ME_SLOT() tbl[flags] = fgm
#define RMX_ME_BASE() u32 file_base = *(u32 *)(*(u32 *)(*(u32 *)((u8 *)fp + 0x9C4) + 0x2C))
#define RMX_ME_GOTO() *p_cmd = (u8 *)(file_base + ((u16 *)cmd)[1])
#define RMX_ME_CURSOR() u8 *cmd = (u8 *)ms->p_script
#define RMX_ME_NEXT() ms->p_script = (u32 *)(cmd + advance)
#define RMX_ME_RUN() rmxCommandTable[idx]
#define RMX_ME_SKIP() rmxCommandTable2[idx]
#define RMX_ME_FLAG() u8 *ff = (u8 *)fp + 0x18D
#define RMX_ME_SET() *ff |= 0x08
#define RMX_ME_CLEAR() *ff &= 0x07
#define RMX_ME_AUDIBLE() ((*(s32 *)((u8 *)fp + 0x190)) << 4) >= 0
#define RMX_ME_PICK() u16 fgm = ((u16 *)(*(u32 *)(cmd + 4)))[r]
#define RMX_ME_VOICE_KIND() if (cmd[2] == 1)
#define RMX_ME_COLOR() rmxCharEnvColorMovesetTable[fp->player] = ((u32 *)cmd)[1]
#define RMX_ME_SWITCH() *(u32 *)((u8 *)fp + 0x44) ^= 0xFFFFFFFEU
#define RMX_ME_HELD() *(s16 *)((u8 *)fp + 0x1BC) & *(s16 *)((u8 *)fp + 0x1BA)
#define RMX_ME_TAUNT() ftParamPlayVoice(fp, fgm); advance = 8
#define RMX_ME_FIRST() ((u16 *)cmd)[1]
#define RMX_ME_SECOND() ((u16 *)cmd)[3]
#define RMX_ME_OPCODE() cmd[0]
#define RMX_ME_ARG() cmd[1]
#define RMX_ME_LOW() cmd[3]
#define RMX_ME_LOOP() rmx_load_command_1(fp, ms)
#define RMX_ME_FORWARD() rmx_load_command_2(fp, ms)
#define RMX_ME_COUNT() s32 i; for (i = 0; i < ARRAY_COUNT(fp->motion_scripts); i++) {
#endif
