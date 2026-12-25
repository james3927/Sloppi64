/* SRD twin of src/remix/hook-parents/grDisplayMakeGeometryLayer.c (written by make_twin.py).
 * source-sha256-lf: 4432c4f43baacbeaee541b3f6a925c7de81d1629d2e52fb15762eb1aaa38d7c7
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_grDisplayMakeGeometryLayer -> BSR's grDisplayMakeGeometryLayer through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: grDisplayMakeGeometryLayer (0x8010547C). Folds Hazards.platform_movement_ (site 0x801055A8,
// fragment 0x8048B9D8).
#include <gr/ground.h>
#include <sc/scene.h>
#include "rmx.h"

extern GRDisplayDesc dGRDisplayDescs[];

extern u32 rmxToggleEntryHazardMode[];  // Toggles.entry_hazard_mode; [1] = value
extern u32 rmxStagesDontFreezeStage;    // Stages.dont_freeze_stage

// 0x8010547C
GObj* rmxHP_grDisplayMakeGeometryLayer(MPGroundDesc *gr_desc, s32 gr_desc_id, DObj **dobjs)
{
    GObj *ground_gobj;
    void (*proc_display)(GObj*);
    u8 scene;
    s32 gkind;
    u32 mode;
    u32 is_frozen;

    if (RMX_RT(DObjDesc *, gr_desc->dobjdesc) == NULL)
    {
        return NULL;
    }
    ground_gobj = gcMakeGObjSPAfter(nGCCommonKindGroundDisplay, NULL, nGCCommonLinkIDGroundDisplay, GOBJ_PRIORITY_DEFAULT);

    if (gMPCollisionGroundData->layer_mask & (1 << gr_desc_id))
    {
        proc_display = dGRDisplayDescs[gr_desc_id].sec_proc_display;
    }
    else proc_display = dGRDisplayDescs[gr_desc_id].pri_proc_display;

    gcAddGObjDisplay(ground_gobj, proc_display, dGRDisplayDescs[gr_desc_id].dl_link, GOBJ_PRIORITY_DEFAULT, ~0);
    gcSetupCustomDObjs(ground_gobj, RMX_RT(DObjDesc *, gr_desc->dobjdesc), dobjs, nGCMatrixKindTraRotRpyRSca, nGCMatrixKindNull, nGCMatrixKindNull);

    if (RMX_RT(MObjSub ***, gr_desc->p_mobjsubs) != NULL)
    {
        gcAddMObjAll(ground_gobj, RMX_RT(MObjSub ***, gr_desc->p_mobjsubs));
    }
    if ((RMX_RT(AObjEvent32 **, gr_desc->anim_joints) != NULL) || (RMX_RT(AObjEvent32 ***, gr_desc->p_matanim_joints) != NULL))
    {
        gcAddAnimAll(ground_gobj, RMX_RT(AObjEvent32 **, gr_desc->anim_joints), RMX_RT(AObjEvent32 ***, gr_desc->p_matanim_joints), 0.0F);
        // Hazards.platform_movement_: VS (0x16) and training (0x36) can freeze a stage's moving platforms
        is_frozen = FALSE;
        scene = gSCManagerSceneData.scene_curr;

        if ((scene == 0x16) || (scene == 0x36))
        {
            mode = rmxToggleEntryHazardMode[1];
            gkind = gSCManagerBattleState->gkind;

            // written as the fragment tests them: subtract the stage id, branch on zero
            if (!(gkind - 0x49) || !(gkind - 0x2E) || !(gkind - 0xA7))
            {
                is_frozen = mode & 1;
            }
            else if (rmxStagesDontFreezeStage == 0)
            {
                is_frozen = mode >> 1;
            }
        }
        if (is_frozen == 0)
        {
            gcAddGObjProcess(ground_gobj, dGRDisplayDescs[gr_desc_id].proc_update, nGCProcessKindFunc, 4);
        }
        gcPlayAnimAll(ground_gobj);
    }
    else if (gr_desc_id == 1)
    {
        gcAddGObjProcess(ground_gobj, mpCollisionAdvanceUpdateTic, nGCProcessKindFunc, 4);
    }
    grDisplayDObjSetNoAnimXObj(ground_gobj, RMX_RT(DObjDesc *, gr_desc->dobjdesc));

    return ground_gobj;
}
