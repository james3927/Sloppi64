/* SRD twin of src/remix/hook-parents/ftSamusSpecialLwProcPhysics.c (written by make_twin.py).
 * source-sha256-lf: 0e63319587a26cfba8a818381e3d71bc67390c1db1184203fbd4abd2814db222
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialLwProcPhysics -> BSR's ftSamusSpecialLwProcPhysics through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftSamusSpecialLwProcPhysics (vanilla 0x8015DFE4, ovl3, ROM 0x0D8A24, 108 bytes).
// Vanilla body from ref/ssb-decomp-re ftsamusspeciallw.c with one Remix 2.0.1 patch (fragment 0x8054833C, `j` at
// 0x8015E020 replacing the `jal ftPhysicsSetGroundVelStickRange`). Live-in: a3 = fp (also a0).
#include <ft/fighter.h>
#include <ft/ftchar/ftsamus/ftsamus.h>
#include "rmx.h"

#define RMX_FKIND_DSAMUS          0x22
#define RMX_DSAMUS_BOMB_VEL_MUL   0.625F   // `lui a1, 0x3F20`
#define RMX_DSAMUS_BOMB_TRACTION  10.0F    // `lui a2, 0x4120`

void rmxHP_ftSamusSpecialLwProcPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    if (fp->motion_vars.flags.flag3 != FALSE)
    {
        // DSamusDSP.ground_x_physics_patch_ (DSamusSpecial.asm:820)
        if (fp->fkind == RMX_FKIND_DSAMUS)
        {
            ftPhysicsSetGroundVelStickRange(fp, RMX_DSAMUS_BOMB_VEL_MUL, RMX_DSAMUS_BOMB_TRACTION);
        }
        else ftPhysicsSetGroundVelStickRange(fp, attr->walk_speed_mul * FTSAMUS_BOMB_DRIFT, attr->traction);

        ftPhysicsSetGroundVelTransferAir(fighter_gobj);
    }
    else ftPhysicsApplyGroundVelFriction(fighter_gobj);
}
