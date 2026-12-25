/* SRD twin of src/remix/callee/rmxSSonicUSPMoveInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3fb91017ebb0d4c189becdf4b74b745ecf8dfb046e2ba18c6152f90dc296eed2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SSonicUSP.move_initial_ (0x8056167C), rmxSSonicUSPMoveInitial from src/remix/verified/bulk134_ssonicusp_p1.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSSonicUSPApplyMovement from src/remix/verified/bulk135_ssonicusp_p2.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSSonicUSPApplyMovement srd_pull_rmxSSonicUSPMoveInitial_rmxSSonicUSPApplyMovement
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
#include <if/ifremixannouncer.h>
static void rmxPokemonAnnouncerTeleportAnnouncement(GObj *gobj)
{
    if (ifRemixAnnouncerIsActive())
    {
        ifRemixAnnouncerPlayCall(nIFRemixAnnouncerCallTeleport);
    }
}
#else
extern void rmxPokemonAnnouncerTeleportAnnouncement(GObj *gobj);
#endif
#include "rmx.h"
void rmxSSonicUSPApplyMovement(FTStruct *fp);
#ifdef PORT
extern void *srd_home_dRmxCharEnvColorMovesetTable(void);
#define D_805068F4 ((u32 *)srd_home_dRmxCharEnvColorMovesetTable())
#else
extern u32 D_805068F4[];
#endif
extern f32 syUtilsArcTan2(f32 y, f32 x);
#define RMX_P1_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_P1_S8(fp, off) (*(s8 *)((u8 *)(fp) + (off)))
#define RMX_P1_U8(fp, off) (*(u8 *)((u8 *)(fp) + (off)))
#define RMX_P1_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
void rmxSSonicUSPMoveInitial(GObj *fighter_gobj)
{
    FTStruct *fp;
    s32 sx;
    s32 kinetic;
    s32 stick_x;
    s32 stick_y;
    s32 mag;
    s32 use_default;
    s32 action;
    f32 angle;

    rmxPokemonAnnouncerTeleportAnnouncement(fighter_gobj);
    fp = ftGetStruct(fighter_gobj);
    sx = RMX_AM(RMX_P1_S8, fp, 0x01C2, input.pl.stick_range.x);
    if (sx < 0)
    {
        sx = -sx;
    }
    if (sx >= 11)
    {
        ftParamSetStickLR(fp);
    }
    kinetic = RMX_AM(RMX_P1_S32, fp, 0x014C, ga);
    stick_x = RMX_AM(RMX_P1_S8, fp, 0x01C2, input.pl.stick_range.x);
    stick_y = RMX_AM(RMX_P1_S8, fp, 0x01C3, input.pl.stick_range.y);
    /* cvt.s.w, sqrt.s, cvt.w.s (round to nearest) */
    mag = (s32)(sqrtf((f32)(stick_x * stick_x + stick_y * stick_y)) + 0.5F);
    use_default = (mag < 11);
    if (use_default != 0)
    {
        mpCommonSetFighterAir(fp);
        action = 0x104;
    }
    else if (kinetic != 0)
    {
        action = 0x104;
    }
    else if ((RMX_AM(RMX_P1_S8, fp, 0x01C3, input.pl.stick_range.y) != 0) || (RMX_AM(RMX_P1_S8, fp, 0x01C2, input.pl.stick_range.x) == 0))
    {
        mpCommonSetFighterAir(fp);
        action = 0x104;
    }
    else
    {
        action = 0x101;
    }
    ftMainSetStatus(fighter_gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(fighter_gobj);

    RMX_FWM(RMX_P1_S32, s32, fp, 0x0B20) = 0x3FC90FDB; /* DEFAULT_ANGLE */
    if (use_default == 0)
    {
        stick_x = RMX_AM(RMX_P1_S8, fp, 0x01C2, input.pl.stick_range.x);
        stick_y = RMX_AM(RMX_P1_S8, fp, 0x01C3, input.pl.stick_range.y);
        stick_x = stick_x * RMX_AM(RMX_P1_S32, fp, 0x0044, lr);
        angle = syUtilsArcTan2((f32)stick_y, (f32)stick_x);
        RMX_FWM(RMX_P1_F32, f32, fp, 0x0B20) = angle;
    }
    RMX_FWM(RMX_P1_S32, s32, fp, 0x0B18) = 12; /* movement timer (delay slot of the call in the asm) */
    rmxSSonicUSPApplyMovement(fp);

    RMX_BS(u8, fp, 0x018D, 1, fp->is_invisible = 1);
    D_805068F4[RMX_AM(RMX_P1_U8, fp, 0x000D, player)] = 0xFFFFFF00;
    RMX_AMS(RMX_P1_U8, fp, 0x05BB, hitstatus, 0) = 3;
    if (kinetic == 0)
    {
        RMX_AM(RMX_P1_S32, fp, 0x0144, coll_data.ignore_line_id) = RMX_AM(RMX_P1_S32, fp, 0x00EC, coll_data.floor_line_id);
    }
}

// ---- pulled in: rmxSSonicUSPApplyMovement from src/remix/verified/bulk135_ssonicusp_p2.c
#define RMX_S_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_S_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxSSonicUSPApplyMovement(FTStruct *fp)
{
    f32 x;
    f32 y;
    f32 angle = RMX_FWM(RMX_S_F32, f32, fp, 0x0B20);

    x = 160.0F * ((f32 (*)(f32))RMX_VS(0x80035CD0, __cosf))(angle);
    y = 160.0F * ((f32 (*)(f32))RMX_VS(0x800303F0, __sinf))(angle);
    if (RMX_AM(RMX_S_S32, fp, 0x014C, ga) == 0)
    {
        RMX_AM(RMX_S_F32, fp, 0x0060, physics.vel_ground.x) = x;
        RMX_AM(RMX_S_F32, fp, 0x0048, physics.vel_air.x) = x * (f32)RMX_AM(RMX_S_S32, fp, 0x0044, lr);
    }
    else
    {
        RMX_AM(RMX_S_F32, fp, 0x0048, physics.vel_air.x) = x * (f32)RMX_AM(RMX_S_S32, fp, 0x0044, lr);
        RMX_AM(RMX_S_F32, fp, 0x004C, physics.vel_air.y) = y;
    }
}
