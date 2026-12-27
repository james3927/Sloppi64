/* PC (LP64, clang/gcc/MSVC) form of the twin macros. See rmx.h and architecture §3.
 * M1 state: the forms below are the contract; RMX_F / RMX_U / RMX_CALL / RMX_DATA bind through per-twin generated
 * headers (layout table, union_picks.csv, decomp symbol map, homes.csv), which make_twin.py writes in M4.
 * Until a twin has its generated binding header, using one of them is a compile error, never a silent raw offset. */
#ifndef SRD_RMX_PC_H
#define SRD_RMX_PC_H

#ifdef RMX_FPR_HEADER
#include "rmx_params.h"
#endif

#ifdef RMX_MPR_HEADER
#include "rmx_model_reset.h"
#endif

#ifdef RMX_MPID_HEADER
#include "rmx_model_part.h"
#endif

#ifdef RMX_PDMG_HEADER
#include "rmx_damage.h"
#endif

#ifdef RMX_SPAWN_HEADER
#include "rmx_spawn.h"
#endif

#ifdef RMX_ME_HEADER
#include "rmx_motion.h"
#endif

#ifdef RMX_IP_HEADER
#include "rmx_interrupt.h"
#endif

#ifdef RMX_HC_HEADER
#include "rmx_hit_collision.h"
#endif

#ifdef RMX_HIT_HEADER
#include "rmx_hit_interact.h"
#endif

#ifdef RMX_KH_HEADER
#include "rmx_kirby_hat.h"
#endif

#ifdef RMX_ZC_LANDING_HEADER
#include <if/interface.h>
#include <mn/mnvsmode/mnremixvsstats.h>
#include "enhancements/enhancements.h"
/* The final valid player is port four. Each tag below is compared with a
 * word in the Remix jump table and never converted to a host pointer. */
#define RMX_ZC_ROWS() SCPlayerData *player
#define RMX_ZC_END() SCPlayerData *last
#define RMX_ZC_START() player = gSCManagerBattleState->players
#define RMX_ZC_LAST() player + GMCOMMON_PLAYERS_MAX - 1
#define RMX_ZC_KIND() player->pkind
#define RMX_ZC_FIGHTER() player->fighter_gobj
#define RMX_ZC_STEP() ++player
#define RMX_ZC_STAGE() gSCManagerSceneData.spgame_stage
#define RMX_ZC_MAGNIFY() gIFCommonPlayerInterface.is_magnify_display
#define RMX_ZC_HIT() mnRemixVSStatsCountTracker(fp->player, nMNRemixVSStatsTrackerZCancelSuccess)
#define RMX_ZC_MISS() mnRemixVSStatsCountTracker(fp->player, nMNRemixVSStatsTrackerZCancelMiss)
#define RMX_ZC_GLIDE() rmxToggleZCancelOpts[1] == 4 && !port_enhancement_IsAutoZCancelEnabled()
#define RMX_ZC_OPTIONS() do { \
    if (port_enhancement_IsAutoZCancelEnabled()) goto plain_landing; \
    if (port_enhancement_IsFailedZCancelFlashEnabled()) ftParamCheckSetFighterColAnimID(fighter_gobj, nGMColAnimFighterDamageFireStart, 15); \
    opt = rmxTogglePunishZCancel[1]; \
    } while (0)
#define RMX_ZC_SAVE() const u32 saved_speed = flag1
#define RMX_ZC_RESTORE() flag1 = saved_speed
#define RMX_ZC_EGG() fp->status_vars.common.captureyoshi.effect_gobj = NULL
#define RMX_ZC_CLEAR() fp->unk_ft_0x7A0 = 0.0F
#define RMX_ZC_UP() fp->physics.vel_air.y = 64.0F
#define RMX_ZC_TRIP() fp->status_vars.common.damage.hitstun_tics = 8
#define RMX_ZC_KO() do { \
    ko_fp->p_loop_sfx = NULL; \
    ko_fp->loop_sfx_id = 0; \
    ftParamResetColAnim(&ko_fp->colanim); \
    } while (0)
#define RMX_ZC_DECL_ON() enum { rmxCruelOn = 0x8050F7D0U }
#define RMX_ZC_DECL_LAVA() enum { rmxCruelLava = 0x8050F7ECU }
#define RMX_ZC_DECL_TAUNT() enum { rmxCruelTaunt = 0x8050F804U }
#define RMX_ZC_DECL_BURY() enum { rmxCruelBury = 0x8050F814U }
#define RMX_ZC_DECL_EGG() enum { rmxCruelEgg = 0x8050F824U }
#define RMX_ZC_DECL_RANDOM() enum { rmxCruelRandom = 0x8050F868U }
#define RMX_ZC_DECL_SHIELDBREAK() enum { rmxCruelShieldBreak = 0x8050F890U }
#define RMX_ZC_DECL_KO() enum { rmxCruelKO = 0x8050F8ACU }
#define RMX_ZC_DECL_LAUGH() enum { rmxCruelLaugh = 0x8050F918U }
#define RMX_ZC_DECL_TRIP() enum { rmxCruelTrip = 0x8050FA14U }
#define RMX_ZC_DECL_SLEEP() enum { rmxCruelSleep = 0x8050FA70U }
#define RMX_ZC_DECL_SUCCESS()
#define RMX_ZC_DECL_MISS()
#define RMX_ZC_DECL_SPEED()
#define RMX_ZC_DECL_INTERFACE()
#endif

/* A verified source may fall off the end of a non-void function as its N64 original does (wpYoshiStarMakeWeapon: the
 * asm leaves v0 as it is). In C that is defined as long as no caller reads the value; such a twin runs behind an
 * adapter (pc/bind/adapters.csv) that never reads it. BSR builds with -Werror=return-type, so twins relax it. */
#if defined(__clang__) || defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif

/* Field path from the layout table: the generated header defines RMX_F_BIND_<type>_<off>(ptr) as (ptr)->path and
 * _Static_asserts the N64 offset and size. */
#define RMX_F(ptr, type, off) RMX_F_BIND_##type##_##off(ptr)
#define RMX_U(ptr, type, off, member) RMX_U_BIND_##off##_##member(ptr)
/* Decomp symbol by N64 address, from the symbol map: RMX_CALL_BIND_<addr> names the function. */
#define RMX_CALL(addr, fntype) ((fntype)RMX_CALL_BIND_##addr)
#define RMX_RESOLVE(x) PORT_RESOLVE(x)
/* BSR declares reloc-file labels as offset values (intptr_t), not objects: (intptr_t)llFoo, as BSR's own C does. */
#define RMX_LL(x) (x)
#if defined(SRD_OVERRIDE_efManagerQuakeMakeEffect) && defined(_EFTYPES_H_) && defined(_SCENE_H_)
/* Quake has only a forward declaration of the fighter and local externs
 * for its four N64 labels. The host supplies the offsets as macros. */
#include <ft/fighter.h>
#include <reloc_data.h>
#endif

/* Both layouts have 10-byte SYControllers. Subtract array elements before
 * converting to the byte distance the donor divides by 10. The host keeps
 * the fighter port for an unassigned controller. */
#define RMX_CONTROLLER_BYTES(fp) (((fp)->input.controller ? \
    (fp)->input.controller - gSYControllerDevices : (fp)->player) * sizeof(SYController))

#if defined(SRD_OVERRIDE_ifCommonBattleGoUpdateInterface) && defined(_INTERFACE_H_)
#include <gm/gmremixtwelvecb.h>
/* Preserve the volatile stride read, but index the host's SCPlayerData array. */
#define RMX_PLAYER_AT(b, i, stride) ((void)(stride), (u8 *)&(b)->players[i])
#define RMX_QUERY(name) name()
/* The pause path clears all four float bit patterns in the shared pan home. */
#define RMX_PAN_WORDS(name) ((u32 *)(name))
#endif

#if defined(SRD_OVERRIDE_ifCommonPlayerDamageProcDisplay) && defined(_FIGHTER_H_) && defined(_SCENE_H_)
static inline u8 *srdHudPortFighter(s32 port)
{
    GObj *fighter = gSCManagerBattleState->players[port].fighter_gobj;
    return fighter ? (u8 *)ftGetStruct(fighter) : NULL;
}
/* The HUD can outlive the fighter during a KO. The host keeps both
 * fields on the battle player too (ifRemixDragonKingHudApplyDamageColor). */
#define RMX_HUD_BYTE(b, off, path, sub, port) \
    ((b) ? *RMX_AS((FTStruct *)(b), off, path, sub) : gSCManagerBattleState->players[port].path)
#endif

/* The port represents the Remix Stamina rule as Timed Stock plus a menu flag.
 * The verified code compares the transfer byte to 5 and counts HP from zero. */
#if defined(SRD_OVERRIDE_ftParamStopVoiceRunProcDamage) || defined(SRD_OVERRIDE_ifCommonPlayerDamageUpdateDigits)
#include <gm/gmremixstamina.h>
#define RMX_VS_RULES() (rmxStaminaIsActive() ? 5 : gSCManagerTransferBattleState.game_rules)
#endif
/* The same field in BSR's layout. */
#define RMX_AT(b, off, path) ((u8 *)&(b)->path)
/* Restore the host type of an untyped pointer before selecting a field. */
#define RMX_NATIVE(T, value) ((T)(value))
#define RMX_ATP(b, off, path) RMX_AT(b, off, path)
/* Parenthesized base casts in ftCommonAttackAirCheckInterruptCommon. */
#define RMX_ASP(b, off, path, sub) RMX_AS(b, off, path, sub)
#define RMX_FWP(T, b, off) RMX_FW(T, b, off)
#ifdef SRD_OVERRIDE_ftCommonDeadInitStatusVars
/* The host passes a fighter object on both the blast and Stamina paths.
 * Keep its early sleep guard before any wait, physics or score changes. */
struct FTStruct;
extern void ftRemixAiLogRecoverDead(struct FTStruct *);
extern int ftRemixStaminaIsOutOfStock(struct FTStruct *);
#define RMX_DEAD_CALLER() const FTStruct *caller_s1 = ftGetStruct(fighter_gobj)
#define RMX_DEAD_PORT() caller_s1->player
#define RMX_DEAD_SETUP() s32 wait; ftRemixAiLogRecoverDead(fp); if (ftRemixStaminaIsOutOfStock(fp)) { ftCommonSleepSetStatus(fighter_gobj); return; }
#endif
/* Both callers pass the address of the native entry_pos member. */
/* Each PC entry call borrows the active descriptor. Animations use the
 * same fighter's live special file slots (rows 7 and 8 in ftremixentrydata.c). */
#if defined(SRD_OVERRIDE_efManagerLinkEntryWaveMakeEffect) || defined(SRD_OVERRIDE_efManagerLinkEntryBeamMakeEffect)
extern void srdBsrInstallLinkEntry(struct GObj *, int);
#define RMX_LINK_WAVE_ROOT() DObj *entry_root = DObjGetStruct(effect_gobj)
#define RMX_LINK_WAVE_UPDATE() srdBsrInstallLinkEntry(effect_gobj, 0)
#define RMX_LINK_WAVE_OWNER() entry_root->user_data.p = fp
#define RMX_LINK_MARINA_ROOT() DObj *entry_root = DObjGetStruct(effect_gobj)
#define RMX_LINK_MARINA_SLOT() void **entry_slot = &entry_root->user_data.p
#define RMX_LINK_MARINA_UPDATE() srdBsrInstallLinkEntry(effect_gobj, 0)
#define RMX_LINK_MARINA_OWNER() *entry_slot = fp
#define RMX_LINK_BEAM_OWNER() DObjGetStruct(effect_gobj)->user_data.p = fp
#define RMX_LINK_BEAM_UPDATE() srdBsrInstallLinkEntry(effect_gobj, 1)
#endif
#define RMX_ARWING_WING() (*RMX_FP(*posp)->data->p_file_special3)
#define RMX_ARWING_BODY(label) srdArwingBodyFile(RMX_FP(*posp)->data->p_file_special2, gFTDataFoxSpecial2)
#define RMX_ARWING_BIND() efGetStruct(effect_gobj)->fighter_gobj = RMX_FP(pos)->fighter_gobj
#if defined(SRD_OVERRIDE_efManagerFoxEntryArwingMakeEffect)
static inline void *srdArwingBodyFile(void **slot, void *shared)
{
    return (slot && *slot) ? *slot : shared;
}
#endif
#define RMX_CAR_FILE2(label) RMX_FP(*posp)->data->p_file_special2
#define RMX_CAR_FILE3(label) RMX_FP(*posp)->data->p_file_special3
#define RMX_ENTRY_OWNER(pos) ((FTStruct *)((u8 *)(pos) - offsetof(FTStruct, entry_pos)))
/* SRD_OVERRIDE_* is shared by all translation units. The legacy audio
 * declarations in other twins cannot coexist with n_libaudio.h. */
