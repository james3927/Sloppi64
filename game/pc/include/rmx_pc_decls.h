/* PC-only prototypes for decomp functions that verified sources call with no declaration in scope.
 * IDO 7.1 accepts an implicit declaration, so the N64 object needs none; BSR's clang build makes it an error
 * (-Werror=implicit-function-declaration) and BSR's own files declare these with a local extern. The prototypes
 * below are BSR's own (decomp/src, `extern` lines), so the PC call matches the BSR definition.
 * Included from rmx_pc.h only: never seen by IDO, so check_twins.py object identity is unaffected. */
#ifndef SRD_RMX_PC_DECLS_H
#define SRD_RMX_PC_DECLS_H

/* Standalone twins need the same label aliases as the BSR build before
 * declaring any of the callback providers below. */
#if defined(SRD_TWINS_RMX_H) && !defined(SRD_PC_BIND_HOMES_H)
#include "../bind/homes.h"
#endif

/* A seam can build without any fighter header in scope. Keep the tags at
 * file scope so all these declarations use the same incomplete types. */
struct GObj;
/* Render callbacks used by the Kirby descent and Samus blast bindings.
 * Match sys/objdisplay.h and lb/lbcommon.h in standalone translation units. */
extern void gcDrawDObjTreeDLLinksForGObj(struct GObj *);
extern void lbCommonDObjScaleXProcDisplay(struct GObj *);
struct Vec3f;
struct FTStruct;
struct EFDesc;
struct SCBattleState;
struct ITDesc;
struct ITStruct;
struct DObj;
struct XObj;

/* Native targets for the Turnip constructor's N64 calls. */
extern struct GObj *itManagerMakeItem(struct GObj *, struct ITDesc *, struct Vec3f *, struct Vec3f *, u32);
extern void itMainClearOwnerStats(struct GObj *);
extern struct XObj *gcAddXObjForDObjFixed(struct DObj *, u8, u8);
extern s32 syUtilsRandIntRange(s32);
extern struct GObj *ifCommonItemArrowMakeInterface(struct ITStruct *);
extern struct GObj *ftRemixCrashDSPCreateDigGfx(struct GObj *);
extern struct EFDesc dEFManagerPikachuUnkEffectDesc;

/* Native RMX_VS targets used by the archive-backed callee twins. */
extern struct SCBattleState *gSCManagerBattleState;
extern void itRemixWaddleDeeThrowInitial(struct GObj *, struct GObj *);

extern s32 syAudioPlayBGM(s32 sngplayer, u32 bgm);  /* sys/audio.h */
#ifdef _IFTYPES_H_
/* ifcommon.c, addressed by RMX_VS in the damage break animation. */
extern IFPlayerDamage sIFCommonPlayerDamageInterface[GMCOMMON_PLAYERS_MAX];
#endif
/* T9-7. The pad array and rectangle pool retain their host types.
 * The twins only need their byte addresses, not copies of either object. */
extern void *srdBsrJoypadDevices(void);
extern void *srdBsrRectangleWords(struct GObj *gobj);

#if defined(SRD_OVERRIDE_rmxRenderLoadFile) && defined(_REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_)
/* The pending cache slot supplies Render.load_file_.temp_file_ID.
 * RMX_XN selects the two one-file adapters in ifremixsprite.c. */
extern u32 *srdBsrRenderTempFileID(void);
#define rmxRenderTempFileID srdBsrRenderTempFileID()
extern size_t srd_xn_lbRelocGetAllocSize(u32 *ids, u32 count);
extern void srd_xn_lbRelocLoadFilesExtern(u32 *ids, u32 count, void **files, void *heap);
#endif

extern void *func_800269C0_275C0(u16);        /* sys/audio.c:298; play sound effect (nSYAudioFGM*) */
extern void *func_80026A10_27610(u16);        /* BSR decomp extern */
extern void func_80026738_27338(void *arg0);  /* BSR decomp extern */
extern void func_80026070_26C70(u8);          /* BSR decomp extern */
extern void func_800267F4_273F4(void *arg0);  /* BSR decomp extern */
extern struct GObj *srdBsrMewtwoAttach(struct GObj *fighter_gobj, struct Vec3f *pos, int charge_level);
extern struct GObj *itNessPKFireMakeItem(struct GObj *weapon_gobj, struct Vec3f *pos, struct Vec3f *vel);  /* it/itfighter/itnesspkfire.h */

