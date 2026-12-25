/* SRD twin of src/remix/hook-parents/ftParamResetModelPartAll.c (written by make_twin.py).
 * source-sha256-lf: 3085022a743f42f49710b805207c3e97b5963a4a392677cc63cb955086dffcf7
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamResetModelPartAll -> BSR's ftParamResetModelPartAll through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamResetModelPartAll (ovl2, 556 bytes; folds KirbyHats.use_extended_special_parts_copy_ + use_extended_special_parts_)
#include <ft/fighter.h>
#define RMX_MPR_HEADER
#include "rmx.h"

#define RMX_FTKIND_JKIRBY       0x30
#define RMX_HAT_PART_INDEX      2
#define RMX_HAT_FIRST_ADDED     0x0F
#define RMX_HAT_FILE_PTR_OFF    0x1D810

#ifndef PORT
extern FTData *dFTManagerDataFiles[];
extern s32 rmxKirbyHatsExtendedSpecialParts[];      // KirbyHats.extended_special_parts
extern FTModelPart rmxKirbyHatsTempSpecialParts;    // KirbyHats.temp_special_parts

static Gfx* rmxHP_ftParamResetModelPartAllExtended(FTStruct *fp, FTModelPartDesc *desc, s32 hat_id, FTModelPart *temp, u32 base_stride, s32 *ext_file_idx)
{
    s32 *entry;
    s32 *ov;
    sb32 is_lo;
    s32 base;
    u8 *file;

    if (desc == NULL)
    {
        return NULL;
    }
    if ((fp->fkind != nFTKindKirby) && (fp->fkind != RMX_FTKIND_JKIRBY))
    {
        return NULL;
    }
    if ((u32)hat_id < RMX_HAT_FIRST_ADDED)
    {
        return NULL;
    }
    hat_id -= RMX_HAT_FIRST_ADDED;
    entry = (s32*)((u8*)rmxKirbyHatsExtendedSpecialParts + (hat_id << 5));
    is_lo = ((fp->detail_curr - 1) != 0) ? TRUE : FALSE;
    base = entry[0];

    if (base >= 0)
    {
        u32 off = base_stride * (u32)base;
        FTModelPart *src;

        if (is_lo)
        {
            off += 0x14;
        }
        src = (FTModelPart*)((u8*)desc + off);
        temp->dl = src->dl;
        temp->mobjsubs = src->mobjsubs;
        temp->costume_matanim_joints = src->costume_matanim_joints;
        temp->main_matanim_joints = src->main_matanim_joints;
    }
    {
        u32 ov_off = 0;
        s32 file_idx = *(s32*)((u8*)ext_file_idx + (hat_id << 5));

        if (is_lo)
        {
            ov_off = 12;
        }
        ov = (s32*)((u8*)(entry + 1) + ov_off);
        file = *(u8**)((u8*)*dFTManagerDataFiles[fp->fkind]->p_file_model + RMX_HAT_FILE_PTR_OFF + ((file_idx != 0) ? 4 : 0));
    }

    if (ov[0] != -1)
    {
        temp->dl = (Gfx*)(file + ov[0]);
    }
    if (ov[1] != -1)
    {
        temp->mobjsubs = (MObjSub**)(file + ov[1]);
    }
    if (ov[2] != -1)
    {
        temp->costume_matanim_joints = (AObjEvent32**)(file + ov[2]);
    }
    return (Gfx*)(file + ov[0]);
}

#endif
void rmxHP_ftParamResetModelPartAll(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    FTCommonPartContainer *commonparts_container;
    FTModelPart *modelpart;
    FTModelPartStatus *modelpart_status;
    FTParts *parts;
    DObj *joint;
    s32 detail_id;
    AObjEvent32 **costume_matanim_joints;
    MObjSub **mobjsubs;
    s32 i;

    commonparts_container = RMX_MPR_COMMON();

    for (i = 0; i < ARRAY_COUNT(fp->joints) - nFTPartsJointCommonStart; i++)
    {
        joint = fp->joints[i + nFTPartsJointCommonStart];

        if (joint != NULL)
        {
            modelpart_status = &fp->modelpart_status[i];

            if (modelpart_status->modelpart_id_curr != modelpart_status->modelpart_id_base)
            {
                modelpart_status->modelpart_id_curr = modelpart_status->modelpart_id_base;

                gcRemoveMObjAll(joint);

                if (modelpart_status->modelpart_id_curr == -1)
                {
                    joint->dl = NULL;
                }
                else
                {
                    parts = ftGetParts(joint);

                    if (RMX_MPR_DESC() != NULL)
                    {
#ifndef PORT
                        Gfx *custom_dl = NULL;

                        if (i == RMX_HAT_PART_INDEX)
                        {
                            custom_dl = rmxHP_ftParamResetModelPartAllExtended(fp, attr->modelparts_container->modelparts_desc[i], modelpart_status->modelpart_id_curr, &rmxKirbyHatsTempSpecialParts, 0x28, rmxKirbyHatsExtendedSpecialParts + 7);
                        }
                        if (custom_dl != NULL)
                        {
                            modelpart = &rmxKirbyHatsTempSpecialParts;
                            joint->dl = custom_dl;
                        }
                        else
#endif
                        {
                            modelpart = RMX_MPR_PART();
                            joint->dl = RMX_MPR_DL();
                        }

                        lbCommonAddMObjForFighterPartsDObj(joint, RMX_MPR_SUBS(), RMX_MPR_COSTUME(), RMX_MPR_MAIN(), fp->costume);

                        parts->flags = modelpart->flags;
                    }
                    else
                    {
                        if ((fp->detail_curr == nFTPartsDetailHigh) || (RMX_MPR_LOW_MISSING()))
                        {
                            detail_id = 0;
                        }
                        else detail_id = 1;

                        joint->dl = RMX_MPR_COMMON_DL();

                        if (RMX_MPR_MOBJS() != NULL)
                        {
                            mobjsubs = RMX_MPR_MOBJS_AT();
                        }
                        else mobjsubs = NULL;

                        if (RMX_MPR_COSTUMES() != NULL)
                        {
                            costume_matanim_joints = RMX_MPR_COSTUMES_AT();
                        }
                        else costume_matanim_joints = NULL;

                        lbCommonAddMObjForFighterPartsDObj(joint, mobjsubs, costume_matanim_joints, NULL, fp->costume);

                        parts->flags = commonparts_container->commonparts[detail_id].flags;
                    }
                }
            }
        }
    }
    fp->is_modelpart_modify = FALSE;
}
