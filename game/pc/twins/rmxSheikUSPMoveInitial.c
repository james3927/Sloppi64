/* SRD twin of src/remix/callee/rmxSheikUSPMoveInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9dc50dea522134a31143ff46af3e575264c80f2edde694a1290ae19b78def71d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikUSP.move_initial_ (0x805651E0), rmxSheikUSPMoveInitial from src/remix/verified/bulk126_sheikusp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSheikUSPApplyMovement from src/remix/verified/bulk127_sheikusp_p2.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikUSPApplyMovement srd_pull_rmxSheikUSPMoveInitial_rmxSheikUSPApplyMovement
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#ifdef PORT
extern void *srd_home_dRmxCharEnvColorMovesetTable(void);
#endif
void rmxSheikUSPApplyMovement(FTStruct *fp);
#define RMX_S_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_S_S8(p, off) (*(s8 *)((u8 *)(p) + (off)))
#define RMX_S_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define RMX_S_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_S_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
void rmxSheikUSPMoveInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 sx;
    s32 kinetic;
    s32 stick_x;
    s32 stick_y;
    s32 mag;
    s32 use_default;
    s32 action;

    sx = RMX_AM(RMX_S_S8, fp, 0x01C2, input.pl.stick_range.x);
    if (sx < 0)
    {
        sx = -sx;
    }
    if (sx >= 11)
    {
        ftParamSetStickLR(fp);
    }
    kinetic = RMX_AM(RMX_S_S32, fp, 0x014C, ga);
    stick_x = RMX_AM(RMX_S_S8, fp, 0x01C2, input.pl.stick_range.x);
    stick_y = RMX_AM(RMX_S_S8, fp, 0x01C3, input.pl.stick_range.y);
    mag = (s32)(RMX_CF(0x80033510, f32 (*)(f32), sqrtf)((f32)(stick_x * stick_x + stick_y * stick_y)) + 0.5F); /* cvt.w.s rounds to nearest */
    use_default = (mag < 11);
    if (use_default != 0)
    {
        mpCommonSetFighterAir(fp);
        action = 0xE8;
    }
    else if (kinetic != 0)
    {
        action = 0xE8;
    }
    else if ((RMX_AM(RMX_S_S8, fp, 0x01C3, input.pl.stick_range.y) != 0) || (RMX_AM(RMX_S_S8, fp, 0x01C2, input.pl.stick_range.x) == 0))
    {
        mpCommonSetFighterAir(fp);
        action = 0xE8;
    }
    else
    {
        action = 0xE5;
    }
    RMX_AM(RMX_S_S32, fp, 0x0060, physics.vel_ground.x) = 0;
    RMX_AM(RMX_S_S32, fp, 0x0048, physics.vel_air.x) = 0;
    RMX_AM(RMX_S_S32, fp, 0x004C, physics.vel_air.y) = 0;
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    RMX_AM(RMX_S_U8, fp, 0x0148, jumps_used) = (u8)RMX_AM(RMX_S_S32, ((FTAttributes *)RMX_AM(RMX_S_PTR, fp, 0x09C8, attr)), 0x0064, jumps_max); /* jumps used = max jumps */
    RMX_FWMA(RMX_S_S32, s32, fp, 0x0B20, srdBsrSheikUSPMoveAngle, 4) = 0x3FC90FDB;                                   /* DEFAULT_ANGLE */
    if (use_default == 0)
    {
        stick_x = RMX_AM(RMX_S_S8, fp, 0x01C2, input.pl.stick_range.x);
        stick_y = RMX_AM(RMX_S_S8, fp, 0x01C3, input.pl.stick_range.y);
        stick_x = stick_x * RMX_AM(RMX_S_S32, fp, 0x0044, lr);
        RMX_FWMA(RMX_S_F32, f32, fp, 0x0B20, srdBsrSheikUSPMoveAngle, 4) = syUtilsArcTan2((f32)stick_y, (f32)stick_x);
    }
    RMX_FWMA(RMX_S_S32, s32, fp, 0x0B18, srdBsrSheikUSPMoveTics, 4) = 12; /* delay slot of the call in the asm */
    rmxSheikUSPApplyMovement(fp);
    RMX_BS(u8, fp, 0x018D, 1, fp->is_invisible = 1);
    ((u32 *)RMX_DH(0x805068F4, dRmxCharEnvColorMovesetTable, 0))[RMX_AM(RMX_S_U8, fp, 0x000D, player)] = 0xFFFFFF00; /* CharEnvColor.moveset_table */
    RMX_AMS(RMX_S_U8, fp, 0x05BB, hitstatus, 0) = 3;
    if (kinetic == 0)
    {
        RMX_AM(RMX_S_S32, fp, 0x0144, coll_data.ignore_line_id) = RMX_AM(RMX_S_S32, fp, 0x00EC, coll_data.floor_line_id);
    }
}

// ---- pulled in: rmxSheikUSPApplyMovement from src/remix/verified/bulk127_sheikusp_p2.c
void rmxSheikUSPApplyMovement(FTStruct *fp)
{
    f32 x;
    f32 y;
    f32 angle;

    if (RMX_FWMA(RMX_S_S32, s32, fp, 0x0B18, srdBsrSheikUSPMoveTics, 4) < 6)
    {
        angle = RMX_FWMA(RMX_S_F32, f32, fp, 0x0B20, srdBsrSheikUSPMoveAngle, 4);
        x = 280.0F * ((f32 (*)(f32))RMX_VS(0x80035CD0, __cosf))(angle);
        y = 280.0F * ((f32 (*)(f32))RMX_VS(0x800303F0, __sinf))(angle);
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
}