#ifdef RMX_SEQ_PLAYER_HEADER
#include <n_audio/n_libaudio.h>
#include <gm/gmremixmidirules.h>
#define RMX_SEQ_PLAYER() N_ALSeqPlayer
/* syAudioStopBGM stores -1. Read the live song once before indexing. */
static inline u8 srdMasterVolumeOverride(const u8 *table, s32 song)
{
    return (u32)song < GMREMIX_MIDI_COUNT ? table[song] : 0;
}
#define RMX_MASTER_VOLUME(table, song) srdMasterVolumeOverride((table), (song))
#endif
#ifdef SRD_OVERRIDE_ifCommonPlayerDamageSetDigitPositions
/* The port's player_pos_x points at the full s32 elements in ifcommon.c. */
extern s32 dIFCommonPlayerDamagePositionOffsetsX[];
#endif
#ifdef SRD_OVERRIDE_ftCommonSpecialLwCheckInterruptCommon
#include <fighter_registry.h>
#include <mn/mnvsmode/mnremixvsstats.h>
#define RMX_DSP_TABLE_DECL()
#define RMX_DSP_TRACKER_DECL()
#define RMX_DSP_HANDLER(fp) rmxGroundDspTable((fp)->fkind, PORT_FIGHTER_SPECIAL_LW)
#define RMX_DSP_COUNT(at, gobj) ((void)(at), rmxSpecialTracker(ftGetStruct(gobj)->player, nMNRemixVSStatsSpecialDown))
#define RMX_DSP_CALL(proc, gobj) do { if ((proc) != NULL) (proc)(gobj); } while (0)
#endif
#ifdef SRD_OVERRIDE_ftCommonSpecialHiCheckInterruptCommon
#include <fighter_registry.h>
#include <mn/mnvsmode/mnremixvsstats.h>
/* The port indexes counters by [port][special] and registers native handlers
 * for both stock and added fighters. Neither table has the N64 array layout. */
#define RMX_USP_TRACKER_DECL()
#define RMX_USP_COUNT(port) rmxVsStatsUspTracker((port), nMNRemixVSStatsSpecialUp)
#define RMX_GROUND_USP_DECL()
#define RMX_GROUND_USP(fp, gobj) do { \
    PortFTSpecialEnterFn enter = rmxGroundUspTable((fp)->fkind, PORT_FIGHTER_SPECIAL_HI); \
    if (enter != NULL) enter(gobj); \
} while (0)
#endif
/* Each row is four Vec2f values. Keep the unadjusted Y row of the item
 * hook in the contiguous native-word RAM image (see homes.csv). */
extern void *srd_home_rmxCustomShuffleTable(void);
#define RMX_DRAW_ATTACHMENT(mtx, joint) srdDrawAttachmentMatrix((mtx), (joint))
#define RMX_SHUFFLE_BASE(rows) ((u8 *)(rows))
#define RMX_SHUFFLE_POS(table, row, frame) (&((const Vec2f (*)[4])(table))[row][frame])
/* BSR keeps that state in its own word (path + sub, by weapon family; raw_offsets.REMIX_OWNED). */
#define RMX_SX(b, off, path, sub) ((u8 *)&(b)->path + (sub))
/* Basketball rebound and fire state lives in the host's item pool (decomp patch 0036). */
void *srdBsrBasketballWord(void *item, unsigned int n64_off);
#define RMX_BBALL(b, off) ((u8 *)srdBsrBasketballWord((b)->item_gobj, (off)))
/* Reflect.override_item_reflect_routine_ reads the custom ID first in memory.
 * A missing collision is ordinary reflection, as in ftRemixReflectGetKind. */
/* Marina's custom ID is the high half of the native reflect word. */
#define RMX_ITEM_REFLECT_PAIR(fp) \
    const u32 reflect_word = (fp)->special_coll ? (u32)(fp)->special_coll->kind : 0; \
    const u16 reflect[2] = { (u16)(reflect_word >> 16), (u16)reflect_word }
#define RMX_ITEM_STORE_CHARGE(fp, ip) ftRemixMarinaDSPSetAddCharge(fp, rmxMarinaGetItemLevel(ip))
#define RMX_ITEM_BADGE(fp) rmxFranklinBadgePlayers(fp)
#if defined(SRD_OVERRIDE_ftMainSearchHitItem) && defined(_FIGHTER_H_)
extern sb32 itRemixFranklinBadgeIsActive(FTStruct *fp);
extern void ftRemixMarinaDSPSetAddCharge(FTStruct *fp, s32 charge);
#endif
#define RMX_ITEM_REFLECT_KIND(fp) \
    const u32 reflect_kind = (fp)->special_coll ? (u32)(fp)->special_coll->kind : 0; \
    const s16 kind[2] = { (s16)(reflect_kind >> 16), (s16)(reflect_kind & 0xFFFF) }
/* Patch 0043 exposes the Shadow Ball factory. Samus uses a different descriptor. */
#define RMX_MEWTWO_ATTACH(gobj, pos, charge) srdBsrMewtwoAttach(gobj, pos, charge)
/* Bombchu's rolling sound lives in item_vars on the port, away from
 * the original attack collision slot. Clear the full native pointer. */
struct ITStruct;
void **srdBsrYLinkBombchuFgmHandle(struct ITStruct *ip);
#define RMX_BOMBCHU_CLEAR(ip, off) (*srdBsrYLinkBombchuFgmHandle(ip) = NULL)
#define RMX_ANGLE10(angle) BITFIELD_SEXT10(angle)
/* A Remix word in a vanilla pointer slot or struct hole: per-object side storage (pc-m6 srdside.c). */
void *srdSideSlot(void *obj, unsigned int n64_off, unsigned int size);
#define RMX_SH(T, b, off) ((u8 *)srdSideSlot((b), (off), sizeof(T)))
/* A vanilla bitfield word tested, set or cleared whole through flag bits: BSR's named bitfields instead. */
#define RMX_BM(T, b, off, mask, pcexpr) (pcexpr)
#define RMX_BS(T, b, off, mask, pcexpr) (pcexpr)
#define RMX_BC(T, b, off, mask, pcexpr) (pcexpr)
/* The accessor reads the same field in BSR's layout. */
#define RMX_AM(name, b, off, path) name((u8 *)&(b)->path, 0)
/* Some verified units keep their struct bases as u8 * throughout. */
#define RMX_BYTE_AT(b, off, owner, path) ((u8 *)&((owner *)(b))->path)
#define RMX_BYTE_AM(name, b, off, owner, path) name(RMX_BYTE_AT(b, off, owner, path), 0)
#define RMX_JUMP_TAP_LOW(fp) ((s8)((fp)->input.pl.button_tap & 0xFF))
#define RMX_BYTE_IX(b, off, owner, path) (((owner *)(b))->path)
/* Gordo saves pointers in volatile O32 stack words across engine calls. */
#define RMX_PTR_WORD() uintptr_t

/* The Gordo overlay is private to itremixgordo.c. Keep the original owner
 * pointer and timers there, including when BSR takes over for resting. */
void *srdBsrGordoWord(struct ITStruct *ip, unsigned int off);
#define RMX_GORDO_AT(b, off) ((u8 *)srdBsrGordoWord((struct ITStruct *)(b), (off)))
#define RMX_GORDO_AM(name, b, off) name(RMX_GORDO_AT(b, off), 0)
/* Gordo.asm copies fp+0x12 to ip+0x12 (inside the vanilla type word).
 * BSR's minion factories copy the fighter's handicap into ip->handicap. */
#define RMX_GORDO_HANDICAP(ip, fp) (((ITStruct *)(ip))->handicap = ((FTStruct *)(fp))->handicap)
#define RMX_GORDO_REHIT(ip) (((ITStruct *)(ip))->attack_coll.can_rehit_shield = TRUE)
#define RMX_GORDO_BLAST_DECL() extern sb32 rmxItemWaddleDeeMinionBlastZone(GObj *item_gobj)
#define RMX_GORDO_BLAST(ip) (((ITStruct *)(ip))->proc_dead = rmxItemWaddleDeeMinionBlastZone)
/* The host treats -0.0f as stationary. A refresh clears only the four victim_gobj words (Gordo.asm stores 0 at
 * 0x224/0x22C/0x234/0x23C), as BSR's itRemixGordoClearVictimGobjs does; itMainClearAttackRecord also reset the victim
 * flags (timer_rehit, group_id) and changed later hits (ship gate cluster C and the items-only Dedede replays). */
#define RMX_GORDO_MOVING(ip) (((ITStruct *)(ip))->physics.vel_air.x != 0.0F)
#define RMX_GORDO_REFRESH(ip)                                                                          \
    do                                                                                                 \
    {                                                                                                  \
        ITStruct *srd_gordo_ip_ = (ITStruct *)(ip);                                                    \
        u32 srd_gordo_i_;                                                                              \
        for (srd_gordo_i_ = 0; srd_gordo_i_ < ARRAY_COUNT(srd_gordo_ip_->attack_coll.attack_records); \
             srd_gordo_i_++)                                                                           \
            srd_gordo_ip_->attack_coll.attack_records[srd_gordo_i_].victim_gobj = NULL;                \
    } while (0)
/* Crash DSP Dig GFX store (zz-srd-crash-dsp-dig-gfx-n64-word.patch): the host pointer goes to the BSR slot and the
 * N64 word at status_vars +4 (0x0B1C) gets CRASH_DSP_DIG_GFX_N64_WORD, a kseg0 address or 0, because statuses after
 * DSP read that word stale (Squat pass_wait, fuzz 1083). */
#define RMX_CRASH_SET_DIG_GFX(fp, gobj)                                                                       \
    do                                                                                                        \
    {                                                                                                         \
        extern GObj **srdBsrCrashDigGfxSlot(FTStruct *);                                                      \
        GObj *srd_dig_gfx_ = (gobj);                                                                          \
        *srdBsrCrashDigGfxSlot(fp) = srd_dig_gfx_;                                                            \
        ((u32 *)&(fp)->status_vars)[1] = (srd_dig_gfx_ != NULL) ? 0x80000000u : 0u;                           \
    } while (0)
/* Only the intact batch-2 donors need these extra engine prototypes. */
#ifdef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <it/itmanager.h>
#include <sys/objman.h>
#include <it/itfighter/itlinkbomb.h>
#include <gm/gmcollision.h>
#include <it/itmap.h>
#define fcos __cosf
/* Declare the void * providers with their real ABI. The donors' u8[]
 * declarations then redeclare these private views, as in homes.h. */
extern void *srd_home_rmxItemGordoAttributes(void);
extern void *srd_home_rmxItemGordoItemStateTable(void);
static inline u8 (*srdGordoAttributes(void))[]
{
    return (u8 (*)[])srd_home_rmxItemGordoAttributes();
}
static inline u8 (*srdGordoItemStateTable(void))[]
{
    return (u8 (*)[])srd_home_rmxItemGordoItemStateTable();
}
#undef rmxItemGordoAttributes
#undef rmxItemGordoItemStateTable
#define rmxItemGordoAttributes (*srdGordoAttributes())
#define rmxItemGordoItemStateTable (*srdGordoItemStateTable())
#endif

/* Dragon King reads a per-port byte on N64. BSR keeps it in a record. */
#define RMX_DK_CATCH(fp, proc) ftYoshiSpecialNSetCatchParams((FTStruct *)(fp), proc)
#define RMX_DK_CLOAK_DECL() extern sb32 dItemCloakingDeviceCloakedPlayers(s32 player)
#define RMX_DK_CLOAK(player) dItemCloakingDeviceCloakedPlayers(player)
/* The N64 fake object's 0x54 prefix is too small for a native FTAttributes. */
#define RMX_DK_ATTR(fake) (&(FTAttributes){ .air_friction = (fake).air_friction })
/* The physics donor inlines the friction setup. When both twins are
 * selected, dispatch that one step through the separate verified helper. */
#ifdef SRD_OVERRIDE_ftRemixDragonKingUSPAirPullFriction
extern void srd_twin_ftRemixDragonKingUSPAirPullFriction(struct FTStruct *);
#define RMX_DK_FRICTION(fp, attr) srd_twin_ftRemixDragonKingUSPAirPullFriction(fp)
#else
#define RMX_DK_FRICTION(fp, attr) ftPhysicsApplyAirVelXFriction(fp, attr)
#endif
/* The same bytes of the little-endian field: sub = N - k - size for big-endian byte k of an N-byte field. */
#define RMX_AS(b, off, path, sub) ((u8 *)&(b)->path + (sub))
#define RMX_AMS(name, b, off, path, sub) name((u8 *)&(b)->path + (sub), 0)
#define RMX_IX(b, off, path, sub) (((u8 *)&(b)->path)[sub])
#define RMX_A0(b, path, sub) ((u8 *)&(b)->path + (sub))
/* The same bytes in their home (pc/bind/homes.c srd_raw_home, declared in homes.h). */
#define RMX_RA(addr) ((uintptr_t)srd_raw_home(addr))
/* RMX_LH(T, L, addr): a local `T *L` set to the homed label L's own address. The label macro (homes.h) already reads the
 * home; this declares its accessor with the element type, as the parent's `extern T L[]` would. */
#define RMX_LH(T, L, addr) extern T (*srd_home_##L(void))[]
/* RMX_FW(T, fp, off): a Remix scratch word in FTStruct passive_vars/status_vars (raw_offsets.py fighter-word).
 * BSR keeps the aligned N64 word natively at the same relative byte of its own union (ft/ftremix/ftremixfields.c
 * ftRemixFighterWord, which exits on an offset outside those ranges); a narrower read takes the bytes the big-endian
 * word puts there (N64 byte k of size s -> native byte 4 - k - s). The site keeps its *(T *) cast. */
