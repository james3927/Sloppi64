/* SonicSpecial.asm, spring_stage_setting_ through check_spring_bounce_.
 * The donors use untyped pointers. Keep the N64 accessor and offset next
 * to the native type and field, including the full-width object links. */
#ifndef SRD_RMX_SONIC_SPRING_H
#define SRD_RMX_SONIC_SPRING_H

#ifdef PORT
#include <ef/efmanager.h>
#include <gm/gmrumble.h>
#include <sys/objman.h>
#include <wp/weapon.h>
#include <wp/wpmain.h>

extern sb32 *rmxSonicUSPBounceEnabled(GObj *);
extern s32 *rmxSonicUSPSpringFgm(GObj *);
extern void rmxSonicUSPBounceProc(GObj *);
extern GObj *rmxSonicUSPSpringProjectile(GObj *, u32, Vec3f *, u32);
extern void *srd_home_rmxSonicUSPSpringGObjs(void);
extern void srdBsrSonicUSPClearHitRecords(WPStruct *);
extern void srdBsrSonicUSPClearMagnet(FTStruct *);
extern void rmxFGMPlay(s32);

#define RMX_SPRING_FIELD(access, p, off, type, path) (((type *)(p))->path)
#define RMX_SPRING_AT(p, off, type, path) ((u8 *)&((type *)(p))->path)
#define RMX_SPRING_VEL(fp, off, path) (*(u32 *)&((FTStruct *)(fp))->physics.path.y)
#define RMX_SPRING_POS(p) (&((DObj *)(p))->translate.vec.f)
#define RMX_SPRING_ENABLED(g) (*rmxSonicUSPBounceEnabled(g))
#define RMX_SPRING_SOUND(g) (*rmxSonicUSPSpringFgm(g))

/* The port builds a native WPDesc on the stack. Only o_attributes is
 * assigned by this routine. Keep that input local even on a failed spawn. */
#define RMX_SPRING_DESC(addr) u32 wp_desc
#define RMX_SPRING_OFFSET(desc) (desc)
#define RMX_SPRING_MAKE(g, desc, pos, flags) rmxSonicUSPSpringProjectile(g, desc, pos, flags)
#define RMX_SPRING_CLASSIC(fp) rmxSonicClassicTable[((FTStruct *)(fp))->player]
#define RMX_SPRING_PREV(fp) ((s8)(((FTStruct *)(fp))->motion_vars.flags.flag2 >> 8))
#define RMX_SPRING_AIR(fp) ((u8)((FTStruct *)(fp))->motion_vars.flags.flag2)
#define RMX_SPRING_SLOT(fp) (((GObj **)srd_home_rmxSonicUSPSpringGObjs())[((FTStruct *)(fp))->player])
/* The PikaShared stack hook does not run on PC. BSR leaves the unused
 * cliffcatch_coll.y slot alone, including on a reused weapon. */
#define RMX_SPRING_HOOK(wp) ((void)0)
#define RMX_SPRING_PLAY(sfx) rmxFGMPlay(sfx)

#define RMX_SPRING_EXPIRED(ws) wpMainDecLifeCheckExpire(ws)
#define RMX_SPRING_SMOKE(g) efManagerDustExpandSmallMakeEffect(&DObjGetStruct(g)->translate.vec.f, 1.0F)
#define RMX_SPRING_GRAVITY(ws, gravity, speed) wpMainApplyGravityClampTVel(ws, gravity, speed)
#define RMX_SPRING_RECORDS(ws) srdBsrSonicUSPClearHitRecords(ws)
#define RMX_SPRING_BOUNCE(g) rmxSonicUSPBounceProc(g)
#define RMX_SPRING_MAGNET(fp) srdBsrSonicUSPClearMagnet(fp)
#define RMX_SPRING_FLAGS(fp) SRD_BW_0x18D(((FTStruct *)(fp)), SRD_BR_0x18D(((FTStruct *)(fp))) & 7)
#define RMX_SPRING_FIGHTERS() gGCCommonLinks[nGCCommonLinkIDFighter]
/* BSR's TriggeredBy compares the float, so either sign of zero is on plane. */
#define RMX_SPRING_Z(p) (((DObj *)(p))->translate.vec.f.z)
#define RMX_SPRING_SPECIAL(fp) (*(u32 *)&((FTStruct *)(fp))->passive_vars)