extern void *srd_home_rmxDragonKingWidths(void);
extern void ftRemixYoungLinkBombchuEndFgm(struct GObj *);
extern void *srd_home_rmxCrashSpinColors(void);
extern void *srd_home_rmxKirbySpinColors(void);
extern void *srd_home_rmxDededeNSPWalkSpeed(void);
/* ComboMeter calls through literal N64 addresses. The typed PC targets
 * are aliases in homes.h and use the same calling convention. */
extern void rmxComboAnnounce(void);
extern void *rmxComboFighter(u32 port);
typedef void SrdComboFgm(s32);
extern SrdComboFgm rmxFGMPlay;

/* RMX_FWA and RMX_FWMA address the first byte of the exported player tables. */
typedef void *SrdPlayerTable(void);
extern SrdPlayerTable srdBsrBanjoUSPButtonPressBuffer;
extern SrdPlayerTable srdBsrBanjoUSPIsGrounded;
extern SrdPlayerTable srdBsrDededeDSPMinion;
extern SrdPlayerTable srdBsrMewtwoUSPMoveAngle;
extern SrdPlayerTable srdBsrMewtwoUSPMoveTics;
extern SrdPlayerTable srdBsrSheikUSPMoveAngle;
extern SrdPlayerTable srdBsrSheikUSPMoveTics;
extern SrdPlayerTable srdBsrSonicNSPTarget;
extern SrdPlayerTable srdBsrSonicUSPGrounded;
extern SrdPlayerTable srdBsrSonicUSPMovement;
extern SrdPlayerTable srdBsrSonicUSPSpringGObjs;

/* BowserNSP's Fire Flower initializer, live ITDesc file slot and M6 announcer. */
extern void *srd_home_rmxBowserNSPFlameOrigin(void);
extern void *srd_home_rmxBowserNSPFlameFile(void);
/* Standalone users of rmx.h load the home aliases after these declarations. */
#ifndef rmxBowserNSPAnnounce
extern void srdRmxPokeFlamethrower(void);
#endif
extern void rmxBowserNSPAnnounce(void);

/* RMX_CF and RMX_VS use the provider's actual C symbol. Use function
 * typedefs for prototypes already repeated by twins so the generators
 * leave those matching declarations alone (RMX_XN and make_callee.port_lines). */
typedef void SrdGObjProc(struct GObj *);
typedef void SrdFighterProc(struct FTStruct *);
extern SrdGObjProc ftCommonCatchCaptureSetStatusRelease;
extern SrdGObjProc ftCommonThrownKirbyStarSetStatus;
extern void ftParamSetThrowParams(struct FTStruct *, struct GObj *);
extern struct GObj *itStarRodWeaponStarMakeWeapon(struct GObj *, struct Vec3f *, u8);
extern SrdGObjProc itRemixConkerGrenadeExplosionAttackEvent;
extern void srdBsrLankySetAir(void *);
extern void srdBsrLankyClamp(void *);
extern SrdGObjProc ftKirbyCopySamusSpecialAirNEndSetStatus;
extern SrdGObjProc ftKirbySpecialNGotoSetCatchParams;
extern SrdGObjProc ftMainPlayAnimEventsAll;
extern SrdGObjProc ftSamusSpecialAirNEndSetStatus;
extern SrdGObjProc mpCommonProcFighterOnCliffEdge;
extern SrdGObjProc mpCommonProcFighterWaitOrLanding;
extern SrdFighterProc ftKirbyCopySamusSpecialNInitStatusVars;
extern SrdFighterProc ftPhysicsClampAirVelXMax;
extern SrdFighterProc ftSamusSpecialNStartInitStatusVars;
extern void ftSamusSpecialNGetChargeShotPosition(struct FTStruct *, struct Vec3f *);
extern SrdFighterProc mpCommonSetFighterAir;