struct FTStruct;
int *ftRemixFighterWord(struct FTStruct *fp, unsigned int n64_offset);
#define RMX_FW(T, b, off) ((u8 *)ftRemixFighterWord((b), (off) & ~3u) + (4 - ((off) & 3) - sizeof(T)))
#define RMX_FWP(T, b, off) RMX_FW(T, b, off)
/* RMX_FWM(NAME, T, b, off): the same word through the parent's own accessor macro NAME(b, off) = *(T *)((u8 *)b + off) */
#define RMX_FWM(NAME, T, b, off) (*(T *)RMX_FW(T, b, off))
/* Host stores a native GObj pointer at the word's start. Only mapped null stores use this form. */
#define RMX_FWM_GOBJ(NAME, b, off) (*(GObj **)ftRemixFighterWord((b), (off)))
/* RMX_FWO(T, b, off, pcoff): the N64 word at off is the one BSR keeps at the slot of N64 offset pcoff (pc/layout/fighter-words.csv
 * `off:` rows: BSR's Conker DSP overlay starts at status_vars+0, N64 at 0xB20) */
#define RMX_FWO(T, b, off, pcoff) RMX_FW(T, b, pcoff)
/* RMX_FWA(T, b, off, acc, esz): the word is BSR's element [b->player] of a per-player static table whose base the decomp patch
 * exports as acc(void) (`acc:` rows: Dedede's minion, Sonic's USP flags), elements esz bytes */
#define RMX_FWA(T, b, off, acc, esz) ((u8 *)(acc)() + (size_t)(b)->player * (esz))
#define RMX_FWMO(NAME, T, b, off, pcoff) (*(T *)RMX_FWO(T, b, off, pcoff))
#define RMX_FWMA(NAME, T, b, off, acc, esz) (*(T *)RMX_FWA(T, b, off, acc, esz))
/* Match ftRemixBanjoUSPBufferButtons: store the full sticky halfword per player,
 * then expose its high byte to the verified B-button test. The initial callback
 * clears this same slot. Do not alias the unrelated common status union. */
#define RMX_BANJO_TAPS(dst, b) do { \
    u16 *srd_taps = (u16 *)RMX_FWA(u16, b, 0x0B18, srdBsrBanjoUSPButtonPressBuffer, sizeof(u16)); \
    *srd_taps |= (b)->input.pl.button_tap; \
    (dst) = *srd_taps >> 8; \
} while (0)
#define RMX_FWM1(NAME, T, b, off) (*(T *)RMX_FW(T, b, off))
#define RMX_FWU(T, b, off) RMX_FW(T, b, off)
/* RMX_XL links the parent's extern label to BSR's target (make_twin.remix_extern_links). */
#ifdef _MSC_VER
/* COFF aliases are link-wide. Marina and Dedede use the same label for different objects. */
#ifdef rmxMarinaDSPAbsorbSetup
#define absorb_struct srdMarinaDSPAbsorbStruct
#endif
/* Expand the local name first, then stringify the whole directive as one _Pragma operand. */
#define SRD_XL_PRAGMA(directive) _Pragma(#directive)
#define SRD_XL_COFF(name, target) SRD_XL_PRAGMA(comment(linker, "/alternatename:" #name "=" #target))
#define RMX_XL(name, target) SRD_XL_COFF(name, target)
#else
#define RMX_XL(name, target) __asm__(".set " #name ", " #target);
#endif
/* RMX_LE(ms): an unmatched LoopEnd (Remix Mewtwo USP_END.bin) indexes loop_count[-2]: on N64 that aliases script_id/p_script and the
 * script ends, on LP64 it loops forever. BSR's PORT guard, kept: end the script. Used as a statement before the `if (--loop_count...)`. */
/* RMX_YM(var): `f32 var = 1.0F;` on N64 (Slippy.animate_part_patch_ enters the asm body with 1.0F); on PC BSR's Slippy path sets a global
 * Y multiplier around the call (gcRemixPlayDObjAnimJointScaledY), so the twin reads it. */
#define RMX_YM(var) extern void *srdBsrAnimTranslateYScale(void); f32 var = *(f32 *)srdBsrAnimTranslateYScale();
#define RMX_LE(ms) if ((ms)->script_id < 2) { (ms)->p_script = NULL; break; }
/* The port stores [player][tracker]. A flat array of success counts would
 * overwrite the wrong tracker for every port after the first. */
#if defined(SRD_OVERRIDE_ftCommonPassiveSetStatus) || defined(SRD_OVERRIDE_ftCommonPassiveStandSetStatus)
#include <mn/mnvsmode/mnremixvsstats.h>
#define RMX_TECH_DECL()
#define RMX_TECH_COUNT(port) mnRemixVSStatsCountTracker((port), nMNRemixVSStatsTrackerTechSuccess)
#endif
/* The host stores jump_state inside each player's Pwing data. Its getter
 * exposes the nonzero test needed by the aerial height multiplier. */
#ifdef SRD_OVERRIDE_ftCommonJumpAerialSetStatus
#include <it/itremix/itremixpwing.h>
#define RMX_PWING_DECL()
#define RMX_PWING_JUMP(fp) rmxPwingJumpFlag(fp)
#endif
/* The two cliff action bases are 0 and 3 in both enums. */
#ifdef SRD_OVERRIDE_ftCommonCliffQuickOrSlowSetStatus
#define nFTCommonCliffStatusClimbQuick nFTCommonCliffKindClimbQuick
#define nFTCommonCliffStatusClimbSlow nFTCommonCliffKindClimbSlow
#endif
#ifdef SRD_OVERRIDE_ftCommonCapturePulledProcCapture
#include <fighter_registry.h>
#define RMX_CAPTURE_ACTION(kind) port_fighter_custom_capture_action(kind)
#endif
/* Compare the stored N64 code address against the table's original words.
 * Each tag home contains one aligned uint32_t, independent of host ASLR. */
#define RMX_JAB_TAG(label) (*(const u32 *)(const void *)(label))
/* Use the host's registered Wario, Marina or Piano routine after the
 * original N64 table's nonzero test. Never call into the MIPS shim. */
#ifdef SRD_OVERRIDE_ftCommonCaptureShoulderedProcInterrupt
#include <fighter_registry.h>
#define RMX_DK_INTERRUPT(gobj, fp, func) port_fighter_custom_capture_dk_interrupt((fp)->fkind, fp)
#define RMX_DK_ROW(kind) ((u32)(kind) < 97U ? rmxCustomCaptureDkInterruptTable[kind] : 0U)
#endif
/* Program numbers occupy seven bits. The host checks its narrower range
 * before filling the requested slot. Each compound literal lives through
 * the enclosing block, with no shared scratch or persistent image cache. */
#define RMX_MIDI_SONG_DECL() extern void *srd_home_rmxBGMSafeId(void)
#define RMX_MIDI_PRIORITY_DECL() extern u8 *rmxMIDIPriorityTables(s32, s32, u8 *)
#define RMX_MIDI_BEND_DECL() extern s16 *rmxMIDIBendRangeTables(s32, s32, s16 *)
#define RMX_MIDI_PRIORITY_ROW(program) rmxMIDIPriorityTables(*(s32 *)srd_home_rmxBGMSafeId(), (program), (u8[128]){0})
#define RMX_MIDI_BEND_ROW(program) rmxMIDIBendRangeTables(*(s32 *)srd_home_rmxBGMSafeId(), (program), (s16[128]){0})
/* Patch 0025 represents the capsule wrapper by arming the palette draw
 * for a port. Leave proc set to the wrapper's Mario or Kirby delegate.
 * The air/ground switches replace the accessory and disarm the draw. */
#if defined(SRD_OVERRIDE_ftMarioSpecialNInitStatusVars) || defined(SRD_OVERRIDE_ftKirbyCopyMarioSpecialNInitStatusVars)
extern void wpRemixMarioFireballSetCapsuleArmed(struct FTStruct *fp, int is_armed);
#define RMX_CAPSULE_DECL()
#define RMX_CAPSULE_ARM(proc) rmxCapsuleSubroutine(fp, TRUE)
#define RMX_CAPSULE_ADDR(proc, addr) RMX_CAPSULE_ARM(proc)
#endif
/* GRAttackColl is 28 bytes in the host. Its FGM override belongs to
 * the matching surface rule, outside the collision object. */
#ifdef SRD_OVERRIDE_ftMainUpdateDamageStatGround
struct GRAttackColl;
extern int srdBsrGroundFgm(const struct GRAttackColl *coll);
#define RMX_GROUND_LOG_DECL() extern FTHitLog sFTMainHitLogs[10];
#define RMX_GROUND_LOG(index) sFTMainHitLogs[index]
#define RMX_GROUND_FGM(coll) srdBsrGroundFgm(coll)
#endif
/* ftmain.c grows the host's one obstacle array to twelve slots. Its
 * clear/add/remove paths already operate on that array and count. Keep
 * the parent's two-slot declaration local to its ordinary-stage view. */
#if (defined(SRD_OVERRIDE_ftMainSearchHitHazard) || defined(SRD_OVERRIDE_ftMainClearGroundElementsAll)) && defined(_GRTYPES_H_)
#include <gr/grremix/grremixbarrel.h>
extern GRObstacle sFTMainGroundObstacles[GRREMIX_BARREL_OBSTACLES_BANJO];
/* Both ROM sentinels are unrelated globals on PC. The host clears its entire
 * shared array even on ordinary stages. Use its true one-past pointer. */
static inline GRObstacle *srdBsrObstacleEnd(void)
{
    return sFTMainGroundObstacles + GRREMIX_BARREL_OBSTACLES_BANJO;
}
#define RMX_OBSTACLE_BASE() (*srdBsrBarrelArray())
#define RMX_BARREL_END() srdBsrObstacleEnd()
#define RMX_OBSTACLE_END() srdBsrObstacleEnd()
static inline GRObstacle (*srdBsrBarrelArray(void))[]
{
    return &sFTMainGroundObstacles;
}
static inline GRObstacle (*srdBsrNormalObstacles(void))[2]
{
    return (GRObstacle (*)[2])sFTMainGroundObstacles;
}
#define sFTMainGroundObstacles (*srdBsrNormalObstacles())
#define rmxBarrelArray (*srdBsrBarrelArray())
#define rmxBarrelArraySize sFTMainGroundObstaclesNum
#endif
/* The common rmxAnnouncerMain binding plays the charge announcement.
 * Recovery and Sing instead use 0052's picker and the parent's own sound call. */
#ifdef SRD_OVERRIDE_ftCommonAppealSetStatus
extern unsigned int srdBsrTauntItemIndex(unsigned int port);
extern unsigned int srdBsrTauntItemKind(unsigned int index);
#define RMX_TAUNT_INDEX(fp) rmxTauntSpawnItem((fp)->player)
#define RMX_TAUNT_KIND(index) rmxTauntItemTable(index)
#endif
#if defined(SRD_OVERRIDE_ftParamSetHealDamage) || defined(SRD_OVERRIDE_efManagerPurinSingMakeEffect) || defined(SRD_OVERRIDE_ftCommonAppealSetStatus) || defined(SRD_OVERRIDE_ftCommonThrownReleaseThrownUpdateStats)
extern u64 srdBsrMagnetAnnouncerPick(s32 mode, s32 count, void *calls);
#define RMX_HEAL_CALL(fn, mode, count, calls) srdBsrMagnetAnnouncerPick(mode, count, calls)
#endif
/* Command overrides live in four rows. The host ignores invalid players
 * but still clears the fighter's hitboxes. Sink such writes in block-local
 * storage. Each N64 sound word clears a pair of native halfword slots. */
#define RMX_HITBOX_DIR_ROW(port) ((u32)(port) < 4U ? rmxHitboxDirTable[port] : (s32[4]){0})
#define RMX_HITBOX_FGM_ROW(port) ((u32)(port) < 4U ? rmxHitboxFgmTable[port] : (u16[4]){0})
#define RMX_HITBOX_FGM_PTR(name) u16 *name
#define RMX_HITBOX_FGM_NONE(fgm, index) ((fgm)[2 * (index)] = (fgm)[2 * (index) + 1] = 0xFFFF)
/* Match src/remix/verified/turbo_dedede_check_hat_dedede.c including
 * kind zero. A missing capture owner keeps the host's ordinary wait. */
#ifdef SRD_OVERRIDE_ftCommonCaptureWaitKirbySetStatus
#define RMX_CAPTURE_OWNER(fp) ((fp)->capture_gobj != NULL ? ftGetStruct((fp)->capture_gobj) : NULL)
#ifdef SRD_OVERRIDE_ftRemixDededeCaptureWaitBreakout
struct FTStruct;
extern s32 srd_twin_ftRemixDededeCaptureWaitBreakout(struct FTStruct *);
#define RMX_DEDEDE_HAT(fp) ((fp) == NULL ? 0 : srd_twin_ftRemixDededeCaptureWaitBreakout(fp))
#else
#define RMX_DEDEDE_HAT(fp) ((fp) == NULL ? 0 : (fp)->fkind == 0x40 ? 0x40 : (fp)->fkind == 0)
#endif
#endif
/* Calling the vanilla one-argument symbol bypasses Sandbag's status selection. */
#define RMX_DOWN_BOUNCE_CHECK(g) rmxHP_ftCommonDownBounceCheckUpOrDown((g), (g))
/* The host Chomp callback obtains wp from g. It has the same one-argument
 * prototype as the other update, map and dead callbacks. */