#else
#include "rmx_n64.h"
#define RMX_SPRING_FIELD(access, p, off, type, path) access(p, off)
#define RMX_SPRING_AT(p, off, type, path) ((p) + (off))
#define RMX_SPRING_VEL(fp, off, path) RMX_FP_U32(fp, off)
#define RMX_SPRING_POS(p) ((Vec3f *)((u8 *)(p) + 0x1C))
#define RMX_SPRING_ENABLED(g) (*(s32 *)((u8 *)(g) + 0x40))
#define RMX_SPRING_SOUND(g) (*(s32 *)((u8 *)(g) + 0x44))
#define RMX_SPRING_DESC(addr) u8 *wp_desc = (u8 *)(addr)
#define RMX_SPRING_OFFSET(desc) (*(u32 *)((desc) + 0xC))
#define RMX_SPRING_MAKE(g, desc, pos, flags) wpManagerMakeWeapon(g, desc, pos, flags)
#define RMX_SPRING_CLASSIC(fp) (*(u8 *)(0x80563BC0 + *(u8 *)((fp) + 0xD)))
#define RMX_SPRING_PREV(fp) (*(s8 *)((fp) + 0x186))
#define RMX_SPRING_AIR(fp) (*(u8 *)((fp) + 0x187))
#define RMX_SPRING_SLOT(fp) (*(GObj **)((fp) + 0x184))
#define RMX_SPRING_HOOK(wp) (*(u32 *)((wp) + 0x7C) = 0)
#define RMX_SPRING_PLAY(sfx) ((void (*)(u32))0x8041309C)(sfx)
#define RMX_SPRING_EXPIRED(ws) ((s32 (*)(void *))0x80167FE8)(ws)
#define RMX_SPRING_SMOKE(g) ((void (*)(f32 *, f32))0x800FF648)((f32 *)((u8 *)RMX_W_PTR(g, 0x0074) + 0x001C), 1.0F)
#define RMX_SPRING_GRAVITY(ws, gravity, speed) ((void (*)(void *, f32, f32))0x80168088)(ws, gravity, speed)
#define RMX_SPRING_RECORDS(ws) \
    RMX_W_S32(ws, 0x0214) = 0; RMX_W_U8(ws, 0x0218) = 0xE0; \
    RMX_W_S32(ws, 0x021C) = 0; RMX_W_U8(ws, 0x0220) = 0xE0; \
    RMX_W_S32(ws, 0x0224) = 0; RMX_W_U8(ws, 0x0228) = 0xE0; \
    RMX_W_S32(ws, 0x022C) = 0; RMX_W_U8(ws, 0x0230) = 0xE0
#define RMX_SPRING_BOUNCE(g) rmxSonicUSPCheckSpringBounce(g)
#define RMX_SPRING_MAGNET(fp) \
    RMX_FP_U32(fp, 0xA20) = 0; RMX_FP_U32(fp, 0xA24) = 0; \
    RMX_FP_U32(fp, 0xA28) = 0; RMX_FP_U32(fp, 0xA30) = 0; \
    RMX_SPRING_S16(fp, 0x18C) = 0; RMX_FP_U32(fp, 0xA88) = 0
#define RMX_SPRING_FLAGS(fp) RMX_SPRING_U8(fp, 0x18D) = RMX_SPRING_U8(fp, 0x18D) & 7
#define RMX_SPRING_FIGHTERS() D_800466FC
#define RMX_SPRING_Z(p) RMX_FP_U32(p, 0x24)
#define RMX_SPRING_SPECIAL(fp) RMX_FP_U32(fp, 0xADC)
#endif
#endif
