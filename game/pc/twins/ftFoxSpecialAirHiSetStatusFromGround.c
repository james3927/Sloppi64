/* SRD twin of src/remix/hook-parents/ftFoxSpecialAirHiSetStatusFromGround.c (written by make_twin.py).
 * source-sha256-lf: 7fb0bb630276591c53183603a70a7f60cebfbdef81e231b1320e494c8eafd8d8
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftFoxSpecialAirHiSetStatusFromGround -> BSR's ftFoxSpecialAirHiSetStatusFromGround through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftFoxSpecialAirHiSetStatusFromGround (vanilla 0x8015C60C, ovl3, ROM 0x0D704C, 324 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftchar/ftfox/ftfoxspecialhi.c, with the four Remix 2.0.1 patches folded in:
//
//   0x8015C63C  Slippy.up_special_angle_patch_2_  (src/Slippy/Slippy.asm:442, fragment 0x80577918, 44 bytes)
//   0x8015C688  Slippy.up_special_angle_patch_3_  (src/Slippy/Slippy.asm:471, fragment 0x80577944, 28 bytes)
//       Both: for fkind 0x43 (Slippy) the stick y used by the threshold test and by syUtilsArcTan2 is 0x12C (300)
//       instead of fp->input.pl.stick_range.y. Every other fighter: the original load.
//   0x8015C6F0  Falco.up_special_velocity_2_      (src/Falco/Falco.asm:307, fragment 0x80540890, 68 bytes)
//   0x8015C714  Falco.up_special_velocity_3_      (src/Falco/Falco.asm:338, fragment 0x805408D4, 68 bytes)
//       Both: launch speed (x, then y) is 98.0 for fkind 0x1D (Falco), 125.0 for 0x42 (Peppy), else 115.0.
//
// No live-in register beyond the parent's own s0 = fp. The fragments' 16-byte stack frame is private spill space.
#include <ft/fighter.h>
#include <ft/ftchar/ftfox/ftfox.h>
#include "rmx.h"

#define RMX_FTKIND_FALCO  0x1D
#define RMX_FTKIND_PEPPY  0x42
#define RMX_FTKIND_SLIPPY 0x43

// Slippy.up_special_angle_patch_2_/3_
#define RMX_STICK_Y(fp) (((fp)->fkind == RMX_FTKIND_SLIPPY) ? 300 : (fp)->input.pl.stick_range.y)

// Falco.up_special_velocity_2_/3_
#define RMX_FIREFOX_VEL(fp) \
    (((fp)->fkind == RMX_FTKIND_FALCO) ? 98.0F : ((fp)->fkind == RMX_FTKIND_PEPPY) ? 125.0F : FTFOX_FIREFOX_VEL)

void rmxHP_ftFoxSpecialAirHiSetStatusFromGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    if (ABS(fp->input.pl.stick_range.x) + ABS(RMX_STICK_Y(fp)) >= FTFOX_FIREFOX_ANGLE_STICK_THRESHOLD)
    {
        if (ABS(fp->input.pl.stick_range.x) >= FTFOX_FIREFOX_MODEL_STICK_THRESHOLD)
        {
            ftParamSetStickLR(fp);
        }
        fp->status_vars.fox.specialhi.angle = syUtilsArcTan2(RMX_STICK_Y(fp), fp->input.pl.stick_range.x * fp->lr);
    }
    else fp->status_vars.fox.specialhi.angle = F_CST_DTOR32(90.0F);

    ftMainSetStatus(fighter_gobj, nFTFoxStatusSpecialAirHi, 0.0F, 1.0F, FTSTATUS_PRESERVE_COLANIM);
    ftFoxSpecialHiInitStatusVars(fp);

    fp->physics.vel_air.x = (__cosf(fp->status_vars.fox.specialhi.angle) * RMX_FIREFOX_VEL(fp) * fp->lr);
    fp->physics.vel_air.y = (__sinf(fp->status_vars.fox.specialhi.angle) * RMX_FIREFOX_VEL(fp));

    ftFoxSpecialHiUpdateModelPitch(fighter_gobj);

    fp->jumps_used = attr->jumps_max;
}