#define RMX_WP_DISPATCH(proc, g, wp) ((proc)(g))
/* The host counter takes no arguments. The two N64 call sites also set a0/a1. */
#define RMX_WP_GROUP_ID(owner, part) wpManagerGetGroupID()
#define RMX_CHARGE_LOOP(fp, sound) ftParamPlayLoopSFX((fp), (u16)(sound))
/* Peach and Wolf select either the clamp or an air-control function.
 * Only the clamp returns a value. Discard it after the correctly typed call. */
#ifdef _FTPHYSICS_H_
static inline void srdBsrClampAirVelX(FTStruct *fp, FTAttributes *attr)
{
    (void)ftPhysicsCheckClampAirVelXDecMax(fp, attr);
}
#define RMX_AIR_CLAMP(type) srdBsrClampAirVelX
#endif
/* PeppyNSP.begin_main_ loads +0xAE0 at 0x80573D54, as do the shoot helpers.
 * The current IDO donor loads Samus's adjacent +0xADC field. */
#define RMX_PEPPY_BEGIN_CHARGE(fp) ((fp)->passive_vars.samus.charge_recoil)
/* Resolve file 6 through the host's loaded fighter slot. Its size getter
 * also keeps the default multiplier for a player outside the four ports. */
#ifdef SRD_OVERRIDE_efManagerNessPsychicMagnetMakeEffect
#include <ft/ftremix/ftremixeffects.h>
#include <ft/ftremix/ftremixhooks.h>
#define RMX_MAGNET_DESC(desc) ftRemixNessPsiMagnetDesc(ftGetStruct(fighter_gobj), &(desc))
#define RMX_MAGNET_SIZE(table, port) ftRemixSizeGetMultiplier(port)
#endif
#ifdef SRD_OVERRIDE_ftParamSetModelPartDetailAll
#include <gm/gmremixpanel.h>
/* Costumes.model_display_for_port tracks the live CSS panel, including the 1P guard. */
#define RMX_MODEL_DISPLAY(table, port) gmRemixPanel(MODEL_DISPLAY, port)
#endif
/* RMX_BR(T, b, off) / RMX_BW(T, b, off, v): a whole packed bitfield byte read or stored; PC packs / unpacks BSR's
 * named bitfields in N64 bit order (MSB first) through SRD_BR_<off> / SRD_BW_<off>, one pair per supported byte.
 * Add a byte by writing its pair from pc/layout/n64.txt (fields at that offset) and BSR's names. */
#define RMX_BR(T, b, off) ((T)SRD_BR_##off(b))
#define RMX_BW(T, b, off, v) SRD_BW_##off(b, v)
/* FTStruct+0x18D: is_absorb, absorb_lr:2, is_goto_attack100, is_fastfall, is_magnify_show, is_limit_map_bounds,
 * is_invisible */
#define SRD_BR_0x18D(b) ((u32)(((b)->is_absorb & 1) << 7 | ((b)->absorb_lr & 3) << 5 | \
                               ((b)->is_goto_attack100 & 1) << 4 | ((b)->is_fastfall & 1) << 3 | \
                               ((b)->is_magnify_show & 1) << 2 | ((b)->is_limit_map_bounds & 1) << 1 | \
                               ((b)->is_invisible & 1)))
#define SRD_BR_0x18d SRD_BR_0x18D
/* All writers include ft/fighter.h first. Other seams can have only a forward declaration. */
#ifdef _FIGHTER_H_
static inline u8 SRD_BW_0x18D(struct FTStruct *b, u32 v)
{
    int lr = (v >> 5) & 3;
    b->is_absorb = (v >> 7) & 1;
    b->absorb_lr = lr < 2 ? lr : lr - 4;  /* signed two-bit field */
    b->is_goto_attack100 = (v >> 4) & 1;
    b->is_fastfall = (v >> 3) & 1;
    b->is_magnify_show = (v >> 2) & 1;
    b->is_limit_map_bounds = (v >> 1) & 1;
    b->is_invisible = v & 1;
    return (u8)v;
}
#define SRD_BW_0x18d SRD_BW_0x18D
#endif
/* RMX_DX(addr, expr): a raw address as a value whose PC spelling is a C expression (remix-addr-symbols.csv kind expr) */
#define RMX_DX(addr, expr) ((uintptr_t)(expr))
#define RMX_LVAL(n64, pc) (pc)
#define RMX_DECL(n64, pc) pc
/* SheikDSP.attack_collision_._end is passed through a1 as status flags
 * in the verified CheckRecoil call. Keep its bits independent of ASLR. */
#define SRD_SHEIK_DSP_RECOIL_FLAGS 0x80566ACCU
/* BowserNSP.main_ reads a stack word on N64. Model the zero value that
 * selects ammo_sub = 2 in ftRemixBowserNSPUpdateFlame. The active-frame
 * counter at 0x0B24 still governs release, independently of this read. */
#define RMX_BOWSER_STEP(gobj, fp) 0
/* A base already typed as u8 * in the donor. Take the actual field's
 * address so the decomp's null-based offsetof never runs under UBSan. */
#define RMX_BYTE_PTR(T, b, off, path) ((u8 *)&((T *)(b))->path)
#define RMX_BYTE_VAL(T, b, off, path) (*RMX_BYTE_PTR(T, b, off, path))
/* Paste L before homes.h expands the label to its typed view. The offset is in bytes. */
#define RMX_DH(addr, L, off) ((uintptr_t)srd_home_##L() + (off))
/* RMX_XN(f): the parent's own extern of a function rmx_pc_decls.h declares with BSR's type; on PC that line declares an
 * unused alias, so calls see BSR's prototype only (make_twin.apply_rules) */
#define RMX_XN(name) srd_xn_##name
/* Keep the twin's function pointer type without converting through an object pointer. */
#define RMX_CF(addr, fntype, sym) ((fntype)&(sym))
/* Take the address of the symbol itself, including scalar objects and function entry points. */
#define RMX_VS(addr, sym) ((uintptr_t)&(sym))
/* BSR keeps these fields as u32 reloc tokens under PORT: resolve as BSR's own C does. */
#define RMX_AU(off, b, path, sub) ((uintptr_t)((u8 *)&(b)->path + (sub)))
#define RMX_IF(b, field, k, path, sub) (((u8 *)&(b)->path)[sub])
#define RMX_AM1(name, T, b, path, sub) (*(T *)((u8 *)&(b)->path + (sub)))
#define RMX_RT(T, x) ((T)PORT_RESOLVE(x))
#define RMX_RTA(T, x, i) ((T)PORT_RESOLVE(((u32 *)PORT_RESOLVE(x))[i]))
/* a token BSR also converts on first use: the same fixup, else the twin reads unconverted data */
void *portFixupFTTexturePartContainer(void *container);
#define RMX_RTF(T, fix, x) ((T)fix((void *)PORT_RESOLVE(x)))
#define RMX_DATA(label) RMX_DATA_BIND_##label
/* DObj.dls itself is native. Its entries may be tokens or native pointers. */
#define RMX_DL_AT(dls, i) ((Gfx *)PORT_RESOLVE_ARRAY(dls, i))

/* The training parents declare a scalar at entry + 4. Other readers
 * declare the whole menu entry and explicitly subscript it. */
#if defined(_SC1PTRAINING_H_) && defined(rmxToggleDragonKingHud)
extern void *srd_home_rmxToggleDragonKingHud(void);
static inline u32 *srdTrainingHudToggle(void)
{
    return (u32 *)srd_home_rmxToggleDragonKingHud() + 1;
}
#undef rmxToggleDragonKingHud
#define rmxToggleDragonKingHud (*srdTrainingHudToggle())
#endif

extern void *srd_home_rmxTransferTimeRemain(void);
#define RMX_DATA_BIND_rmxTransferTimeRemain srd_home_rmxTransferTimeRemain()
/* Character.gfx_routine_end compares numeric N64 jump words. The override
 * is a live port setting and is sampled only for the current player. */
#define RMX_COL_OVERRIDE_DECL() extern s32 rmxGfxRoutinePortOverrideTable(s32)
#define RMX_COL_OVERRIDE(port) rmxGfxRoutinePortOverrideTable(port)

/* Keep the provider's void *(void) ABI. The parent's array declaration
 * redeclares only the translation-unit-local view, as in homes.h. */
