/* SRD twin of src/remix/callee/rmxDededeNSPSpitShootCheck.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b4d9e339c21a50a23ad7e0e7746a93809cb9bf0f6f0f1de55f1e834bdfe2ab67
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): DededeNSP.spit_shoot_check_ (0x8056D8B8), rmxDededeNSPSpitShootCheck from src/remix/verified/bulk037_dededensp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#include "rmx.h"
#ifdef PORT
#include <ft/ftmanager.h>
#include <gm/gmcollision.h>
#include <it/itcommon/itstarrod.h>
extern void ftRemixDededeNSPSpatDeceleration(GObj *);
#else
extern u8 spat_deceleration_[]; RMX_XL(spat_deceleration_, ftRemixDededeNSPSpatDeceleration)
#endif
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
void rmxDededeNSPSpitShootCheck(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    GObj *catch_gobj;

    if (RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) == 0)
    {
        return;
    }

    RMX_AM(RMX_FP_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;

    catch_gobj = (GObj *)RMX_AM(RMX_FP_PTR, fp, 0x0840, catch_gobj);
    if (catch_gobj != NULL)
    {
        FTStruct *held_fp = (FTStruct *)RMX_AM(RMX_FP_PTR, catch_gobj, 0x0084, user_data.p);
        union
        {
            u32 u;
            f32 f;
        } spit_vel;
        f32 neg_lr;

#ifdef PORT
        ftCommonThrownKirbyStarSetStatus(catch_gobj);
        ftParamSetThrowParams(held_fp, fighter_gobj);
        held_fp->proc_physics = ftRemixDededeNSPSpatDeceleration;
#else
        RMX_CF(0x8014C508, void (*)(GObj *, GObj *, void *), ftCommonThrownKirbyStarSetStatus)(catch_gobj, fighter_gobj, held_fp);
        RMX_CF(0x800E80C4, void (*)(void *, GObj *, void *), ftParamSetThrowParams)(held_fp, fighter_gobj, held_fp);

        RMX_AM(RMX_FP_PTR, held_fp, 0x09E0, proc_physics) = spat_deceleration_;
#endif

        spit_vel.u = 0x43700000;
        neg_lr = (f32)(-RMX_AM(RMX_FP_S32, held_fp, 0x0044, lr));

        RMX_AM(RMX_FP_F32, held_fp, 0x0050, physics.vel_air.z) = 0.0F;
        RMX_AM(RMX_FP_F32, held_fp, 0x004C, physics.vel_air.y) = 0.0F;
        RMX_AM(RMX_FP_F32, held_fp, 0x0048, physics.vel_air.x) = neg_lr * spit_vel.f;

        return;
    }

    {
        Vec3f origin;
        volatile s32 unk1C;
        FTStruct *volatile sv_fp;
        GObj *volatile sv_g;
#ifdef PORT
        ub8 sv_smash = 2;
#endif

        origin.x = 0.0F;
        origin.y = 0.0F;
        origin.z = 0.0F;

        sv_g = fighter_gobj;
        sv_fp = fp;
#ifdef PORT
        /* is_smash (a2) is what 0x800EDF24 leaves: the N64 address of the last joint matrix its walk recomputes, else
         * this fighter's struct; 0x80178474 reads its low byte. Modelled from the N64 pool address a replay carries
         * (gmCollisionGetFighterPartsWorldPositionN64A2); without it 2, nonzero and not TRUE, as most spits. */
        {
            u32 a2;

            if ((ftManagerGetN64StructAddress(fp, &a2) != FALSE) &&
                (gmCollisionGetFighterPartsWorldPositionN64A2(RMX_AM(RMX_FP_PTR, fp, 0x0928, joints[16]), a2, &a2) != FALSE))
            {
                sv_smash = (u8)a2;
            }
        }
#endif
        gmCollisionGetFighterPartsWorldPosition(RMX_AM(RMX_FP_PTR, fp, 0x0928, joints[16]), &origin);
        fp = sv_fp;
        unk1C = 0;
#ifdef PORT
        itStarRodWeaponStarMakeWeapon(sv_g, &origin, sv_smash);
#else
        RMX_CF(0x80178474, void (*)(GObj *, Vec3f *), itStarRodWeaponStarMakeWeapon)(sv_g, &origin);
#endif
    }
}
