/* SRD twin of pc/callee/rmxDragonKingBallSpawn.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 93e3b11c26de89115018fe820c0bb0c7de5ea6082b3e66997b9f4ccdd1736218
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingNSP.dragon_ball_ (0x8057D8D8), rmxDragonKingNSPDragonBall from src/remix/verified/bulk040_dragonkingnsp.c.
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
#define RMX_FP_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U8(fp, off) (*(u8 *)((u8 *)(fp) + (off)))
#include "rmx.h"
#ifdef PORT
#include <string.h>
#include <ef/effect.h>
#include <ef/efmanager.h>
#include <gm/gmcollision.h>
extern f32 ftRemixSizeGetMultiplier(s32);
void rmxDragonKingBallSpawn(FTStruct *fp, EFDesc *desc, GObj **ball, void (*on_hit)(GObj *))
{
    if (fp->motion_vars.flags.flag0 == 1)
    {
        s32 offset[3];
        GObj *effect;

        effect = efManagerMakeEffectNoForce(desc);
#else
void rmxDragonKingNSPDragonBall(GObj *fighter_gobj, s32 a1)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) == 1)
    {
        volatile s32 saved_a0;
        volatile s32 saved_a1;
        s32 offset[3];
        volatile s32 saved_part0;
        GObj *effect;

        saved_a0 = (s32)fighter_gobj;
        saved_a1 = a1;

        effect = efManagerMakeEffectNoForce(((u8 *)RMX_VS(0x8012E1D4, dEFManagerPikachuUnkEffectDesc)));
#endif

        if (effect != NULL)
        {
#ifdef PORT
            EFStruct *effect_data = efGetStruct(effect);
            DObj *saved_part0 = DObjGetStruct(effect);
            DObj *joint;
            union { s32 i; f32 f; } scale;
            f32 final_scale;

            effect_data->effect_vars.unknown1.efvars_unk1_0x0 = 0x1D;
            joint = saved_part0->child;
#else
            void *effect_data = RMX_AM(RMX_FP_PTR, effect, 0x0084, user_data.p);
            void *joint;
            union { s32 i; f32 f; } scale;
            f32 final_scale;
            FTStruct *ffp;

            RMX_AM(RMX_FP_S32, effect_data, 0x0018, effect_vars.common.vel.x) = 0x1D;
            saved_part0 = (s32)RMX_AM(RMX_FP_PTR, effect, 0x0074, obj);
            joint = RMX_FP_PTR((void *)saved_part0, 0x0010);
#endif

            if ((fp->fkind == 8) || (fp->fkind == 48))
            {
                scale.i = 0x3F000000;
                offset[0] = 0x439B0000;
                offset[1] = 0;
                offset[2] = 0x42C80000;
            }
            else
            {
                scale.i = 0x3F400000;
                offset[0] = 0xC1F00000;
                offset[1] = 0;
                offset[2] = 0x437A0000;
            }

#ifdef PORT
            Vec3f position;
            final_scale = ftRemixSizeGetMultiplier(fp->player) * scale.f;
            effect_data->fighter_gobj = (GObj *)fp;
            joint->scale.vec.f.x = final_scale;
            joint->scale.vec.f.y = final_scale;
            joint->scale.vec.f.z = final_scale;
            *ball = effect;
            fp->proc_damage = on_hit;

            /* The donor uses float bit patterns for the three hand offsets. */
            memcpy(&position, offset, sizeof(offset));
            gmCollisionGetFighterPartsWorldPosition(fp->joints[16], &position);
            saved_part0->translate.vec.f = position;
#else
            final_scale = ((f32 *)RMX_RA(0x80504F54))[RMX_AM(RMX_FP_U8, fp, 0x000D, player)] * scale.f;

            ffp = ftGetStruct((GObj *)saved_a0);
            RMX_AM(RMX_FP_PTR, effect_data, 0x0004, fighter_gobj) = ffp;
            RMX_AM(RMX_FP_F32, joint, 0x0040, scale.vec.f.x) = final_scale;
            RMX_AM(RMX_FP_F32, joint, 0x0044, scale.vec.f.y) = final_scale;
            RMX_AM(RMX_FP_F32, joint, 0x0048, scale.vec.f.z) = final_scale;
            RMX_AM(RMX_FP_PTR, ffp, 0x0B20, status_vars.common.tarucann.tarucann_gobj) = effect;
            RMX_AM(RMX_FP_PTR, ffp, 0x09EC, proc_damage) = (void *)0x8057DAFC;

            gmCollisionGetFighterPartsWorldPosition(RMX_AM(RMX_FP_PTR, ffp, 0x0928, joints[16]), (Vec3f *)offset);

            RMX_FP_F32((void *)saved_part0, 0x001C) = *(f32 *)&offset[0];
            RMX_FP_F32((void *)saved_part0, 0x0020) = *(f32 *)&offset[1];
            RMX_FP_F32((void *)saved_part0, 0x0024) = *(f32 *)&offset[2];
#endif
        }

#ifdef PORT
        fp->motion_vars.flags.flag0 = 0;
#else
        (void)(*(volatile u8 *)((u8 *)fp + 0x018F));
        RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
#endif
    }
}