#define SRD_PARENT_ARRAY(label, type) \
    extern void *srd_home_##label(void); \
    static inline type (*srd_view_##label(void))[] \
    { return (type (*)[])srd_home_##label(); }
#if defined(SRD_OVERRIDE_ftParamResetStatUpdateColAnim) && defined(_FIGHTER_H_)
SRD_PARENT_ARRAY(rmxCharacterGfxRoutineEndTable, u32)
SRD_PARENT_ARRAY(rmxMewtwoChargeGfxRoutine, u8)
SRD_PARENT_ARRAY(rmxSheikChargeGfxRoutine, u8)
SRD_PARENT_ARRAY(rmxMarinaChargeGfxRoutine, u8)
SRD_PARENT_ARRAY(rmxDededeChargeGfxRoutine, u8)
SRD_PARENT_ARRAY(rmxPeppyChargeGfxRoutine, u8)
#undef rmxCharacterGfxRoutineEndTable
#undef rmxMewtwoChargeGfxRoutine
#undef rmxSheikChargeGfxRoutine
#undef rmxMarinaChargeGfxRoutine
#undef rmxDededeChargeGfxRoutine
#undef rmxPeppyChargeGfxRoutine
#define rmxCharacterGfxRoutineEndTable (*srd_view_rmxCharacterGfxRoutineEndTable())
#define rmxMewtwoChargeGfxRoutine (*srd_view_rmxMewtwoChargeGfxRoutine())
#define rmxSheikChargeGfxRoutine (*srd_view_rmxSheikChargeGfxRoutine())
#define rmxMarinaChargeGfxRoutine (*srd_view_rmxMarinaChargeGfxRoutine())
#define rmxDededeChargeGfxRoutine (*srd_view_rmxDededeChargeGfxRoutine())
#define rmxPeppyChargeGfxRoutine (*srd_view_rmxPeppyChargeGfxRoutine())
#endif

#if defined(SRD_OVERRIDE_ftCommonThrowSetStatus) && defined(_FIGHTER_H_)
#include <if/ifremixannouncer.h>
SRD_PARENT_ARRAY(rmxFThrownActionTable, s32)
SRD_PARENT_ARRAY(rmxBThrownActionTable, s32)
#undef rmxFThrownActionTable
#undef rmxBThrownActionTable
#define rmxFThrownActionTable (*srd_view_rmxFThrownActionTable())
#define rmxBThrownActionTable (*srd_view_rmxBThrownActionTable())
static inline void srdSeismicTossAnnouncement(void)
{
    if (ifRemixAnnouncerIsActive())
        ifRemixAnnouncerPlayCall(nIFRemixAnnouncerCallSeismicToss);
}
#endif
#if defined(SRD_OVERRIDE_ftMainPlayHitSFX) && defined(_FIGHTER_H_)
typedef u16 SrdHitSoundRow[nGMHitLevelEnumCount];
SRD_PARENT_ARRAY(rmxCharacterSoundTypeJTable, SrdHitSoundRow)
#undef rmxCharacterSoundTypeJTable
#define rmxCharacterSoundTypeJTable (*srd_view_rmxCharacterSoundTypeJTable())
#endif
#undef SRD_PARENT_ARRAY

/* The descriptor copy must live until wpManagerMakeWeapon, beyond the
 * selecting if block. The host helper changes only the loaded file. */
#if defined(SRD_OVERRIDE_wpFoxBlasterMakeWeapon) && defined(_WEAPON_H_) && defined(_FIGHTER_H_)
#include <wp/wpfox/wpfoxremixblaster.h>
#define RMX_F_BIND_s32_8(ptr) ((ptr)->fkind)
#define RMX_FOX_DESC(name) WPDesc *name; WPDesc srd_laser_desc = dWPFoxBlasterWeaponDesc
#define RMX_DATA_BIND_rmxJFoxLaserDesc (rmxJFoxLaserDesc(fp, &srd_laser_desc), &srd_laser_desc)
#endif

/* FTStruct.attack_colls starts at 0x294 with four 0xC4-byte elements on
 * N64. Use the native array and stride, including on 64-bit builds. */
#define RMX_F_BIND_FTAttackColl_0x294(ptr) ((ptr)->attack_colls[0])
#define RMX_HITBOX_INDEX(fp, coll) ((u32)((coll) - &RMX_F(fp, FTAttackColl, 0x294)))
/* The provider stores pointers to unsigned halfwords. Convert the value
 * after indexing so the signed -1 sentinel survives without pointer punning. */
#define RMX_HITBOX_SOUND_DECL() extern void *srd_home_rmxCommandHitboxFGMTable(void)
#define RMX_HITBOX_SOUND(port, id) ((u32)(port) < 4 && (id) < 4 ? \
    (s16)((u16 **)srd_home_rmxCommandHitboxFGMTable())[port][id] : -1)
#define RMX_BIASED_INDEX(base, bias, i) ((base)[(i) + (bias)])
#define RMX_BIASED_INDEX2(base, row_bias, col, i) ((base)[(i) + (row_bias)][(col)])

/* Basketball.asm +0x1E8 lives in the same pool. The host exports this read directly. */
#define RMX_BBALL_RESPAWN(ip) rmxBasketballIsRespawning((ip)->item_gobj)
/* FTStruct byte 0x191 bits 4..7 (MSB first) are camera_mode. Preserve the other bits. */
#define RMX_CAMERA_MODE_BIT(fp) ((fp)->camera_mode |= 1)
/* Per-port results and Stamina tables are read through the live getters aliased by homes.h. */
#define RMX_PORT_TABLE(T, label) extern s32 label(s32)
#define RMX_PORT_VALUE(label, port) label(port)
/* The unpause hook stores zero in all four native float fields. */
#define RMX_PAN_WORD() f32
/* This loader owns file 0x4B and the wallpaper destination, unlike the sprite cache seam. */
extern void ftRemixSpecialZoomWallpaperLoad(void);
extern void *rb_expose_addr__gm_gmremixspecialzoom__sFTRemixSpecialZoomType(void);
/* Punch files are selected by the live fighter or Kirby copy. */
#ifdef SRD_OVERRIDE_efManagerCaptainFalconPunchMakeEffect
struct EFDesc;
struct FTStruct;
extern struct EFDesc *ftRemixCaptainSharedPunchDesc(struct FTStruct *, struct EFDesc *);
extern void ftRemixCaptainSharedPunchAnnounce(struct FTStruct *);
#define RMX_PUNCH_CALL(fp) rmxFirePunchAnnouncement(fp)
#define RMX_PUNCH_DESC(label, fp) label(fp, &dEFManagerCaptainFalconPunchEffectDesc)
#endif
/* Use the same simulation clock as the host rage effect during netplay.
 * Stopwatch exposes its public reader with or without the T9 override. */
#ifdef SRD_OVERRIDE_ftMainProcPhysicsMap
extern int syNetGekkoIsActive(void);
extern unsigned int syNetInputGetTick(void);
extern int itRemixStopwatchIsFunctionAbbr(void);
extern float grRemixSurfaceFriction(unsigned int material);
extern void *srd_home_rmxToggleEntryHazardMode(void);
#define RMX_PHYS_HAZARD() (((s32 *)srd_home_rmxToggleEntryHazardMode())[1])
#define RMX_PHYS_LAG(fp) (itRemixStopwatchIsFunctionAbbr() || ((fp)->hitlag_tics != 0))
#define RMX_PHYS_TIC() (syNetGekkoIsActive() ? syNetInputGetTick() : (u32)dSYAudioCurrentTic)
#define RMX_PHYS_MATERIAL(fp) ((s8)((fp)->coll_data.floor_flags & 0xFF))
#define RMX_PHYS_STAGE() ((s8)gSCManagerBattleState->gkind)
#define RMX_PHYS_FRICTION(fp) rmxSurfaceFrictionTable((fp)->coll_data.floor_flags & MAP_VERTEX_MAT_MASK)
#define RMX_PHYS_DEAD(gobj, prev) ftCommonDeadCheckInterruptCommon(gobj)
#endif
/* Dream Greens stores 36 map-relative words, while vanilla tables are intptr_t.
 * Widen each subtable only on its own stage. Keep vanilla offsets if the image is absent. */
#define RMX_DREAM_TABLES() \
    intptr_t dream_eyes[2][2][2], dream_mouth[2][4][2], dream_lips[2][3], dream_lids[2][3]; \
    const u32 *dream_words = gSCManagerBattleState->gkind == 0x95 ? (const u32 *)rmxDreamGreensOffsets : NULL; \
    if (dream_words) { \
        for (int side = 0; side < 2; ++side) { \
            for (int j = 0; j < 4; ++j) { \
                dream_eyes[side][j / 2][j % 2] = dream_words[4 * side + j]; \
                dream_mouth[side][j][0] = dream_words[8 + 8 * side + 2 * j]; \
                dream_mouth[side][j][1] = dream_words[9 + 8 * side + 2 * j]; \
            } \
            for (int j = 0; j < 3; ++j) { \
                dream_lips[side][j] = dream_words[24 + 3 * side + j]; \
                dream_lids[side][j] = dream_words[30 + 3 * side + j]; \
            } \
        } \
    }
#define RMX_DREAM_EYES() (dream_words ? dream_eyes : dGRPupupuWhispyEyesAnims)
#define RMX_DREAM_MOUTH() (dream_words ? dream_mouth : dGRPupupuWhispyMouthAnims)
#define RMX_DREAM_LIPS() (dream_words ? dream_lips : dGRPupupuWhispyMouthTextures)
#define RMX_DREAM_LIDS() (dream_words ? dream_lids : dGRPupupuWhispyEyesTextures)
/* The host initializes both heights when no edge covers the shadow.
 * Negative collision line IDs denote missing surfaces, never array indices. */
#ifdef SRD_OVERRIDE_ftShadowProcDisplay
struct SYColorRGBA;
extern struct SYColorRGBA mnRemixTeamsGetShadowColor(int team);
extern int itRemixCloakingDeviceIsCloaked(int player);
#define RMX_SHADOW_ALT(name) f32 name = 0.0F
#define RMX_SHADOW_CLOAK(fp) rmxCloakedPlayers((fp)->player)
#define RMX_SHADOW_TEAM(fp) rmxTeamsShadowColors((fp)->team)
#define RMX_SHADOW_GONE(id) ((id) >= 0 && !mpCollisionCheckExistLineID(id))
#endif
#ifdef SRD_OVERRIDE_mpCommonRunFighterSpecialCollisions
#include <mn/mnvsmode/mnremixvsstats.h>
struct GObj;
extern int (*sMPCommonProcPass)(struct GObj *);
#define RMX_LEDGE_PASS() sMPCommonProcPass
#define RMX_LEDGE_SAVE(holder) GObj *rmxPlayerOnCliff = (holder)
#define RMX_LEDGE_COUNT(fp) mnRemixVSStatsCountTracker((fp)->player, nMNRemixVSStatsTrackerLedgeGrab)
#endif
#ifdef SRD_OVERRIDE_ftCommonThrownReleaseThrownUpdateStats
struct FTThrowHitDesc;
struct FTStruct;
extern struct FTThrowHitDesc *srdBsrThrowDesc(struct FTStruct *);
#define RMX_THROW_DESC(fp) srdBsrThrowDesc(fp)
#define RMX_THROW_RANDOM(fp) ((unsigned int)(fp)->player < 4 && (unsigned int)(fp)->status_id < 512 && rmxKnockbackStateTable[(fp)->player] != 0)
#endif
#ifdef SRD_OVERRIDE_efManagerYoshiEggEscapeMakeEffect
#include <gm/gmremixpanel.h>
#include <ft/ftremix/ftremixhooks.h>
extern MObj *srdBsrEggShieldMObj(DObj *);
#define RMX_EGG_DL(dobj)
#define RMX_EGG_LOAD_CMD()
#define RMX_EGG_LOAD_ADDR()
#define RMX_EGG_ATTACH(dobj, mobj) do { (mobj) = rmxShieldEggMObjDesc(dobj); if (!(mobj)) return; } while (0)
#define RMX_EGG_STATE(fp) rmxShieldStateTable(REMIX_PANEL_SHIELD, (fp)->player)
#define RMX_EGG_COSTUME(fp) rmxCostumeShieldColor(fp)
#endif
#define RMX_CLOAK_DECL() extern void srdBsrClearCloaks(void *, u32)
#define RMX_CLOAK_WORD(home) void *cloak_slots = (home); u32 cloaked_players
#define RMX_CLOAK_COMMIT() srdBsrClearCloaks(cloak_slots, cloaked_players);
#define RMX_PWING_CLEAR_DECL() extern void srdBsrClearPwingJumps(void *, u32)
#define RMX_PWING_CLEAR_WORD(home) void *pwing_slots = (home); u32 pwing_flags
#define RMX_PWING_CLEAR_COMMIT() srdBsrClearPwingJumps(pwing_slots, pwing_flags);
#ifdef SRD_OVERRIDE_ftCommonLightGetProcDamage
#include <it/itremix/itremixdango.h>
extern void sc1PRemixAllstarOnHeartUsed(void);
/* The descriptor dispatch logs only valid consume callbacks. Dango falls
 * through to the verified Crash sound and ten-point heal. The host records
 * an All-Star heart after destruction and the 1P bonus update. */
#define RMX_CONSUME_CUSTOM() itRemixIsCustomKind(ip->kind)
#define RMX_CONSUME_LOOKUP() const ITRemixItemDesc *pickup_fn = itRemixGetItemDesc(ip->kind); \
    if (!pickup_fn || !pickup_fn->proc_consume) return; \
    itRemixLogEvent("consume", ip->kind)
#define RMX_CONSUME_OTHER() pickup_fn != &dITRemixDangoItemDesc
#define RMX_CONSUME_CALL() pickup_fn->proc_consume(fp, item_gobj)
#define RMX_CONSUME_HEART()
#define RMX_CONSUME_END() sc1PRemixAllstarOnHeartUsed(); break
#endif
#ifdef SRD_OVERRIDE_itManagerMakeItemSetupCommon
#include <it/itremix/itremix.h>
#include <it/itremix/itremixpickupskip.h>
#define RMX_CUSTOM_MAKER(i) (rmxExtendedItemSpawnTable(ITREMIX_KIND_START + (i))->proc_make)
/* A custom slot is never below the common cutoff. Use the cutoff itself
 * instead of ordering pointers to two unrelated arrays. */
#define RMX_CUSTOM_SLOT(i) ((void)(i), &dITManagerProcMakeList[nITKindCommonEnd + 1])
#define RMX_SKIP_SPAWN_GFX() itRemixPickupSkipGfxIsActive()
#endif
#if (defined(SRD_OVERRIDE_lbParticleMakeChildScriptID) || defined(SRD_OVERRIDE_lbParticleMakeGenerator)) && defined(_LBTYPES_H_)
/* GFX extends the native arrays with 32-bit relocation tokens. A failed
 * extension leaves the old count intact, and some script slots are empty. */
extern u32 *sLBParticleScriptBanks[];
extern u32 *sLBParticleTextureBanks[];
extern s32 sLBParticleScriptBanksNum[];
extern s32 sLBParticleTextureBanksNum[];
static inline s32 srdParticleBank(s32 bank_id, s32 script_id)
{
    s32 id = bank_id & 7;
    LBScript *script;

    if (id >= LBPARTICLE_BANKS_NUM_MAX || (u32)script_id >= (u32)sLBParticleScriptBanksNum[id]
        || !sLBParticleScriptBanks[id] || !sLBParticleTextureBanks[id])
        return LBPARTICLE_BANKS_NUM_MAX;
    script = (LBScript *)PORT_RESOLVE(sLBParticleScriptBanks[id][script_id]);
    if (!script || (u32)script->texture_id >= (u32)sLBParticleTextureBanksNum[id]
        || !PORT_RESOLVE(sLBParticleTextureBanks[id][script->texture_id]))
        return LBPARTICLE_BANKS_NUM_MAX;
    return id;
}
/* Cache the resolved script before the parent rebases its extended index.
 * The generator borrows the same bytecode storage as the child builder. */
#define RMX_GEN_DECL() LBScript *bank
#define RMX_GEN_INVALID(s) (srdParticleBank(bank_id, s) >= LBPARTICLE_BANKS_NUM_MAX)
#define RMX_GEN_STANDARD() ((LBScript *)PORT_RESOLVE(sLBParticleScriptBanks[bank_id & 7][script_id]))
#define RMX_GEN_EXTENDED() ((LBScript *)PORT_RESOLVE(rmxExtendedScripts[bank_id & 7][script_id]))
#define RMX_GEN_SCRIPT() bank
#define RMX_GEN_EXT_TEXTURE() ((LBTexture *)PORT_RESOLVE(rmxExtendedTextures[bank_id & 7][bank->texture_id]))
#define RMX_GEN_TEXTURE() ((LBTexture *)PORT_RESOLVE(sLBParticleTextureBanks[bank_id & 7][bank->texture_id]))
#define RMX_CHILD_BANK(b, s) srdParticleBank(b, s)
#define RMX_CHILD_SCRIPT(s) ((LBScript *)PORT_RESOLVE(rmxExtendedGfxInstructionsMap[id][s]))
#define RMX_CHILD_TEXTURE(s) ((LBTexture *)PORT_RESOLVE(rmxExtendedGfxTextureBlockMap[id][(s)->texture_id]))
#endif
#if defined(SRD_OVERRIDE_ftManagerInitFighter) && defined(_FTTYPES_H_)
#include <stddef.h>
#include <ft/ftremix/ftremixhooks.h>
#include <ft/ftremix/ftremixkirbyhooks.h>
#include <ft/ftremix/ftremixmagichat.h>
#include <ft/ftremix/bowser/ftremixbowserhooks.h>
#include "remix/remix_roster_data.h"
extern void srdInitKirbyFixup(FTStruct *);
extern void srdInitSizePanel(FTStruct *);
extern void srdInitHatPanel(FTStruct *);
extern void srdInitColorPanel(FTStruct *);
extern void *srd_home_rmxKirbyInhaleTable(void);

/* BSR uses host-order copy rows and loads the chosen power's files on
 * demand. Use the one roll from the parent for both data and model. */
static inline s16 srdInitCopyPart(s32 id, size_t offset)
{
    const FTKirbyCopy *table = srd_home_rmxKirbyInhaleTable();
    (void)offset;
    return table[(u32)id < 97 ? id : nFTKindKirby].copy_modelpart_id;
}

static inline void srdInitKirbyCopy(FTStruct *fp, s32 id, s32 spawn_id)
{
    srdInitKirbyFixup(fp);
    fp->passive_vars.kirby.copy_id = id;
    if (id != spawn_id && id != nFTKindKirby && id != REMIX_ID_NONE && (u32)id < 97)
        ftManagerSetupFilesAllKind(id);
}

#ifdef BUGFIX_CRASH_SELFDESTRUCT
#define SRD_INIT_SHIELD() fp->shield_player = -1;
#else
#define SRD_INIT_SHIELD()
#endif
/* N64 script addresses are compared as tokens. The caller test uses
 * the existing make-call flag, and ammo goes through the host's passive
 * word mapping. The native copy flag and boss defaults are not addresses. */
#define RMX_INIT_CALLER() (*(const sb32 *)srd_home_rmxMakeFighterReturn() ? rmxMakeFighterReturn : NULL)
/* The host keeps this field in the 1P scene, outside VS snapshots. */
#define RMX_INIT_LIMBO() do { if (rmxSinglePlayerModeFlag == 5) rmxAllStarLimbo = 0; } while (0)
#define RMX_INIT_PANEL() rmxDebugDamageTable(fp, damage)
#define RMX_INIT_TRAINING() ((s32 *)rmxTrainingStructTable[player])
#define RMX_INIT_MULTIPLIER() ((f32 *)srd_home_rmxSizeMultiplierTable() + player)
#define RMX_INIT_SCRIPT() u32 script = rmxInitialScriptTable[fp->fkind]
#define RMX_INIT_IGNORE() TRUE
#define RMX_INIT_BOSS() (-1)
#define RMX_INIT_INHALE() srdInitCopyPart(copy_id, offset)
#define RMX_INIT_AMMO_KIRBY() ftRemixBowserAmmoInitFighter(fp)
#define RMX_INIT_AMMO_BOWSER() ftRemixBowserAmmoInitFighter(fp)
#define RMX_INIT_FIGHTER() SRD_INIT_SHIELD() fp->unk_ft_0x38 = 0.0F
#define RMX_INIT_SIZE() do { if ((u32)fp->player < 4) { srdInitSizePanel(fp); srdInitHatPanel(fp); rmxInitSize(fp->player, desc, scale, &rmxSizeBaseMultiplierTable[fp->player]); } } while (0)
#define RMX_INIT_COLOR() do { if ((u32)fp->player < 4) { srdInitColorPanel(fp); rmxInitEnvColor(fp->player); } } while (0)
#define RMX_INIT_CHARGE() ftRemixKirbyMagicHatClearCharge(player)
#define RMX_INIT_MINIONS() ftRemixDededeInitialScript(fp)
#define RMX_INIT_KIRBY() rmxKirbyHatSelect(fp->player, fp)
#define RMX_INIT_COPY() srdInitKirbyCopy(fp, rmxSelectHat(fp->player, desc), desc->copy_kind)
#define RMX_INIT_LINK() if (fp->fkind != nFTKindLink && fp->fkind != nFTKindNLink) return; ftParamSetModelPartDefaultID(fighter_gobj, 21, -1);
#define RMX_INIT_PORT() ((u32)fp->player < 4 ? &rmxAirDashPlayerPortArray[fp->player] : NULL)
#define RMX_INIT_RESET() if (air_dash) *air_dash = 0
#endif
#if defined(SRD_OVERRIDE_ftManagerMakeFighter) && defined(_FTTYPES_H_)
#include "fighter_registry.h"
#include <gm/gmremixpanel.h>
#include <ft/ftremix/ftremixhooks.h>
#include <ft/ftremix/ftremixpartimage.h>
#include <ft/ftremix/sonic/ftremixsonicclassic.h>
extern void portFixupFTAttributes(void *);
extern void srdBsrInitMadeFighter(GObj *, FTDesc *);
extern void *srd_home_rmxSonicSelectAnimFrame(void);
static inline void srdResetSonicFrame(u8 player)
{
    if (player < 4) ((f32 *)srd_home_rmxSonicSelectAnimFrame())[player] = 0.0F;
}
/* The native fighter registry indexes FTData by kind. Reload through it
 * after a miss instead of comparing 64-bit addresses to the N64 heap limit. */
#include <stddef.h>
#include <string.h>
/* Shade zero is unshaded. The original load of slot -1 reads the adjacent
 * halo_size word, though display ignores those bytes (ftdisplaymain.c).
 * Preserve the initialized bytes without indexing before the C array. */
static inline SYColorRGBA srdMakeShade(const FTAttributes *attr, u32 shade)
{
    SYColorRGBA color = { 0 };

    _Static_assert(sizeof(color) == sizeof(attr->halo_size), "shade word");
    _Static_assert(offsetof(FTAttributes, halo_size) + sizeof(color) == offsetof(FTAttributes, shade_color), "shade layout");
    if (shade == 0)
        memcpy(&color, &attr->halo_size, sizeof(color));
    else if (shade <= ARRAY_COUNT(attr->shade_color))
        color = attr->shade_color[shade - 1];
    return color;
}
#define RMX_MAKE_SHADE() srdMakeShade(attr, fp->shade)
#define RMX_MAKE_HAS_TAUNT() (tm != 0 && tm <= 8)
#define RMX_MAKE_DPAD() gmRemixPanel(DPAD_CONTROL, fp->player)
#define RMX_MAKE_DATA() port_fighter_data(fp->fkind)
#define RMX_MAKE_FRAME() srdResetSonicFrame(desc_player)
#define RMX_MAKE_MODERN() ftRemixSonicSetClassic(desc_player, FALSE)
#define RMX_MAKE_CLASSIC() (ftRemixSonicClassicGetMainFile(fp->data, fp->fkind, desc_player) != *p_file)
#define RMX_MAKE_LOAD() rmxCharSelectLoadCharacterModel(fp->fkind);
#define RMX_MAKE_SLOT() fp->data = port_fighter_data(fp->fkind)
#define RMX_MAKE_FIX_ATTR() portFixupFTAttributes(attr); fp->figatree_heap = desc->figatree_heap
#define RMX_MAKE_PLAYER() fp->player = desc->player; ftRemixInputDelayReset(fp)
#define RMX_MAKE_PREV() u8 prev = fp->player < 4 ? rmxKnockbackScreenTable[fp->player] : sc
#define RMX_MAKE_SCREEN() if (fp->player < 4) rmxKnockbackScreenTable[fp->player] = sc
#define RMX_MAKE_MODEL() gmRemixPanel(MODEL_DISPLAY, fp->player)
#define RMX_MAKE_COSTUME() fp->costume = ftRemixPartImageDebugCostume(fp->player, desc->costume)
#define RMX_MAKE_HANDICAP() rmxHandicapOverrideTable(REMIX_PANEL_HANDICAP, fp->player)
#define RMX_MAKE_BUTTON() gmRemixPanel(TAUNT_BUTTON, fp->player)
#define RMX_MAKE_SHIELD() if (fp->pkind == nFTPlayerKindMan) rmxDpadSetShieldMask(fp)
#define RMX_MAKE_DEFAULT_Z() fp->input.button_mask_z = unused_z
#define RMX_MAKE_TAUNT() fp->pkind == nFTPlayerKindMan && rmxEntrySingleButtonMode[1] == 0
#define RMX_MAKE_INIT() srdBsrInitMadeFighter(fighter_gobj, desc)
#define RMX_MAKE_DL() FTACCESSPART_GET_DL(accesspart)
#define RMX_MAKE_SUBS() FTACCESSPART_GET_MOBJSUBS(accesspart)
#define RMX_MAKE_JOINTS() FTACCESSPART_GET_COSTUME_MATANIM_JOINTS(accesspart)
#endif
#define RMX_ZOOM_LOAD() ftRemixSpecialZoomWallpaperLoad()
#define RMX_ZOOM_RESET() (*(s32 *)rb_expose_addr__gm_gmremixspecialzoom__sFTRemixSpecialZoomType() = 0)
#define RMX_ZOOM_TYPE_DECL() extern s32 rmxZoomType(void)
#define RMX_ZOOM_ACTIVE() rmxZoomType()
/* The two results labels point into players[0]. LP64 widens the fighter pointer. */
#if defined(SRD_OVERRIDE_ftCommonDeadUpdateScore) && defined(_FIGHTER_H_) && defined(_INTERFACE_H_) && defined(_SCENE_H_)
#include <gm/gmremixtwelvecb.h>
#include <gm/gmremixstockmode.h>
#include <sc/sc1pmode/sc1premixallstar.h>
#include <if/ifremixannouncer.h>
extern void *srdBsrTugTeam(void);
extern void *srdBsrTugLastHit(void);
extern void *srdBsrTug1v1(void);
extern GMRemixTwelveCBState *srdBsrScoreState(void);
extern void srdBsrTugFixPlace(FTStruct *);
extern void srdScoreBonusEnd(FTStruct *);
#define srdScoreTeam ((s32 *)srdBsrTugTeam())
#define srdScoreLastHit ((s32 *)srdBsrTugLastHit())
#define srdScore1v1 (*(sb32 *)srdBsrTug1v1())
/* The PC has 48 five-byte records per port. Index the live matches,
 * not the ROM's eight-byte records or the initial current_game image. */
#define srdScoreP1 (srdBsrScoreState() ? &srdBsrScoreState()->players[0] : NULL)
#define srdScoreP2 (srdBsrScoreState() ? &srdBsrScoreState()->players[1] : NULL)
#define srdScoreStatus (srdBsrScoreState()->status)
#define srdScoreStocks (srdBsrScoreState()->stocks_by_portrait)
#endif
#define RMX_KO_CREDIT() ((void)pstride, &bs->players[credit_port])
#define RMX_KO_SETUP() u8 rules; if (gIFCommonPlayerInterface.player_pos_x == NULL) return
#define RMX_KO_TUG() rmxStockPrevTable(koer_fp->player, bsc)
#define RMX_KO_ANNOUNCE() rmxPokemonKoSounds(this_fp)
#define RMX_KO_STOCK() rmxStockPrevTable(player, new_stock)
#define RMX_KO_TWELVE() rmxTwelveCbFlag()
#define RMX_KO_PLAYER() GMRemixTwelveCBPlayer *m = player ? rmxTwelveCbP2Match : rmxTwelveCbP1Match; if (player >= GMREMIX_TWELVECB_PLAYERS || !m || m->stocks_remaining <= 0) return new_stock
#define RMX_KO_POOL() m->stocks_remaining
#define RMX_KO_GAME_PTR() GMRemixTwelveCBMatch *game
#define RMX_KO_END_PTR() GMRemixTwelveCBPlayer *es
#define RMX_KO_INDEX() goff = srdBsrScoreState()->current_game; if (goff >= GMREMIX_TWELVECB_GAMES) return new_stock
#define RMX_KO_MATCH() game = &m->matches[goff]
#define RMX_KO_END() es->matches[goff].stocks_end
#define RMX_KO_PORTRAIT() if (game->portrait < GMREMIX_TWELVECB_PORTRAITS) rmxTwelveCbStocksByPortrait[game->portrait] = new_stock
#define RMX_KO_ALLSTAR() rmxSpModeFlag()
#define RMX_KO_PERCENT() rmxAllstarPercent()
#define RMX_KO_BONUS() srdScoreBonusEnd(this_fp)
#ifdef SRD_OVERRIDE_ftCommonDeadCheckInterruptCommon
/* Test the numeric high word, including negative zero, on either host order. */
static inline unsigned srdBlastSign(float value)
{
    union { float f; unsigned bits; } word;
    word.f = value;
    return (word.bits >> 16) & 0x8000u;
}
#endif
#define RMX_BLAST_CLEAR() RMX_BW(u8, fp, 0x18D, RMX_BR(u8, fp, 0x18D) & 7)
#define RMX_BLAST_SIGN(f) srdBlastSign(f)
#if defined(SRD_OVERRIDE_ftMainSearchHitFighter) && defined(_FIGHTER_H_)
static inline u32 srdDirectSizeBits(f32 value)
{
    union { f32 f; u32 bits; } word;
    word.f = value;
    return word.bits;
}
/* The ROM starts at the last checked attack + 0x294, not fighter + 0x294.
 * Four possible starting slots times four probes give seven distinct words:
 * FTStruct + 1320 + (slot + probe) * 196. Only zero vs nonzero is observed.
 * Keep the hitbox passed to the collision test separate from this scan. */
static inline sb32 srdDirectScanWord(const FTStruct *fp, s32 index)
{
    switch (index)
    {
    case 0: return srdDirectSizeBits(fp->attack_colls[3].pos_curr.y) != 0;
    case 1: return fp->damage_colls[1].joint_id != 0;
    case 2: return srdDirectSizeBits(fp->damage_colls[5].offset.y) != 0;
    case 3: return fp->damage_colls[10].hitstatus != 0;
    case 4: return fp->proc_catch != NULL;
    case 5: return fp->joints[5] != NULL;
    case 6: /* FTTexturePartStatus[1] and two padding bytes */
        return fp->texturepart_status[1].texture_id_base != 0 || fp->texturepart_status[1].texture_id_curr != 0;
    default: return FALSE;
    }
}
#endif
#define RMX_PARRY_START() volatile s32 scan_start = (s32)(last_s1 - other_fp->attack_colls)
#define RMX_PARRY_SCAN() s32 scan = scan_start
#define RMX_PARRY_END() s32 scan_end = scan + 3
#define RMX_PARRY_WORD() srdDirectScanWord(other_fp, scan)
#define RMX_PARRY_BITS() srdDirectSizeBits(last_s1->size)
#define RMX_PARRY_NEXT() ++scan
#if defined(SRD_OVERRIDE_efManagerShieldProcDisplay) && defined(_FIGHTER_H_) && defined(_SCENE_H_)
#include <gm/gmremixpanel.h>
#include <ft/ftremix/sonic/ftremixsonicclassic.h>
#include "remix/remix_ram_image.h"
#include "remix/remix_roster_data.h"
#include "remix/remix_symbols.h"
/* The host flashes the vanilla grey on shield damage, uses the fighter's
 * actual port for color, and falls back to vanilla on missing rows. */
static inline u32 srdShieldState(const FTStruct *fp)
{
    u32 option = gmRemixPanelGet(REMIX_PANEL_SHIELD, fp->player);
    if (option == 0 && (fp->team > 3 || fp->player >= GMCOMMON_PLAYERS_MAX)) return 0x10;
    return option <= 0x11 ? option : 0x10;
}
/* Keep the row address as a token. The existing costume helper also adds
 * the classic offset, which the donor already applies before the byte read. */
static inline u32 srdShieldRow(s32 kind)
{
    u32 row;
    if (kind < REMIX_ID_MARIO || kind > REMIX_ID_NCRASH) return 0;
    row = remix_ram_image_read_word(REMIX_SYM_Character__costume_shield_color__table + 4u * kind);
    return remix_ram_image_resolve(row) ? row : 0;
}
#endif
#define RMX_SHIELD_VANILLA() (ep->fighter_gobj == NULL || ep->effect_vars.shield.is_damage_shield)
#define RMX_SHIELD_RED() (u32)dEFManagerShieldColors[id].env.r << 24
#define RMX_SHIELD_PORT() s32 port = fp->player
#define RMX_SHIELD_STATE() srdShieldState(fp)
#define RMX_SHIELD_TEAM() (gSCManagerSceneData.scene_curr == nSCKindVSBattle && gSCManagerBattleState->is_team_battle)
#define RMX_SHIELD_CPU() fp->pkind == nFTPlayerKindCom
#define RMX_SHIELD_ROW() u32 arr = srdShieldRow(fp->fkind)
#define RMX_SHIELD_CLASSIC() rmxSonicClassic(port)
#define RMX_SHIELD_SLOT() state = arr ? remix_ram_image_read_byte(arr + costume) : 0x10
#define RMX_SHIELD_CUSTOM() color = state < 16 ? rmxShieldTableCustom[state] : env
#if defined(SRD_OVERRIDE_func_ovl2_801017E8) && defined(_EFFECT_H_) && defined(_FIGHTER_H_)
/* BSR splits the Pikachu timer and the Dragon King follow effect. Only
 * the Dragon King descriptor stores an FTStruct in the fighter slot.
 * Both paths play and retire the effect. Only the attached ball scales. */
extern FTStruct *srdBsrDragonBallOwner(EFStruct *);
extern void srdBsrDragonBallScale(FTStruct *, GObj *);
#endif
#define RMX_DKB_OWNER() srdBsrDragonBallOwner(ep)
#define RMX_DKB_POSITION() Vec3f pos; if (!fp) goto srd_play_ball
#define RMX_DKB_PLAY() srd_play_ball: gcPlayAnimAll(effect_gobj); if (fp) srdBsrDragonBallScale(fp, effect_gobj)
#define RMX_DKB_FREE() if (fp) RMX_FWM_GOBJ(unused, fp, 0x0B20) = NULL
#define RMX_DKB_UNHOOK() if (fp) fp->proc_damage = NULL
/* Fireball.asm bounce_effect_ leaves a1 and a2 unset: both still hold the bounce factor, a float. As a direction it is
 * never 1, so the original never turns the dust around, and as an index it is never 2.0F. */
#define RMX_BOUNCE_DUST() efManagerDustLightMakeEffect(&DObjGetStruct(weapon_gobj)->translate.vec.f, 0, 1.0F)
#define RMX_BOUNCE_MASK() wp->coll_data.mask_curr
/* BSR checks immunity on the victim for every native hurtbox. Keep jfp on the
 * victim and advance the index even on immune, without the ROM's shifted FTStruct. */
#define RMX_GRAB_MORE() j < ARRAY_COUNT(other_fp->damage_colls)
#define RMX_GRAB_NEXT() ++j
#define RMX_GRAB_BOX() &jfp->damage_colls[j]
#define RMX_GRAB_COUNT() ((void)0)
#if defined(SRD_OVERRIDE_ftParamMakeEffect) && defined(_FIGHTER_H_)
#include <lb/lbremixgfx.h>
#include <gm/gmremixaccessibility.h>
#include <ft/ftremix/ftremixhooks.h>
/* Native scripts expose base effect IDs instead of jump addresses. Prepare before
 * sampling scatter so an unavailable script consumes no random numbers. The
 * blue ground wave uses index 0x20 directly and installs no script override. */
#define RMX_GFX_BEGIN() do { \
    gmRemixAccessibilityParamEffectBegin(fp); \
    if (effect_id != LBREMIXGFX_GROUND_EFFECT_ID && lbRemixGfxIsNewEffect(effect_id)) { \
        base_effect_id = lbRemixGfxPrepareEffect(effect_id); \
        if (base_effect_id < 0) { gmRemixAccessibilityParamEffectEnd(); return NULL; } \
    } \
} while (0)
#define RMX_GFX_LOCAL() s32 arm, base_effect_id = nEFKindImpactWave
#define RMX_GFX_FINISH() do { \
    if (effect_id != LBREMIXGFX_GROUND_EFFECT_ID && lbRemixGfxIsNewEffect(effect_id)) lbRemixGfxClearOverride(); \
    gmRemixAccessibilityParamEffectEnd(); \
} while (0)
#define RMX_GFX_JOINT() do { \
    if (joint_id >= 0 && joint_id < (s32)ARRAY_COUNT(fp->joints) && fp->joints[joint_id] != NULL) \
        gmCollisionGetFighterPartsWorldPosition(fp->joints[joint_id], &pos); \
} while (0)
#define RMX_GFX_OWNER() ftRemixSizeAttachGroundGfx(effect, fighter_gobj)
#define RMX_GFX_FLAME() efManagerFlameRandgcMakeEffect(&pos)
#define RMX_GFX_THUNDER() efManagerThunderAmpMakeEffect(&pos, fighter_gobj)
#define RMX_GFX_EARLY() do { gmRemixAccessibilityParamEffectEnd(); return effect; } while (0)
#define RMX_GFX_DISPATCH() arm = base_effect_id
#define RMX_GFX_GROUND() nEFKindImpactWave
#define RMX_GFX_RESET() effect_id = nEFKindImpactWave
#define RMX_GFX_ID_FLAMELR() nEFKindFlameLR
#define RMX_GFX_ID_DUSTLIGHTRAPID() nEFKindDustLightRapid
#define RMX_GFX_ID_DUSTHEAVYDOUBLE() nEFKindDustHeavyDouble
#define RMX_GFX_ID_DUSTEXPANDSMALL() nEFKindDustExpandSmall
#define RMX_GFX_ID_DUSTDASHSMALL() nEFKindDustDashSmall
#define RMX_GFX_ID_SPARKLEWHITE() nEFKindSparkleWhite
#define RMX_GFX_ID_SPARKLEWHITESCALE() nEFKindSparkleWhiteScale
#define RMX_GFX_ID_PSIONIC() nEFKindPsionic
#define RMX_GFX_ID_HEALSPARKLES() nEFKindHealSparkles
#define RMX_GFX_ID_MUSICNOTE() nEFKindMusicNote
#define RMX_GFX_ID_EGGBREAK() nEFKindEggBreak
#endif
#if defined(SRD_OVERRIDE_mpCollisionInitGroundData) && defined(_MAP_H_)
#include <gr/ground.h>
#include <gr/grremix/grremixrandommusic.h>
#include <gm/gmremixbgm.h>
extern GRFileInfo srdBsrStageFile(void);
extern void srdBsrStageAlternate(s32 *, s32 *, u32 *, s32 *);
extern void srdBsrStageFixObjects(MPGeometryData *);
extern void srdBsrStageFixLines(void);
extern void mpCollisionFixGroundDataLayout(MPGroundData *);
/* The port relocates MPGroundData before the song is picked. Use the
 * resolved field and let the native stage picker own its per-match state. */
