/* SRD twin of src/remix/hook-parents/ftKirbyCopyNessSpecialNProcAccessory.c (written by make_twin.py).
 * source-sha256-lf: c72cfd6b270eb8bbe39f8a20da0823c7917ab36abcf0d469ccd267f6769f0352
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftKirbyCopyNessSpecialNProcAccessory -> BSR's ftKirbyCopyNessSpecialNProcAccessory through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

void rmxHP_ftKirbyCopyNessSpecialNProcAccessory(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f pos;
    Vec3f vel;
    f32 angle;
    s32 k;
    s32 ga;
    f32 speed;

    if (fp->motion_vars.flags.flag0 != FALSE)
    {
        fp->motion_vars.flags.flag0 = FALSE;

        pos.x = 0.0F;
        pos.y = 0.0F;
        pos.z = 0.0F;
        gmCollisionGetFighterPartsWorldPosition(fp->joints[FTKIRBY_COPYNESS_PKFIRE_SPAWN_JOINT], &pos);

        pos.x += FTKIRBY_COPYNESS_PKFIRE_SPAWN_OFF_X * fp->lr;
        pos.y += FTKIRBY_COPYNESS_PKFIRE_SPAWN_OFF_Y;

        vel.z = 0.0F;

        k = (fp->fkind == nFTKindKirby || fp->fkind == 0x30) ? fp->passive_vars.kirby.copy_id : fp->fkind;
        ga = (k == 0x26) ? nMPKineticsGround : fp->ga;

        /* Lucas.pkfire_horizontal selects the ground angle even in the air. */
        if (ga == nMPKineticsAir)
        {
            angle = FTKIRBY_COPYNESS_PKFIRE_SPARK_ANGLE_AIR;
            speed = (k == 0x25 || k == 0x26) ? 120.0F : 95.0F;
        }
        else
        {
            angle = FTKIRBY_COPYNESS_PKFIRE_SPARK_ANGLE_GROUND;
            speed = (k == 0x25 || k == 0x26) ? 90.0F : 73.0F;
        }

        /* Both NessShared speed hooks in each branch use the same speed. */
        vel.x = __cosf(angle) * speed * fp->lr;
        vel.y = __sinf(angle) * speed;

        wpNessPKFireMakeWeapon(fighter_gobj, &pos, &vel, angle);
    }
}
