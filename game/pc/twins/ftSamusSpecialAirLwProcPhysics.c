/* SRD twin of src/remix/hook-parents/ftSamusSpecialAirLwProcPhysics.c (written by make_twin.py).
 * source-sha256-lf: a7f1899a70456025cc14be5dd5f4f0f09ebd01f675fae22e1a946351a37249df
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialAirLwProcPhysics -> BSR's ftSamusSpecialAirLwProcPhysics through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftSamusSpecialAirLwProcPhysics (vanilla 0x8015E050, ovl3, ROM 0x0D8A90, 152 bytes).
// Vanilla body from ref/ssb-decomp-re ftsamusspeciallw.c with one Remix 2.0.1 patch (fragment 0x8054837C, `j` at
// 0x8015E0C0 replacing the `jal ftPhysicsClampAirVelXStickRange`). Live-in: a0 = fp.
#include <ft/fighter.h>
#include <ft/ftchar/ftsamus/ftsamus.h>
#include "rmx.h"

#define RMX_FKIND_DSAMUS        0x22
#define RMX_DSAMUS_BOMB_ACCEL   0.1875F   // `lui a2, 0x3E40`

void rmxHP_ftSamusSpecialAirLwProcPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    ftPhysicsApplyGravityDefault(fp, attr);

    if (ftPhysicsCheckClampAirVelXDec(fp, attr->air_speed_max_x * FTSAMUS_BOMB_DRIFT) == FALSE)
    {
        // DSamusDSP.air_x_physics_patch_ (DSamusSpecial.asm:865): Dark Samus drifts with her own acceleration
        ftPhysicsClampAirVelXStickRange(fp, FTPHYSICS_AIRDRIFT_CLAMP_RANGE_MIN,
            (fp->fkind == RMX_FKIND_DSAMUS) ? RMX_DSAMUS_BOMB_ACCEL : attr->air_accel * FTSAMUS_BOMB_DRIFT,
            attr->air_speed_max_x * FTSAMUS_BOMB_DRIFT);
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }
}
