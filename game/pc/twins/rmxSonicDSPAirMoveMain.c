/* SRD twin of src/remix/callee/rmxSonicDSPAirMoveMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 690c88909eec9def283dbc0ec22f5ab87437fd0cac9ef01b1d46fbc93c35dac4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SonicDSP.air_move_main_ (0x80561044), rmxSonicDSPAirMoveMain from src/remix/verified/sonic_dsp_air_move_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH13_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <mp/mpcommon.h>
#include <sys/objtypes.h>
#include "rmx.h"
#define SONIC_DSP_AIR_MOVE_BASE_SPEED  20.0F           /* 0x41A00000 */
#define SONIC_DSP_AIR_MOVE_SPEED_SCALE 0.0098876953125F/* 0x3C220000: approx 0.01F */
#define SONIC_DSP_TOP_JOINT_FSM_RESET  0x3F800001      /* Reset flag for top joint FSM (1.0F + 1) */
#define RMX_DOBJ_FSM_U32(dobj) (*(u32 *)((u8 *)(dobj) + 0x78))
extern f32 sqrtf(f32);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH13_H_ */
void rmxSonicDSPAirMoveMain(GObj *fighter_gobj)
{
    FTStruct *fp;
    f32 speed;
    f32 fsm;
    DObj *top_joint;

    ftAnimEndSetFall(fighter_gobj);

    fp = ftGetStruct(fighter_gobj);

    speed = sqrtf((fp->physics.vel_air.x * fp->physics.vel_air.x) +
                  (fp->physics.vel_air.y * fp->physics.vel_air.y));

    fsm = (speed + SONIC_DSP_AIR_MOVE_BASE_SPEED) * SONIC_DSP_AIR_MOVE_SPEED_SCALE;

    top_joint = DObjGetStruct(fighter_gobj);
    if (RMX_AM1(RMX_DOBJ_FSM_U32, u32, top_joint, anim_speed, 0) == 0x3F800000)
    {
        RMX_AM1(RMX_DOBJ_FSM_U32, u32, top_joint, anim_speed, 0) = SONIC_DSP_TOP_JOINT_FSM_RESET;
    }

    fp = ftGetStruct(fighter_gobj);

#define dobj (*(DObj **)RMX_AT(fp, 0x8F8, joints[4]))
    *(f32 *)RMX_AT(dobj, 0x78, anim_speed) = fsm;
#undef dobj
#define dobj (*(DObj **)RMX_AT(fp, 0x8FC, joints[5]))
    *(f32 *)RMX_AT(dobj, 0x78, anim_speed) = fsm;
#undef dobj
}
