/* SRD twin of src/remix/verified/dragonking_usp_air_pull_main.c (DragonKingUSP.air_pull_main_)
 * N64 entry (0x8057D554).
 * source-sha256-lf: f350c077efc972e1003bd39aaa034b8b0758f6b479662374af3eb6907d441fd0 */
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH60_H_
#define _REMIX_FAMILY_TRANSLATE_BATCH60_H_

#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <sys/objanim.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include <math.h>
#include "rmx.h"

#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_S16(fp, off) (*(s16 *)((u8 *)(fp) + (off)))
#define RMX_FP_U16(fp, off) (*(u16 *)((u8 *)(fp) + (off)))
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))

#define FTKIND_SHEIK                            62
#define FTKIND_EBI                              70
#define FTKIND_DRAGONKING                       71
#define FTKIND_LANKY                            76

#define LANKY_ACTION_DSP_GWAIT                  236
#define LANKY_ACTION_DSP_GEND                   237
#define LANKY_ACTION_DSP_GCANCEL                238
#define LANKY_ACTION_DSP_TURN                   239
#define LANKY_ACTION_DSP_MOVE                   240
#define LANKY_ACTION_DSP_TAUNT                  241
#define LANKY_ACTION_DSP_LANDING                242
#define LANKY_ACTION_DSP_JUMPSQUAT              243
#define LANKY_ACTION_DSP_JUMP                   244
#define LANKY_ACTION_DSP_PLAT_DROP              245

#define SHEIK_ACTION_DSP_ATTACK                 241
#define SHEIK_ACTION_DSP_LANDING                242
#define SHEIK_ACTION_DSP_RECOIL                 243

#define EBI_ACTION_DSP_RECOIL                   242

#define LANKY_ACTION_USP_GBEGIN                 230
#define LANKY_ACTION_USP_MOVE                   231
#define LANKY_ACTION_USP_TURN                   232
#define LANKY_ACTION_USP_END                    233
#define LANKY_ACTION_USP_ABEGIN                 234

#define DRAGONKING_ACTION_GROUND_THROW          240
#define DRAGONKING_ACTION_AIR_PULL              242
#define DRAGONKING_ACTION_LANDING_THROW         243

#define LANKY_DSP_STICK_DOWN_THRESHOLD          (-39)
#define LANKY_DSP_STICK_TURN_DEADZONE           11
#define LANKY_DSP_FSM_VEL_SCALE                 0.0234375F
#define LANKY_DSP_FSM_BASE_SPEED                0.10009765625F

#define SHEIK_DSP_WALL_COLLISION_MASK           0x0021
#define SHEIK_DSP_RECOIL_VEL_Y                  65.0F

extern void ftCommonStopCeilSetStatus(GObj *fighter_gobj);

RMX_DK_CLOAK_DECL();

extern void rmxLankyDSPWaitInitial(GObj *fighter_gobj);
extern void rmxLankyDSPTurnInitial(GObj *fighter_gobj);
extern void rmxLankyDSPTauntInitial(GObj *fighter_gobj);
extern void rmxLankyDSPJumpsquatInitial(GObj *fighter_gobj, s32 jump_type);
extern void rmxLankyDSPPlatDropInitial(GObj *fighter_gobj);
extern void rmxLankyDSPCancelInitial(GObj *fighter_gobj, sb32 jumpsquat_flag);
extern void rmxLankyDSPEndInitial(GObj *fighter_gobj);

extern void rmxSheikDSPAirToGround(GObj *fighter_gobj);
extern sb32 rmxSheikDSPCheckRecoil(GObj *fighter_gobj, u32 status_flags);

extern void rmxLankyUSPMoveInitial(GObj *fighter_gobj);
extern void rmxLankyUSPEndInitial(GObj *fighter_gobj, u32 flags);

void rmxLankyDSPMoveMain(GObj *fighter_gobj);
void rmxSheikDSPAttackCollision(GObj *fighter_gobj);
void rmxEbiDSPRecoilMove(GObj *fighter_gobj);
void rmxLankyUSPTurnMain(GObj *fighter_gobj);
void rmxDragonKingUSPAirPullMain(GObj *fighter_gobj);

#endif

void rmxDragonKingUSPAirPullMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag0 == 1)
    {
        fp->damage_heal += 1;

        if (fp->catch_gobj != NULL)
        {
            FTStruct *victim_fp = ftGetStruct(fp->catch_gobj);

            if (victim_fp->star_invincible_tics == 0)
            {
                if (RMX_DK_CLOAK(victim_fp->player) == 0)
                {
                    ftParamUpdateDamage(victim_fp, 1);
                }
            }
        }
    }
}