extern SrdGObjProc ftCaptainSpecialHiProcStatus;
extern SrdGObjProc ftKirbyCopySamusSpecialNProcDamage;
extern SrdGObjProc ftSamusSpecialNProcDamage;
extern SrdGObjProc ftRemixBanjoUSPCheckRecoil;
extern SrdGObjProc ftRemixBowserNSPIdleTransition;
extern void ftRemixBowserNSPPart2(struct GObj *, int);
extern SrdGObjProc ftRemixCrashNSPShieldHit;
extern SrdGObjProc ftRemixDededeDSPOnHit;
extern SrdGObjProc ftRemixDragonKingNSPDestroyBall;
extern SrdGObjProc itRemixWaddleDeeMinionFree;
extern SrdGObjProc itRemixWaddleDeeRemoveMinionCheck;
extern void srd_twin_itRemixGordoThrowInitial(struct GObj *, struct GObj *);
extern SrdGObjProc ftRemixGoemonDSPAirPullInitial;
extern SrdGObjProc ftRemixGoemonDSPGroundPullInitial;
extern SrdGObjProc ftRemixGoemonNSPAirWaitInitial;
extern SrdGObjProc ftRemixMarinaSpecialNAirThrowMovePhysics;
extern SrdGObjProc ftRemixMarthNSPAir2Initial;
extern SrdGObjProc ftRemixMarthNSPAir3Initial;
extern SrdGObjProc ftRemixMarthNSPGround2Initial;
extern SrdGObjProc ftRemixMarthNSPGround3Initial;
extern SrdGObjProc ftRemixMewtwoDSPGroundTransition;
extern SrdGObjProc ftRemixPeachNSPEndAirPhysics;
extern SrdGObjProc ftRemixPianoDSPAirAbsorbInitialSetStatus;
extern SrdGObjProc ftRemixPianoDSPGroundAbsorbInitialSetStatus;
extern SrdGObjProc ftRemixPianoDSPCmdThrowAirInitialSetStatus;
extern SrdGObjProc ftRemixPianoDSPCmdThrowGroundInitialSetStatus;
struct FTSpecialColl;
extern struct FTSpecialColl sFTRemixPianoDSPAbsorbColl;
extern SrdGObjProc ftRemixSheikNSPGroundBeginTransition;
extern SrdGObjProc ftRemixSheikNSPGroundChargeTransition;
extern SrdGObjProc ftRemixSheikUSPGroundBeginTransition;
extern SrdGObjProc srdBsrDededeDSPAirShootInitial;
extern SrdGObjProc rmxYoungLinkDSPUpdateDirection;
extern SrdGObjProc rmxYoungLinkDSPEndFgm;
extern SrdGObjProc rmxYLinkBombchuNoFloor;
extern SrdGObjProc rmxYLinkBombchuLand;
extern SrdFighterProc ftRemixDededeDSPDestroyMinion;
extern struct GObj *ftRemixCrashNSPCreateSpinGFX(struct GObj *);
extern void ftRemixCrashNSPSetupSpinGFX(struct FTStruct *, struct GObj *);
extern void ftRemixSheikNeedleStageSetting(struct GObj *, struct Vec3f *);
extern struct EFDesc dEFManagerFoxReflectorEffectDesc;
extern u8 sFTRemixWarioSpecialJimFlag[];

/* ssb_types.h provides the host's exact integer types and intptr_t.
 * Standalone readers such as the MIDI seam may supply only u8 and u16. */
#ifdef SSB64_TYPES_H
extern void itRemixWaddleDeeGroundMoveInitial(struct GObj *, sb32);
extern sb32 itRemixBasketballIsRespawning(struct GObj *item_gobj);
extern s32 func_800264A4_270A4(void);         /* n_env.c, result discarded on unpause */
extern void syAudioSetBGMVolume(s32, u32);    /* sys/audio.h */
struct MPCollData;
typedef sb32 SrdItemCollProc(struct MPCollData *, struct GObj *, u32);
extern SrdItemCollProc itMapProcAllCheckCollisionFlag;
typedef s32 SrdStatsButtonProc(s32, s32, s32);
typedef void SrdStatsGroupProc(u32, s32);
typedef void SrdStatsSoundProc(s32);
extern SrdStatsButtonProc rmxVsStatsButtons;
extern SrdStatsGroupProc rmxVsStatsToggleGroup;
/* The raw Body Slam call returns two words packed into an unsigned
 * 64-bit register pair. Standalone consumers can omit ultratypes.h. */