#define RMX_STAGE_LOCAL() void *file_base; GRFileInfo ground_info = srdBsrStageFile(); \
    s32 random_disabled = 0, salty = FALSE, applies = FALSE; u32 default_track = 0
#define RMX_STAGE_FILE() ground_info
#define RMX_STAGE_DEMO() gSCManagerSceneData.scene_curr == nSCKindAutoDemo
#define RMX_STAGE_TRACK() gMPCollisionGroundData->bgm_id
#define RMX_STAGE_DISABLED() random_disabled
#define RMX_STAGE_ALTERNATE() do { \
    srdBsrStageAlternate(&salty, &applies, &default_track, &random_disabled); \
} while (0)
#define RMX_STAGE_RANDOM() gMPCollisionGroundData->bgm_id = grRemixRandomMusicPick(gMPCollisionGroundData->bgm_id, salty)
#define RMX_STAGE_GEOMETRY() if (applies) gmRemixBgmSetStageTracks(gSCManagerBattleState->gkind, default_track, gMPCollisionGroundData->bgm_id); \
    gMPCollisionGeometry = (MPGeometryData *)PORT_RESOLVE(gMPCollisionGroundData->map_geometry)
#define RMX_STAGE_ERROR() "not found cll data!\n"
#define RMX_STAGE_VERTICES() (MPVertexPosContainer *)PORT_RESOLVE(gdata->vertex_data)
#define RMX_STAGE_IDS() (MPVertexArray *)PORT_RESOLVE(gdata->vertex_id)
#define RMX_STAGE_LINKS() (MPVertexLinks *)PORT_RESOLVE(gdata->vertex_links)
#define RMX_STAGE_OBJECTS() (MPMapObjContainer *)PORT_RESOLVE(gdata->mapobjs)
#define RMX_STAGE_COUNT() srdBsrStageFixObjects(gdata); \
    gMPCollisionLinesNum = mpCollisionAllocLinesGetCountTotal(); \
    srdBsrStageFixLines()
