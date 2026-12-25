/* SRD twin of src/remix/hook-parents/ftCommonAppearProcPhysics.c (written by make_twin.py).
 * source-sha256-lf: c798150c333da621514a7fc9309f6da8289fb07a3364ff0765831e57014f2a0e
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAppearProcPhysics -> BSR's ftCommonAppearProcPhysics through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonAppearProcPhysics (LLM trial draft)
#include <ft/fighter.h>
#include <gr/ground.h>
#include <sc/scene.h>


// Hook parent: ftCommonAppearProcPhysics (0x8013DB2C). Folds Size.entry.animation_ (site 0x8013DB2C, fragment 0x805064E4).
#include <ft/fighter.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

#define RMX_FTKIND_MARIO 0x00
#define RMX_FTKIND_LUIGI 0x04
#define RMX_FTKIND_DRM   0x20
#define RMX_FTKIND_DRL   0x4B
#define RMX_FTKIND_JMARIO 0x2A
#define RMX_FTKIND_JLUIGI 0x2B
#define RMX_FTKIND_METAL  0x0D
#define RMX_FTKIND_MLUIGI 0x45
#define RMX_FTKIND_CONKER 0x38

// 0x8013DB2C
void rmxHP_ftCommonAppearProcPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    DObj *topn_joint = fp->joints[nFTPartsJointTopN];
    DObj *transn_joint = fp->joints[nFTPartsJointTransN];
    s32 fkind = fp->fkind;

    if ((fkind == RMX_FTKIND_MARIO) || (fkind == RMX_FTKIND_LUIGI) ||
        (fkind == RMX_FTKIND_DRM)   || (fkind == RMX_FTKIND_DRL)   ||
        (fkind == RMX_FTKIND_JMARIO)|| (fkind == RMX_FTKIND_JLUIGI)||
        (fkind == RMX_FTKIND_METAL) || (fkind == RMX_FTKIND_MLUIGI)||
        (fkind == RMX_FTKIND_CONKER))
    {
        RMX_LH(f32, rmxSizeMultiplierTable, 0x80504F54);
        f32 multiplier = rmxSizeMultiplierTable[fp->player];
        transn_joint->translate.vec.f.x *= multiplier;
        transn_joint->translate.vec.f.y *= multiplier;
        transn_joint->translate.vec.f.z *= multiplier;
    }

    topn_joint->translate.vec.f.y = fp->entry_pos.y + transn_joint->translate.vec.f.y;

    if (fp->status_vars.common.entry.is_rotate != FALSE)
    {
        topn_joint->translate.vec.f.x = fp->entry_pos.x - transn_joint->translate.vec.f.x;
        topn_joint->translate.vec.f.z = fp->entry_pos.z - transn_joint->translate.vec.f.z;

        topn_joint->rotate.vec.f.y = F_CST_DTOR32(180.0F);
    }
    else
    {
        topn_joint->translate.vec.f.x = fp->entry_pos.x + transn_joint->translate.vec.f.x;
        topn_joint->translate.vec.f.z = fp->entry_pos.z + transn_joint->translate.vec.f.z;
    }
}