#ifndef _ULTRATYPES_H_
typedef unsigned long long u64;
#endif
typedef s32 SrdToggleProc(void);
typedef s32 SrdSuperSonicProc(struct FTStruct *);
extern SrdToggleProc srd_fn_rmxPokemonAnnouncerToggle;
extern SrdSuperSonicProc srdBsrSonicNSPIsSuperSonic;
extern u64 srdBodySlamPick(s32, s32, u32);
extern void srdBodySlamPlay(u32);
struct LBParticle;
/* The original bulk batch 1 Peppy source supplies a void * declaration. */
#if defined(_WPMAP_H_) || !defined(_REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_)
typedef sb32 SrdWeaponMapProc(struct GObj *);
extern SrdWeaponMapProc wpMapTestAllCheckCollEnd;
#endif
extern struct LBParticle *efManagerDamageNormalLightMakeEffect(struct Vec3f *, s32, s32, sb32);
struct WPDesc;
struct WPStruct;
typedef struct LBParticle *SrdDustExpandSmallProc(struct Vec3f *, f32);
typedef struct GObj *SrdMakeWeaponProc(struct GObj *, struct WPDesc *, struct Vec3f *, u32);
typedef sb32 SrdWeaponLifeProc(struct WPStruct *);
typedef void SrdWeaponGravityProc(struct WPStruct *, f32, f32);
typedef sb32 SrdItemMapFlagProc(struct GObj *, u32);
extern SrdDustExpandSmallProc efManagerDustExpandSmallMakeEffect;
extern SrdMakeWeaponProc wpManagerMakeWeapon;
extern SrdWeaponLifeProc wpMainDecLifeCheckExpire;
extern SrdWeaponGravityProc wpMainApplyGravityClampTVel;
extern SrdGObjProc wpMainVelSetModelPitch;
extern SrdItemMapFlagProc itMapTestAllCollisionFlag;

typedef void SrdJumpForceProc(s32, s32 *, s32 *, sb32);
typedef void SrdSetStatusProc(struct GObj *, s32, f32, f32, u32);
typedef f32 SrdArcTan2Proc(f32, f32);
typedef f32 SrdTrigProc(f32);
/* sys/audio.c:1927. Goemon's zero-argument cast exists only on N64. */
extern void func_80020FA0_21BA0(s32, s32);
extern SrdJumpForceProc ftCommonJumpGetJumpForceButton;
extern void ftKirbySpecialNApplyCaptureDamage(struct GObj *, struct GObj *, s32);
extern void ftKirbySpecialNInitStatusVars(struct GObj *, sb32);
extern SrdSetStatusProc ftMainSetStatus;
extern void ftParamSetCaptureImmuneMask(struct FTStruct *fp, u8 capture_immune_mask);
struct FTAttributes;
extern void ftPhysicsApplyGravityClampTVel(struct FTStruct *fp, f32 gravity, f32 t_vel);
extern sb32 ftPhysicsCheckClampAirVelXDecMax(struct FTStruct *fp, struct FTAttributes *attr);
extern void ftPhysicsClampAirVelXStickDefault(struct FTStruct *fp, struct FTAttributes *attr);
extern void ftPhysicsApplyAirVelXFriction(struct FTStruct *fp, struct FTAttributes *attr);
extern float sqrtf(float value);
extern void srdBsrLankySetStatus(struct GObj *, s32, s32, u32, s32);
extern sb32 mpCommonCheckFighterCeilHeavyCliff(struct GObj *);
extern sb32 mpCommonProcFighterLanding(struct GObj *, SrdGObjProc *);
extern void mpCommonSetFighterGround(struct FTStruct *);
extern SrdArcTan2Proc syUtilsArcTan2;
extern f32 ftKirbySpecialLwGetGroundAxisYaw(struct FTStruct *);
extern void gmRumbleSetPlayerRumbleParams(s32, s32, s32);
extern sb32 ftMarioSpecialHiProcPass(struct GObj *);
extern sb32 ftSamusSpecialHiProcPass(struct GObj *);
extern void ftCommonThrownCommonStarUpdatePhysics(struct GObj *, f32);
extern void ftPhysicsClampAirVelXStickRange(struct FTStruct *, s32, f32, f32);
extern void ftRemixMarinaSpecialNGroundPullSetStatus(struct GObj *);
extern void ftRemixMarinaSpecialNAirPullSetStatus(struct GObj *);
extern void srdBsrBanjoUSPWallBounce(struct Vec3f *, s32, f32, struct GObj *);
extern SrdTrigProc __cosf;
extern SrdTrigProc __sinf;
extern intptr_t lGRPupupuParticleScriptBankLo;
extern intptr_t lGRPupupuParticleScriptBankHi;
extern intptr_t lGRPupupuParticleTextureBankLo;
extern intptr_t lGRPupupuParticleTextureBankHi;
#endif

#endif