#define RMX_STAGE_DOBJ() (DObjDesc *)PORT_RESOLVE(gMPCollisionGroundData->gr_desc[1].dobjdesc)
#define RMX_STAGE_LIGHT() gMPCollisionLightAngleY = gMPCollisionGroundData->light_angle.y; \
    mpCollisionFixGroundDataLayout(gMPCollisionGroundData)
#endif
#if defined(SRD_OVERRIDE_syAudioPlayBGM) && defined(_SYAUDIO_H_)
#include <gm/gmremixtoggle.h>
#include <gm/gmremixbgmlog.h>
extern s32 srdBsrResolveBGM(s32, u32 *);
extern void *srd_home_rmxBgmSafeID(void);
/* The FD-only timer has no PC consumer. Keep the normal port's toggle,
 * per-player safe song and shuffle order, with no additional state. */
#define RMX_AUDIO_STAMP() ((void)dSYTaskmanUpdateCount)
#define RMX_AUDIO_ENABLED() gmRemixToggle(play_music)
#define RMX_AUDIO_OFF() (syAudioStopBGMAll(), -1)
#define RMX_AUDIO_VALID() (srdBsrResolveBGM(sngplayer, &bgm) == 0 && bgm < sSYAudioSeqFile->seqCount)
#define RMX_AUDIO_SAFE() ((s32 *)srd_home_rmxBgmSafeID())[sngplayer]
#define RMX_AUDIO_PLAYED() gmRemixBgmLogPlay(sngplayer, bgm); return bgm
#endif
#define RMX_SCREEN_FLASH_ALLOWED(test) ((gSCManagerBackupData.is_allow_screenflash != FALSE) && (test))
#define RMX_PLAYER_STRIDE() sizeof(SCPlayerData)
#define RMX_PLAYER_TIE(base, off) (*(s32 *)((base) + (off)))
/* rmxToggleDragonKingHud is the toggle value word here (pc/bind/homes.csv), the
 * scalar the other twins read. The N64 donor indexes word [1] of the node. */
