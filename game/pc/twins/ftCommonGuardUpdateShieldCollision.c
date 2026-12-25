/* SRD twin of src/remix/hook-parents/ftCommonGuardUpdateShieldCollision.c (written by make_twin.py).
 * source-sha256-lf: 838b0ec8af19fd5273c221f24d7a32f1f3daca6fad9f6f0dc4548f2ca543f5e7
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonGuardUpdateShieldCollision -> BSR's ftCommonGuardUpdateShieldCollision through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonGuardUpdateShieldCollision (0x80148408). Vanilla body from ref/ssb-decomp-re with YoshiShared.yoshi_shield_fix_3 folded in.
#define RMX_IS_YOSHI(k) (((k) == nFTKindYoshi) || ((k) == 0x31))   // 0x31: the Remix Yoshi
#include <ft/fighter.h>
#include <it/item.h>
#include <ef/effect.h>
#include <gm/gmcollision.h>
#include <ft/ftcommondata.h>
#include "rmx.h"

void rmxHP_ftCommonGuardUpdateShieldCollision(FTStruct *fp)
{
    Vec3f *scale = &fp->joints[nFTPartsJointYRotN]->scale.vec.f;
    f32 scale_final;
    f32 scale_mul;

    if (RMX_IS_YOSHI(fp->fkind))
    {
        scale_mul = 1.0F;
    }
    else scale_mul = fp->shield_health / FTCOMMON_GUARD_SIZE_HEALTH_DIV;

    scale_final =
    (
        (
            (FTCOMMON_GUARD_SIZE_SCALE_MUL_INIT * scale_mul) +
            FTCOMMON_GUARD_SIZE_SCALE_MUL_ADD
        ) * fp->attr->shield_size
    ) / FTCOMMON_GUARD_SIZE_SCALE_MUL_DIV;

    scale->x = scale->y = scale->z = scale_final;
}
