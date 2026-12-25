/* SRD twin of src/remix/hook-parents/ftParamUpdateAnimKeys.c (written by make_twin.py).
 * source-sha256-lf: 5760c1d53c0cde21af0248c745339ca1fa53f3b5dde82e5669667abef4a831e6
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamUpdateAnimKeys -> BSR's ftParamUpdateAnimKeys through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamUpdateAnimKeys (ovl2 0x800E82B8, ROM 0x063AB8, 608 bytes).
// Folds:
//   0x800E83D8  Slippy.hips_y_translation_ (j 0x80577890, 108 bytes; delay slot move a0, s1 unchanged):
//               when fp->fkind == SLIPPY (0x43) and joint == fp->joints[4] (0x8F8, nFTPartsJointYRotN), selects Y-translation
//               multiplier from Slippy.hip_translation_menu_table (status_id & 0x10000) or
//               Slippy.hip_translation_table and calls Slippy.animate_part_y_multiplier_(joint, mult)
//               instead of gcPlayDObjAnimJoint(joint).
#include <ft/fighter.h>
#include "rmx.h"

extern void gcParseDObjAnimJoint(DObj *dobj);
extern void ftAnimParseDObjFigatree(DObj *dobj);
extern void lbCommonPlayTranslateScaledDObjAnim(DObj *dobj, Vec3f *scale);
extern void gcPlayDObjAnimJoint(DObj *dobj);
extern void gcParseMObjMatAnimJoint(MObj *mobj);
extern void gcPlayMObjMatAnim(MObj *mobj);

extern u32 rmxSlippyHipTranslationTable[];      // Slippy.hip_translation_table
extern u32 rmxSlippyHipTranslationMenuTable[];  // Slippy.hip_translation_menu_table
extern void rmxSlippyAnimatePartYMultiplier(DObj *dobj, u32 mult); // Slippy.animate_part_y_multiplier_

// 0x800E82B8
void rmxHP_ftParamUpdateAnimKeys(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    DObj **p_joint = &fp->joints[nFTPartsJointTopN];
    DObj *joint;
    MObj *mobj;
    FTParts *parts;
    f32 anim_wait_bak;
    s32 i;

    if (fp->motion_id != -2)
    {
        if (fp->is_have_translate_scale)
        {
            Vec3f *translate_scales = RMX_RT(Vec3f *, fp->attr->translate_scales);

            for (i = 0; i < ARRAY_COUNT(fp->joints); i++, p_joint++, translate_scales++)
            {
                joint = *p_joint;

                if (joint != NULL)
                {
                    if (fp->anim_desc.flags.is_anim_joint)
                    {
                        gcParseDObjAnimJoint(joint);
                    }
                    else ftAnimParseDObjFigatree(joint);

                    lbCommonPlayTranslateScaledDObjAnim(joint, translate_scales);

                    mobj = joint->mobj;

                    while (mobj != NULL)
                    {
                        gcParseMObjMatAnimJoint(mobj);
                        gcPlayMObjMatAnim(mobj);

                        mobj = mobj->next;
                    }
                }
            }
        }
        else for (i = 0; i < ARRAY_COUNT(fp->joints); i++, p_joint++)
        {
            joint = *p_joint;

            if (joint != NULL)
            {
                if (fp->anim_desc.flags.is_anim_joint)
                {
                    gcParseDObjAnimJoint(joint);
                }
                else ftAnimParseDObjFigatree(joint);

                // Slippy.hips_y_translation_ (j 0x80577890 @ 0x800E83D8)
                if ((fp->fkind == 0x43) && (joint == fp->joints[4]))
                {
                    u32 status_id = fp->status_id;
                    u32 *table;
                    if ((status_id & 0x10000) == 0x10000)
                    {
                        status_id &= 0xFFFF;
                        table = rmxSlippyHipTranslationMenuTable;
                    }
                    else
                    {
                        table = rmxSlippyHipTranslationTable;
                    }
                    rmxSlippyAnimatePartYMultiplier(joint, table[status_id]);
                }
                else
                {
                    gcPlayDObjAnimJoint(joint);
                }

                mobj = joint->mobj;

                while (mobj != NULL)
                {
                    gcParseMObjMatAnimJoint(mobj);
                    gcPlayMObjMatAnim(mobj);

                    mobj = mobj->next;
                }
            }
        }
    }
    else if (fp->is_have_translate_scale)
    {
        Vec3f *translate_scales = RMX_RT(Vec3f *, fp->attr->translate_scales);

        for (i = 0; i < ARRAY_COUNT(fp->joints); i++, p_joint++, translate_scales++)
        {
            joint = *p_joint;

            if (joint != NULL)
            {
                parts = ftGetParts(joint);

                if ((parts != NULL) && (parts->is_have_anim != FALSE))
                {
                    anim_wait_bak = joint->anim_wait;

                    joint->anim_wait = AOBJ_ANIM_END;

                    lbCommonPlayTranslateScaledDObjAnim(joint, translate_scales);

                    joint->anim_wait = anim_wait_bak;
                }
            }
        }
    }
    else for (i = 0; i < ARRAY_COUNT(fp->joints); i++, p_joint++)
    {
        joint = *p_joint;

        if (joint != NULL)
        {
            parts = ftGetParts(joint);

            if ((parts != NULL) && (parts->is_have_anim != FALSE))
            {
                anim_wait_bak = joint->anim_wait;

                joint->anim_wait = AOBJ_ANIM_END;

                gcPlayDObjAnimJoint(joint);

                joint->anim_wait = anim_wait_bak;
            }
        }
    }
}
