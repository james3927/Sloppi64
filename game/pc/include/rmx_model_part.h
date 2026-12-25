/* The N64 return-address shim calls a tail in the original parent. Finish
 * its work here with native asset tokens and the current fighter costume.
 * BSR keeps the extended part scratch per player and detail level. */
#ifdef PORT
#include <ft/ftremix/ftremixhooks.h>
#include <ft/ftremix/ftremixparamhooks.h>

static inline void srdModelPartTail(FTStruct *fp, DObj *joint, FTModelPart *part)
{
    lbCommonAddMObjForFighterPartsDObj(joint, FTMODELPART_GET_MOBJSUBS(part),
        FTMODELPART_GET_COSTUME_MATANIM_JOINTS(part),
        FTMODELPART_GET_MAIN_MATANIM_JOINTS(part), fp->costume);
    ftGetParts(joint)->flags = part->flags;
    fp->is_modelpart_modify = TRUE;
}

/* Remix scripts send SetModelPartID on joint 0 too (fkind 72, motion 148). On the N64 the status
 * index -4 reads a byte of joints[34], NULL for those fighters, so the compare sees 0. Read the
 * same 0 here from scratch instead of out of bounds (UBSan in the set2_171/252/49 references). */
static inline FTModelPartStatus *srdModelPartStatus(FTStruct *fp, s32 joint_id)
{
    static FTModelPartStatus below_common;

    if (joint_id < nFTPartsJointCommonStart)
    {
        below_common.modelpart_id_base = below_common.modelpart_id_curr = 0;
        return &below_common;
    }
    return &fp->modelpart_status[joint_id - nFTPartsJointCommonStart];
}

#define RMX_MPID_STATUS() srdModelPartStatus(fp, joint_id)
#define RMX_MPID_DESC() FTMODELPARTCONTAINER_GET_DESC((FTModelPartContainer *)PORT_RESOLVE(fp->attr->modelparts_container), joint_id - nFTPartsJointCommonStart)
#define RMX_MPID_GUN() ftRemixKirbyGunPartDesc(fp, joint_id, desc)
#define RMX_MPID_PART() ftRemixKirbyHatModelPart(fp, joint_id, modelpart_id, desc, fp->detail_curr - nFTPartsDetailStart)
#define RMX_MPID_DL() FTMODELPART_GET_DL(modelpart)
#define RMX_MPID_TAIL() srdModelPartTail(fp, joint, modelpart)
#define RMX_MPID_COMMON() ((FTCommonPartContainer *)PORT_RESOLVE(fp->attr->commonparts_container))
#define RMX_MPID_LOW_MISSING() PORT_REF_IS_NULL(FTPARTS_GET_DOBJDESC(&commonparts_container->commonparts[1])[joint_id - nFTPartsJointCommonStart].dl)
#define RMX_MPID_COMMON_DL() PORT_RESOLVE_GFX(FTPARTS_GET_DOBJDESC(&commonparts_container->commonparts[detail_id])[joint_id - nFTPartsJointCommonStart].dl)
#define RMX_MPID_MOBJS_AT() ((MObjSub **)PORT_RESOLVE_ARRAY(FTPARTS_GET_MOBJSUBS(&commonparts_container->commonparts[detail_id]), joint_id - nFTPartsJointCommonStart))
#define RMX_MPID_MOBJS() FTPARTS_GET_MOBJSUBS(&commonparts_container->commonparts[detail_id])
#define RMX_MPID_COSTUMES_AT() ((AObjEvent32 **)PORT_RESOLVE_ARRAY(FTPARTS_GET_COSTUME_MATANIM_JOINTS(&commonparts_container->commonparts[detail_id]), joint_id - nFTPartsJointCommonStart))
#define RMX_MPID_COSTUMES() FTPARTS_GET_COSTUME_MATANIM_JOINTS(&commonparts_container->commonparts[detail_id])
#else /* IDO */
#define RMX_MPID_STATUS() &fp->modelpart_status[joint_id - nFTPartsJointCommonStart]
#define RMX_MPID_DESC() fp->attr->modelparts_container->modelparts_desc[joint_id - nFTPartsJointCommonStart]
#define RMX_MPID_GUN() rmxHP_ftParamSetModelPartIDGun(fp, desc)
#define RMX_MPID_PART() &desc->modelparts[modelpart_id][fp->detail_curr - nFTPartsDetailStart]
#define RMX_MPID_DL() modelpart->dl
#define RMX_MPID_TAIL() ((RMXHPAddMObjTail)rmxHPModelPartIDCallCode)( joint, modelpart->mobjsubs, modelpart->costume_matanim_joints, modelpart->main_matanim_joints, modelpart )
#define RMX_MPID_COMMON() fp->attr->commonparts_container
#define RMX_MPID_LOW_MISSING() commonparts_container->commonparts[1].dobjdesc[joint_id - nFTPartsJointCommonStart].dl == NULL
#define RMX_MPID_COMMON_DL() commonparts_container->commonparts[detail_id].dobjdesc[joint_id - nFTPartsJointCommonStart].dl
#define RMX_MPID_MOBJS_AT() commonparts_container->commonparts[detail_id].p_mobjsubs[joint_id - nFTPartsJointCommonStart]
#define RMX_MPID_MOBJS() commonparts_container->commonparts[detail_id].p_mobjsubs
#define RMX_MPID_COSTUMES_AT() commonparts_container->commonparts[detail_id].p_costume_matanim_joints[joint_id - nFTPartsJointCommonStart]
#define RMX_MPID_COSTUMES() commonparts_container->commonparts[detail_id].p_costume_matanim_joints
#endif
