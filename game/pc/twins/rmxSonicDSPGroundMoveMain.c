/* SRD twin of src/remix/callee/rmxSonicDSPGroundMoveMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c0165ba58066a842da31ea18b273e27585dd4c07f0fe3be4448bf20e5bf2b475
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SonicDSP.ground_move_main_ (0x80560F48), rmxSonicDSPGroundMoveMain from src/remix/verified/sonic_dsp_ground_move_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSonicDSPGroundEndInitial from src/remix/verified/b2_62_sonicdsp_ground_end_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSonicDSPGroundEndInitial srd_pull_rmxSonicDSPGroundMoveMain_rmxSonicDSPGroundEndInitial
#define rmxSonicDSPAirJumpInitial srd_pull_rmxSonicDSPGroundMoveMain_rmxSonicDSPAirJumpInitial
#endif
#ifdef PORT  /* common.h declares fcos and friends; IDO took them undeclared */
#include <common.h>
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH31_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ef/efmanager.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_DOBJ_FSM(dobj) (*(f32 *)((u8 *)(dobj) + 0x78))
#define RMX_DOBJ_FSM_U32(dobj) (*(u32 *)((u8 *)(dobj) + 0x78))
#define FTKIND_SSONIC                           61  /* 0x3D: Super Sonic */
#define SONIC_ACTION_DSP_AIR_JUMP               251 /* 0x00FB: Spin Charge Air Jump */
#define SONIC_DSP_SLOPE_ACCELERATION            3.5F  /* 0x40600000: Slope angle acceleration factor */
#define SONIC_DSP_MOVE_BASE_SPEED               20.0F /* 0x41A00000: FSM speed bias */
#define SONIC_DSP_MOVE_SPEED_SCALE              0.0098876953125F /* 0x3C220000: FSM speed scalar (~0.01F) */
#define SONIC_DSP_TOP_JOINT_FSM_RESET           0x3F800001 /* Reset flag for top joint FSM (1.0F + 1) */
#define SONIC_DSP_MIN_SPEED                     15.0F /* 0x41700000: Min speed threshold for Sonic */
#define SONIC_DSP_MIN_SPEED_SS                  25.0F /* 0x41C80000: Min speed threshold for Super Sonic */
extern f32  fsin(f32 rad);
void rmxSonicDSPGroundEndInitial(GObj *gobj);
void rmxSonicDSPAirJumpInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH31_H_ */
void rmxSonicDSPAirJumpInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 jump_speed;

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, SONIC_ACTION_DSP_AIR_JUMP, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);

    /* asm 0x80561324: lui at,0x4296 (75.0) for SSonic (fkind 0x3D), 0x80561328: lui at,0x4278 (62.0) otherwise; the batch31 header macros are wrong */
    jump_speed = (fp->fkind == FTKIND_SSONIC) ? 75.0F : 62.0F;
    fp->physics.vel_air.y = jump_speed;

    efManagerDustHeavyDoubleMakeEffect(fp->coll_data.p_translate, 1, 1.0F);
}
void rmxSonicDSPGroundMoveMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 slope_angle;
    f32 speed_diff;
    f32 fsm;
    f32 min_speed;
    DObj *top_joint;

    /* Adjust ground velocity based on slope angle */
    slope_angle = ftKirbySpecialLwGetGroundAxisYaw(fp);
    speed_diff = (SONIC_DSP_SLOPE_ACCELERATION * fsin(slope_angle)) * -(f32)fp->lr;
    fp->physics.vel_ground.x += speed_diff;

    /* Dynamically adjust animation speed based on velocity */
    fsm = (fp->physics.vel_ground.x + SONIC_DSP_MOVE_BASE_SPEED) * SONIC_DSP_MOVE_SPEED_SCALE;

    top_joint = DObjGetStruct(fighter_gobj);
    if (RMX_AM1(RMX_DOBJ_FSM_U32, u32, top_joint, anim_speed, 0) == 0x3F800000)
    {
        RMX_AM1(RMX_DOBJ_FSM_U32, u32, top_joint, anim_speed, 0) = SONIC_DSP_TOP_JOINT_FSM_RESET;
    }

    if (fp->joints[nFTPartsJointCommonStart] != NULL)
    {
        *(f32 *)RMX_AT(fp->joints[nFTPartsJointCommonStart], 0x78, anim_speed) = fsm;
    }
    if (fp->joints[nFTPartsJointCommonStart + 1] != NULL)
    {
        *(f32 *)RMX_AT(fp->joints[nFTPartsJointCommonStart + 1], 0x78, anim_speed) = fsm;
    }

    /* Check if velocity is below character minimum threshold */
    min_speed = (fp->fkind == FTKIND_SSONIC) ? SONIC_DSP_MIN_SPEED_SS : SONIC_DSP_MIN_SPEED;
    if (fp->physics.vel_ground.x <= min_speed)
    {
        rmxSonicDSPGroundEndInitial(fighter_gobj);
        return;
    }

    /* Check for jump input */
    if (ftCommonKneeBendGetInputTypeCommon(fp) != 0)
    {
        rmxSonicDSPAirJumpInitial(fighter_gobj);
    }
}

// ---- pulled in: rmxSonicDSPGroundEndInitial from src/remix/verified/b2_62_sonicdsp_ground_end_initial.c
#include <ft/fttypes.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <PR/gu.h>
void rmxSonicDSPGroundEndInitial(GObj *gobj)
{
    ftMainSetStatus(gobj, 0xF8, 0.0F, 1.0F, 0);
}
