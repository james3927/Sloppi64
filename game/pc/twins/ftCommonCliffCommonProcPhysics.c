/* SRD twin of src/remix/hook-parents/ftCommonCliffCommonProcPhysics.c (written by make_twin.py).
 * source-sha256-lf: cfe71d473e5082caeb566f2562c92ca6b10abd23848bc4cff8dfa8ac6daf6c58
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonCliffCommonProcPhysics -> BSR's ftCommonCliffCommonProcPhysics through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include <mp/map.h>
#include "rmx.h"

void rmxHP_ftCommonCliffCommonProcPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    DObj *topn_joint, *transn_joint;
    Vec3f vel;
    u8 yakumono_id;

    /* Hazards.platform_despawn_crash_fix reads the cliff ID in the delay slot.
     * The last lui into v1 is dead on both the fall and joint-load paths. */
    yakumono_id = gMPCollisionVertexInfo->vertex_info[fp->coll_data.cliff_id].yakumono_id;
    if (gMPCollisionYakumonoDObjs->dobjs[yakumono_id]->user_data.s >= nMPYakumonoStatusOff)
    {
        ftCommonFallSetStatus(fp->fighter_gobj);
        return;
    }
    topn_joint = fp->joints[nFTPartsJointTopN];
    transn_joint = fp->joints[nFTPartsJointTransN];

    if (fp->lr == +1)
    {
        mpCollisionGetFloorEdgeL(fp->coll_data.cliff_id, &vel);
    }
    else
    {
        mpCollisionGetFloorEdgeR(fp->coll_data.cliff_id, &vel);
    }

    topn_joint->translate.vec.f.x = ((transn_joint->translate.vec.f.z * fp->lr * topn_joint->scale.vec.f.x) + vel.x);
    topn_joint->translate.vec.f.y = ((transn_joint->translate.vec.f.y * topn_joint->scale.vec.f.y) + vel.y);
}