#define RMX_DK_HUD_DECL() extern u32 rmxToggleDragonKingHud
#define RMX_DK_HUD_VALUE() rmxToggleDragonKingHud
/* gmRemixTimedStockScore falls back to the match setting for an unset port. */
#ifdef _SCENE_H_
static inline u8 srdInitialStock(s32 initial)
{
    return (initial < 0) ? gSCManagerTransferBattleState.stocks : (u8)initial;
}
#define RMX_INITIAL_STOCK(port) srdInitialStock(rmxInitialStockCountTable(port))
#endif

#if (defined(SRD_OVERRIDE_rmxWarioBodySlamInvincible) || defined(SRD_OVERRIDE_rmxCommandSwitchDirection)) && defined(_FTDEF_H_)
#include <ft/fttypes.h>
#endif
#if defined(SRD_OVERRIDE_rmxDSamusNSPApplyChargeLevel) && defined(_REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_)
#include <wp/wptypes.h>
#endif
#if defined(SRD_OVERRIDE_rmxPeppyNSPCreateOrangeBlastGfx) && defined(_REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_)
#include <lb/lbtypes.h>
#endif

#if defined(_REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_) && \
    (defined(SRD_OVERRIDE_ifRemixComboMeterSetup) || defined(SRD_OVERRIDE_ifRemixComboRun))
#include "rmx_combo.h"
#endif

/* Some verified modules hold struct pointers as u8 * or void *. Restore the
 * record type before using a layout path, including in RMX_AT and RMX_AM. */
#define RMX_CAST(T, b) ((T *)(b))
#define RMX_BYTES(b, off, T, path) ((u8 *)&((T *)(b))->path)
#define RMX_BYTE(b, off, T, path) (((T *)(b))->path)
/* Declare the void * provider with its actual ABI. These unsized arrays
 * always decay to pointers at their use sites. */
#define RMX_HOME_DECL(T, L) extern void *srd_home_##L(void)
#define RMX_HOME_PTR(T, L) ((T *)srd_home_##L())

/* Flashbang.asm uses the middle of the attack record for private words.
 * Keep BSR's padded overlay and the native pointers in itremixflashbang.c. */
struct GObj;
struct MPCollData;
void *srdBsrFlashbangVar(struct ITStruct *, unsigned int);
void srdBsrFlashbangActivate(struct FTStruct *, struct ITStruct *);
void srdBsrFlashbangClear(struct FTStruct *);
void srdBsrFlashbangInstallDead(struct ITStruct *);
void srdBsrFlashbangSetExplosion(struct GObj *);
extern void srdBsrFlashbangSetResting(struct GObj *);
extern void srdBsrFlashbangExplode(struct GObj *);
void srdBsrFlashbangSetAir(struct GObj *);
#if defined(SSB64_TYPES_H) || defined(_ITEM_H_)
extern sb32 srdBsrFlashbangDetectCollision(struct MPCollData *, struct GObj *, u32);
void srdBsrFlashbangPlay(u32 *);
#endif
#define RMX_FLASH_VAR(b, off) ((u8 *)srdBsrFlashbangVar((ITStruct *)(b), off))
/* Both signs of zero retain the previous direction in the host. */
#define RMX_FLASH_MOVING(b) (((ITStruct *)(b))->physics.vel_air.x != 0.0F)
#define RMX_FLASH_WORD(name, b, off) name(RMX_FLASH_VAR(b, off), 0)
#define RMX_FLASH_REHIT(b) (((ITStruct *)(b))->attack_coll.can_rehit_shield = TRUE)
#define RMX_FLASH_DAMAGE_ALL(b) (((ITStruct *)(b))->is_damage_all = TRUE)
#define RMX_FLASH_LANDED(b) ((b)->times_landed = 0)
#define RMX_FLASH_EVENT(b) (((ITStruct *)(b))->event_id = 0)
/* The active word is only a flag. A native pointer there overwrites Peppy's ammo. */
#define RMX_FLASH_ACTIVE(fp, ip) srdBsrFlashbangActivate((FTStruct *)(fp), (ITStruct *)(ip))
#define RMX_FLASH_CLEAR(fp) srdBsrFlashbangClear((FTStruct *)(fp))
#define RMX_FLASH_DEAD(b) srdBsrFlashbangInstallDead((ITStruct *)(b))
#define RMX_FLASH_VICTIM(b, off) (((ITStruct *)(b))->attack_coll.attack_records[((off) - 0x224) / 8].victim_gobj = NULL)
/* Stale a1 in the original points at the state table, never nMPKineticsAir. */
#define RMX_FLASH_GA() nMPKineticsGround
#define RMX_FLASH_NO_FLOOR(g) itMapCheckLRWallProcNoFloor(g, srdBsrFlashbangSetAir)
#define RMX_FLASH_PAD() ((void)sizeof(stack_pad))
int srdBsrFlashbangGuard(void);
#define RMX_FLASH_GUARD() srdBsrFlashbangGuard()
#define RMX_FLASH_PLAY() srdBsrFlashbangPlay(srd_home_flashbang_flash_array_())
#define RMX_FLASH_COS(x) __cosf(x)
#define RMX_FLASH_SIN(x) __sinf(x)
#define RMX_FLASH_SMOKE(pos) efManagerFlameRandgcMakeEffect(pos)

/* Arwing's caller retains the ejection tail. The entry wave owns no EFStruct
 * and must stop before reading its DObj on the tick that ejects it. */
#define RMX_ARWING_ANIM(g) gcPlayAnimAll(g)
#define RMX_ARWING_OWNER(g) ftGetStruct(efGetStruct(g)->fighter_gobj)
int srdBsrSizeEntryAnimate(struct GObj *);
#define RMX_ENTRY_ANIM(g) do { if (!srdBsrSizeEntryAnimate(g)) return; } while (0)
#define RMX_DOBJ_ENTRY_OWNER(g) ((u8 *)DObjGetStruct(g)->user_data.p)
#define RMX_CAMERA_PORT(fp) ((fp)->player)
#define RMX_WALL_ARGS() GObj *, GObj *

/* Prototypes IDO never needed (implicit declarations in verified sources). */
/* rmxCrashDSPCollision.c and rmxCrashDSPWaitMain.c define a file-scope
 * static void rmxCrashDSPEndInitial wrapper calling ftRemixCrashDSPEndInitial.
 * Always undefine overrides.h's macro here so those wrappers stay file-local;
 * rmxCrashDSPEndInitial.c and rmxCrashDSPTurnMain.c re-map it under #ifdef PORT. */
#ifdef rmxCrashDSPEndInitial
#undef rmxCrashDSPEndInitial
#endif

/* When rmxPokemonAnnouncerToggleAnnouncer is selected (SRD_OVERRIDE_srdAnnouncerSilent),
 * homes.h omits its srd_fn_* alias; map callers to the twin's srdAnnouncerSilent symbol. */
#if defined(SRD_OVERRIDE_srdAnnouncerSilent) && !defined(rmxPokemonAnnouncerToggleAnnouncer)
#define rmxPokemonAnnouncerToggleAnnouncer srdAnnouncerSilent
#endif

#include "rmx_pc_decls.h"

/* Only the M6 Giga air map defines this private copy before including rmx.h.
 * When T9 also owns the landing, substitute its callback only for the cancel.
 * The map's frame/B test still selects ordinary wait-or-landing unchanged. */
#if defined(rmxGBowserNSPAirToGroundFlameCancel) && defined(SRD_OVERRIDE_ftRemixBowserGBowserNSPAirToGround)
extern SrdGObjProc ftRemixBowserGBowserNSPAirToGround;
#define mpCommonProcFighterLanding(g, proc) \
    mpCommonProcFighterLanding((g), (proc) == rmxGBowserNSPAirToGroundFlameCancel ? ftRemixBowserGBowserNSPAirToGround : (proc))
#endif

/* The collision twin supplies its own cliff callback. When both twins
 * are selected, replace the whole callback, including grounding. */
#ifdef SRD_OVERRIDE_ftRemixLankyDSPAirToGround
extern SrdGObjProc srd_twin_ftRemixLankyDSPAirToGround;
#define RMX_LANKY_CLIFF(g, callback) mpCommonProcFighterCliff(g, srd_twin_ftRemixLankyDSPAirToGround)
#else
#define RMX_LANKY_CLIFF(g, callback) mpCommonProcFighterCliff(g, callback)
#endif

/* The M6 parents inline air control and carry their own landing callback.
 * t9-goemonnsp sets the unit marker on just these two sources (including
 * mutants). Leave other callers and parent-only builds untouched. */
#if defined(SRD_UNIT_rmxGoemonNSPAirPhysics) && defined(SRD_OVERRIDE_rmxGoemonNSPAirControl)
extern void rmxGoemonNSPAirControl(FTStruct *, FTAttributes *);
#define ftPhysicsClampAirVelXStickRange(fp, min, accel, limit) rmxGoemonNSPAirControl((fp), (fp)->attr)
#endif
#if defined(SRD_UNIT_rmxGoemonNSPAirCollision) && defined(SRD_OVERRIDE_rmxGoemonNSPAirToGround)
extern void ftRemixGoemonNSPAirToGround(GObj *);
#define mpCommonProcFighterLanding(gobj, callback) mpCommonProcFighterLanding((gobj), ftRemixGoemonNSPAirToGround)
#endif

/* The M6 Banjo collision units declare and define their own transitions,
 * then pass each bare name to mpCommon. With a T9 transition selected, keep
 * the embedded definitions private to M6's namespace. A function-like macro
 * only renames the declarators, leaving the bare callback bound to T9. */
#ifndef SRD_BANJO_TRANSITION_UNIT
#ifdef SRD_OVERRIDE_ftRemixBanjoNSPAirBeginTransition
extern SrdGObjProc ftRemixBanjoNSPAirBeginTransition;
#define ftRemixBanjoNSPAirBeginTransition(g) srd_pull_BanjoNSPAirBeginTransition(g)
#endif
#ifdef SRD_OVERRIDE_ftRemixBanjoNSPGroundBeginTransition
extern SrdGObjProc ftRemixBanjoNSPGroundBeginTransition;
#define ftRemixBanjoNSPGroundBeginTransition(g) srd_pull_BanjoNSPGroundBeginTransition(g)
#endif
#ifdef SRD_OVERRIDE_ftRemixBanjoNSPGroundShootForwardTransition
extern SrdGObjProc ftRemixBanjoNSPGroundShootForwardTransition;
#define ftRemixBanjoNSPGroundShootForwardTransition(g) srd_pull_BanjoNSPGroundShootForwardTransition(g)
#endif
#ifdef SRD_OVERRIDE_ftRemixBanjoNSPGroundShootBackwardTransition
extern SrdGObjProc ftRemixBanjoNSPGroundShootBackwardTransition;
#define ftRemixBanjoNSPGroundShootBackwardTransition(g) srd_pull_BanjoNSPGroundShootBackwardTransition(g)
#endif
#endif

/* MSVC ignores the decomp's #pragma weak sinf/cosf aliases: route bare calls to libultra's own routines (v2.1). */
#define sinf __sinf
#define cosf __cosf

/* wpPikachuThunderJoltGroundMakeWeapon is the only twin that makes this effect. On the N64 the effect routine reads the
 * jolt's kind from the caller's s0 (PikaShared.get_thunder_jolt_anim_struct_); here the adapter gets the weapon. */
#define efManagerPikachuThunderJoltMakeEffect(pos, rotate) do { \
    extern GObj *srdAdaptPikaJoltGroundEffect(GObj *, WPStruct *); \
    srdAdaptPikaJoltGroundEffect(new_gobj, prev_wp); \
} while (0)
/* Link spin setup. The native helpers install the shared Size display wrappers. */
#define RMX_LINK_SPIN_EFFECT() do { \
    extern void srdLinkInstallSpinEffect(FTStruct *, GObj *); \
    srdLinkInstallSpinEffect(fp, effect_gobj); \
} while (0)
#define RMX_LINK_SPIN_WEAPON() do { \
    extern void srdLinkInstallSpinWeapon(FTStruct *, GObj *); \
    srdLinkInstallSpinWeapon(fp, fp->status_vars.link.specialhi.spin_attack_gobj); \
} while (0)

/* FootStool.num_jumps_no_reset: jumps reset unless proc_map is BSR's static footstool map callback
 * (accessor from pc/patches/decomp/zz-srd-footstool-jumps.patch). */
extern void *srdBsrFootStoolAirCollision(void);
#define RMX_FOOTSTOOL_RESETS_JUMPS(fp) ((void *)((FTStruct *)(fp))->proc_map != srdBsrFootStoolAirCollision())

#endif
