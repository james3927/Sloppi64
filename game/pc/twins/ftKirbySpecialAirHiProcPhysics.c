/* SRD twin of src/remix/hook-parents/ftKirbySpecialAirHiProcPhysics.c (written by make_twin.py).
 * source-sha256-lf: 314dc1513e84752ace570523eb464918c768a72504a03b8e0bb0949aecc9b37f
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftKirbySpecialAirHiProcPhysics -> BSR's ftKirbySpecialAirHiProcPhysics through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftKirbySpecialAirHiProcPhysics (vanilla 0x80160F10, ovl3, ROM 0x0DB950, 200 bytes).
// Vanilla body from ref/ssb-decomp-re ft/ftchar/ftkirby/ftkirbyspecialhi.c with two Remix 2.0.1 patches folded in:
//   0x80160F34  Size.kirby_ausp_._first  (fragment 0x805051C4, 52 bytes), `jal`: saves 0.8F and multiplies by Size scale.
//   0x80160F60  Size.kirby_ausp_._second (fragment 0x805051F8, 52 bytes), `jal`: saves 1.0F and multiplies by Size scale.
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include "rmx.h"

void rmxHP_ftKirbySpecialAirHiProcPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    f32 scale;
    f32 s;

    ftKirbySpecialHiUpdateEffect(fighter_gobj);

    scale = ((f32 *)RMX_RA(0x80504F54))[fp->player];
    ((f32 *)RMX_RA(0x80504F64))[fp->player] = 0.8F;
    s = 0.8F * scale;
    fp->joints[nFTPartsJointTopN]->scale.vec.f.x = fp->joints[nFTPartsJointTopN]->scale.vec.f.y = fp->joints[nFTPartsJointTopN]->scale.vec.f.z = s;

    ftPhysicsApplyAirVelTransNYZ(fighter_gobj);

    scale = ((f32 *)RMX_RA(0x80504F54))[fp->player];
    ((f32 *)RMX_RA(0x80504F64))[fp->player] = 1.0F;
    s = 1.0F * scale;
    fp->joints[nFTPartsJointTopN]->scale.vec.f.x = fp->joints[nFTPartsJointTopN]->scale.vec.f.y = fp->joints[nFTPartsJointTopN]->scale.vec.f.z = s;

    if (ftPhysicsCheckClampAirVelXDecMax(fp, attr) == FALSE)
    {
        ftPhysicsClampAirVelXStickRange(fp, FTPHYSICS_AIRDRIFT_CLAMP_RANGE_MIN, attr->air_accel * FTKIRBY_FINALCUTTER_AIR_ACCEL_MUL, attr->air_speed_max_x);
        ftPhysicsApplyAirVelXFriction(fp, attr);
    }
}
