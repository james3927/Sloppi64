/* SRD twin of src/remix/hook-parents/ftParamSetModelPartDetailAll.c (written by make_twin.py).
 * source-sha256-lf: e8d84d1bb1c69c1e1b70dc394bc9632b81033cdb65df703d03597aa6058f67eb
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamSetModelPartDetailAll -> BSR's ftParamSetModelPartDetailAll through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamSetModelPartDetailAll (vanilla 0x800E9198, ovl2, ROM 0x064998, 176 bytes).
// Folded Remix 2.0.1 patch:
//   0x800E91C0  Costumes.force_hi_lo_poly_._swap (src/Costumes.asm:1200, fragment 0x805283B4, 108 B):
//               overrides detail from Toggles.entry_model_display (+4) and per-port Costumes.model_display_for_port
//               outside scenes 0x1B..0x2E, 0x3C, 0x3D.
#include <ft/fighter.h>
#include <it/item.h>
#include <sc/scene.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

extern void ftParamSetModelPartID(GObj *fighter_gobj, s32 joint_id, s32 modelpart_id);
extern void ftParamInitTexturePartAll(GObj *fighter_gobj);
extern u32 rmxToggleModelDisplay[];

void rmxHP_ftParamSetModelPartDetailAll(GObj *fighter_gobj, u8 detail)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 i;
    u32 d = detail;
    u8 sc = gSCManagerSceneData.scene_curr;

    if ((sc != 0x3C) && (sc != 0x3D) && ((sc < 0x1B) || (sc >= 0x2F)))
    {
        volatile u32 *toggle_base = rmxToggleModelDisplay;
        u32 global_val = toggle_base[1];
        u32 port_val;

        if (global_val != 0)
        {
            d = global_val;
        }
        port_val = RMX_MODEL_DISPLAY(RMX_RA(0x80528334), fp->player);
        if (port_val != 0)
        {
            d = port_val;
        }
    }

    if (d != fp->detail_curr)
    {
        fp->detail_curr = d;

        for (i = nFTPartsJointCommonStart; i < ARRAY_COUNT(fp->joints); i++)
        {
            DObj *joint = fp->joints[i];

            if (joint != NULL)
            {
                s32 modelpart_id = fp->modelpart_status[i - nFTPartsJointCommonStart].modelpart_id_curr;

                if (modelpart_id == -1)
                {
                    continue;
                }
                else
                {
                    fp->modelpart_status[i - nFTPartsJointCommonStart].modelpart_id_curr = -1;

                    ftParamSetModelPartID(fighter_gobj, i, modelpart_id);
                }
            }
        }
        ftParamInitTexturePartAll(fighter_gobj);
    }
}
