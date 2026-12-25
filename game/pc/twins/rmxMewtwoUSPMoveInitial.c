/* SRD twin of src/remix/callee/rmxMewtwoUSPMoveInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 04a20d7ed120d71eef1262c79ce46f932270c4ce95d28880a84fdf9a2a5a4c19
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MewtwoUSP.move_initial_ (0x8055A60C), rmxMewtwoUSPMoveInitial from src/remix/verified/bulk097_mewtwousp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxMewtwoUSPApplyMovement from src/remix/verified/bulk099_mewtwousp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoUSPApplyMovement srd_pull_rmxMewtwoUSPMoveInitial_rmxMewtwoUSPApplyMovement
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT  /* common.h declares fcos and friends; IDO took them undeclared */
#include <common.h>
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
#ifdef PORT
extern void *srd_home_dRmxCharEnvColorMovesetTable(void);
#endif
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
void rmxMewtwoUSPApplyMovement(FTStruct *fp);
#define RMX_M_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_M_S8(p, off) (*(s8 *)((u8 *)(p) + (off)))
#define RMX_M_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define RMX_M_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_M_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
void rmxMewtwoUSPMoveInitial(GObj *gobj)
{
    FTStruct *fp;
    s32 sx;
    s32 kinetic;
    s32 stick_x;
    s32 stick_y;
    s32 mag;
    s32 use_default;
    s32 action;

    rmxPokemonAnnouncerTeleportAnnouncement(gobj);
    fp = ftGetStruct(gobj);
    sx = RMX_AM(RMX_M_S8, fp, 0x01C2, input.pl.stick_range.x);
    if (sx < 0)
    {
        sx = -sx;
    }
    if (sx >= 11)
    {
        ftParamSetStickLR(fp);
    }
    kinetic = RMX_AM(RMX_M_S32, fp, 0x014C, ga);
    stick_x = RMX_AM(RMX_M_S8, fp, 0x01C2, input.pl.stick_range.x);
    stick_y = RMX_AM(RMX_M_S8, fp, 0x01C3, input.pl.stick_range.y);
    mag = (s32)(sqrtf((f32)(stick_x * stick_x + stick_y * stick_y)) + 0.5F); /* cvt.w.s rounds to nearest */
    use_default = (mag < 11);
    if (use_default != 0)
    {
        mpCommonSetFighterAir(fp);
        action = 0xEE;
    }
    else if (kinetic != 0)
    {
        action = 0xEE;
    }
    else if ((RMX_AM(RMX_M_S8, fp, 0x01C3, input.pl.stick_range.y) != 0) || (RMX_AM(RMX_M_S8, fp, 0x01C2, input.pl.stick_range.x) == 0))
    {
        mpCommonSetFighterAir(fp);
        action = 0xEE;
    }
    else
    {
        action = 0xEB;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    RMX_AM(RMX_M_U8, fp, 0x0148, jumps_used) = (u8)RMX_AM(RMX_M_S32, ((FTAttributes *)RMX_AM(RMX_M_PTR, fp, 0x09C8, attr)), 0x0064, jumps_max); /* jumps used = max jumps */
    RMX_FWMA(RMX_M_S32, s32, fp, 0x0B20, srdBsrMewtwoUSPMoveAngle, 4) = 0x3FC90FDB;                                   /* DEFAULT_ANGLE */
    if (use_default == 0)
    {
        stick_x = RMX_AM(RMX_M_S8, fp, 0x01C2, input.pl.stick_range.x);
        stick_y = RMX_AM(RMX_M_S8, fp, 0x01C3, input.pl.stick_range.y);
        stick_x = stick_x * RMX_AM(RMX_M_S32, fp, 0x0044, lr);
        RMX_FWMA(RMX_M_F32, f32, fp, 0x0B20, srdBsrMewtwoUSPMoveAngle, 4) = syUtilsArcTan2((f32)stick_y, (f32)stick_x);
    }
    RMX_FWMA(RMX_M_S32, s32, fp, 0x0B18, srdBsrMewtwoUSPMoveTics, 4) = 12; /* delay slot of the call in the asm */
    rmxMewtwoUSPApplyMovement(fp);
    RMX_BS(u8, fp, 0x018D, 1, fp->is_invisible = 1);
    ((u32 *)RMX_DH(0x805068F4, dRmxCharEnvColorMovesetTable, 0))[RMX_AM(RMX_M_U8, fp, 0x000D, player)] = 0xFFFFFF00; /* CharEnvColor.moveset_table */
    RMX_AMS(RMX_M_U8, fp, 0x05BB, hitstatus, 0) = 3;
    if (kinetic == 0)
    {
        RMX_AM(RMX_M_S32, fp, 0x0144, coll_data.ignore_line_id) = RMX_AM(RMX_M_S32, fp, 0x00EC, coll_data.floor_line_id);
    }
}

// ---- pulled in: rmxMewtwoUSPApplyMovement from src/remix/verified/bulk099_mewtwousp.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
extern f32 fcos(f32 x);
void rmxMewtwoUSPApplyMovement(FTStruct *fp)
{
    f32 speed = 128.0f;
    f32 angle = *(f32 *)(RMX_FWA(f32, fp, 0xB20, srdBsrMewtwoUSPMoveAngle, 4));
    f32 vx = speed * fcos(angle);
    f32 vy = speed * sinf(angle);

    if (RMX_AM(RMX_FP_S32, fp, 0x14C, ga) == 0)
    {
        *(f32 *)(RMX_AT(fp, 0x60, physics.vel_ground.x)) = vx;
        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = vx * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
    }
    else
    {
        *(f32 *)(RMX_AT(fp, 0x48, physics.vel_air.x)) = vx * (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr);
        *(f32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) = vy;
    }
}
