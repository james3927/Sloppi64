/* SRD twin of src/remix/hook-parents/gcRunAll.c (written by make_twin.py).
 * source-sha256-lf: 966ad2dc6035025be1da8ffb8533f5764b2b6db59ac48fe1180063bdf9b26be9
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_gcRunAll -> BSR's gcRunAll through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* sys/objman.c with Zoom.objects_update (SpecialZoom.asm) folded in
 * before the first run-status store. A skipped frame leaves the current
 * object, process and run status alone. */
#include <ssb_types.h>
#include <sc/scene.h>
#include "rmx.h"

extern u32 sGCRunStatus;
extern GObjProcess *sGCProcessQueue[6];

extern s32 rmxEntrySpecialZoom[];
extern s32 RMX_XN(rmxEntryCameraMode)[];
extern s32 rmxZoomTimer;
extern GObj *rmxZoomBackgroundObject;
extern void rmxEndZoom(void);

/* On skipped frames the camera and zoom background can still advance. */
static void rmxUpdateZoomFrame(s32 scene)
{
    if (scene == nSCKind1PTrainingMode || gSCManagerBattleState->game_status < nSCBattleGameStatusPause)
    {
        if (scene == nSCKind1PTrainingMode ||
            (rmxEntryCameraMode[1] == 0 && gGMCameraStruct.func_camera != gmCameraMapZoomFuncCamera))
        {
            gmCameraRunFuncCamera(gGMCameraGObj);
        }
        if (--rmxZoomTimer == 0)
        {
            rmxEndZoom();
        }
    }

    if (rmxZoomBackgroundObject != NULL && (dSYTaskmanUpdateCount & 1))
    {
        gcPlayAnimAll(rmxZoomBackgroundObject);
    }
}

void rmxHP_gcRunAll(void)
{
    s32 i;
    GObj *gobj;
    GObjProcess *process;
    s32 scene;

    /* Only a positive battle zoom throttles the queues. The sixteenth
     * frame runs the original update without ticking the zoom timer. */
    if (rmxEntrySpecialZoom[1] != 0)
    {
        scene = gSCManagerSceneData.scene_curr;
        if (scene != nSCKindVSBattle && scene != nSCKind1PTrainingMode &&
            scene != 0x77 && scene != nSCKindTitle)
        {
            rmxZoomTimer = 0;
        }
        else if (rmxZoomTimer > 0 && (dSYTaskmanUpdateCount & 0xF))
        {
            rmxUpdateZoomFrame(scene);
            return;
        }
    }

    sGCRunStatus = nGCRunStatusDefault;
    gGCCurrentCommon = NULL;
    gGCCurrentProcess = NULL;

    for (i = 0; i < ARRAY_COUNT(gGCCommonLinks); i++)
    {
        gobj = gGCCommonLinks[i];
        while (gobj != NULL)
        {
            if (!(gobj->flags & GOBJ_FLAG_NORUN) && gobj->func_run != NULL)
            {
                gobj = gcRunGObj(gobj);
            }
            else
            {
                gobj = gobj->link_next;
            }
        }
    }
    for (i = ARRAY_COUNT(sGCProcessQueue) - 1; i >= 0; i--)
    {
        process = sGCProcessQueue[i];
        while (process != NULL)
        {
            if (process->is_paused == FALSE)
            {
                process = gcRunGObjProcess(process);
            }
            else
            {
                process = process->priority_next;
            }
        }
    }
}
