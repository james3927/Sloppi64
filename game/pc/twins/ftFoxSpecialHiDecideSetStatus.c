/* SRD twin of src/remix/hook-parents/ftFoxSpecialHiDecideSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 190dbcc58ea4d1f2c5b2bd967b51e969c1ffe253aa8b7f002c5b994547d1dcc0
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftFoxSpecialHiDecideSetStatus -> BSR's ftFoxSpecialHiDecideSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftFoxSpecialHiDecideSetStatus
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FTKIND_FALCO  0x1D
#define RMX_FTKIND_PEPPY  0x42
#define RMX_FTKIND_SLIPPY 0x43

// Slippy.up_special_angle_patch_1_
#define RMX_STICK_Y(fp) (((fp)->fkind == RMX_FTKIND_SLIPPY) ? (s32)0x12C : (fp)->input.pl.stick_range.y)

// Falco.up_special_velocity_1_
#define RMX_FIREFOX_VEL(fp) \
    (((fp)->fkind == RMX_FTKIND_FALCO) ? 98.0F : ((fp)->fkind == RMX_FTKIND_PEPPY) ? 125.0F : 115.0F)

void rmxHP_ftFoxSpecialHiDecideSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 unused[2];
    Vec3f angle;
    s32 rmx_stick_y;

    if
    (
        (ABS(fp->input.pl.stick_range.x) + ABS(fp->input.pl.stick_range.y) >= FTFOX_FIREFOX_ANGLE_STICK_THRESHOLD) &&
        !(fp->coll_data.floor_flags & MAP_VERTEX_COLL_PASS)
    )
    {
        angle.x = fp->input.pl.stick_range.x;
        if (fp->fkind == RMX_FTKIND_SLIPPY)
        {
            rmx_stick_y = 0x12C;
        }
        else
        {
            rmx_stick_y = fp->input.pl.stick_range.y;
        }
        angle.y = rmx_stick_y;
        angle.z = 0.0F;

        if (syVectorAngleDiff3D(&fp->coll_data.floor_angle, &angle) < F_CST_DTOR32(90.0F))
        {
            goto setair;
        }
        else
        {
            ftParamSetStickLR(fp);
            ftMainSetStatus(fighter_gobj, nFTFoxStatusSpecialHi, 0.0F, 1.0F, FTSTATUS_PRESERVE_COLANIM);
            ftFoxSpecialHiInitStatusVars(fp);

            fp->physics.vel_ground.x = RMX_FIREFOX_VEL(fp);
            fp->status_vars.fox.specialhi.angle = syUtilsArcTan2(-fp->coll_data.floor_angle.x * fp->lr, fp->coll_data.floor_angle.y);
            return;
        }
    }
setair:
    mpCommonSetFighterAir(fp);
    ftFoxSpecialAirHiSetStatusFromGround(fighter_gobj);
}
