/* SRD twin of src/remix/hook-parents/ftNessSpecialNProcAccessory.c (written by make_twin.py).
 * source-sha256-lf: d3f50e95cc7d3c61e08a4e33aafa74934571aa1d2943fe327463b9d5a270d345
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftNessSpecialNProcAccessory -> BSR's ftNessSpecialNProcAccessory through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftNessSpecialNProcAccessory (vanilla 0x80153950, ovl3, ROM 0x0CE390, 368 bytes): PK Fire spawn.
// Vanilla body from ref/ssb-decomp-re ft/ftchar/ftness/ftnessspecialn.c with six Remix 2.0.1 patches folded in
// (each a `jal` whose slot or following word is a displaced vanilla instruction; the caller's registers carry on).
// Live-in: v0 = fp (the vanilla `lw v0, 0x84(a0)`; also re-loaded from 0x34(sp) after each call) and s1 = fp for the
// air_speed_2 / ground_speed_2 fragments; both are reproduced as fp = ftGetStruct(fighter_gobj).
//   0x801539B4  Size.ness.nsp.adjust_pkfire_position_ (src/Size.asm:1928, fragment 0x80506198, 40 bytes): the spawn
//               offsets are scaled by the player's size multiplier (table at 0x80504F54, indexed by fp->player):
//               x offset 100.0 * mult * lr, y offset 180.0 * mult.
//   0x801539D4  Lucas.pkfire_horizontal (src/Lucas/Lucas.asm:250, fragment 0x8054B4EC, 84 bytes): the "in the air" test
//               value (fp->ga, vanilla `lw t9, 0x14c(v0)`) is forced to 0 when the fighter is Lucas (0x26), or Kirby
//               (8) / J Kirby (0x30) holding the Lucas power (fp + 0xADC), so Lucas fires horizontally.
//   0x801539FC  NessShared.pkfire_air_speed_1_    (src/nessshared.asm:399, fragment 0x8053C620, 96 bytes)
//   0x80153A28  NessShared.pkfire_air_speed_2_    (src/nessshared.asm:444, fragment 0x8053C680, 96 bytes)
//   0x80153A5C  NessShared.pkfire_ground_speed_1_ (src/nessshared.asm:308, fragment 0x8053C560, 96 bytes)
//   0x80153A88  NessShared.pkfire_ground_speed_2_ (src/nessshared.asm:353, fragment 0x8053C5C0, 96 bytes)
//               The speed constant becomes the JNess/Lucas one when the fighter (or the Kirby power) is JNess (0x25) or
//               Lucas (0x26): air 120.0 (0x42F0) instead of 95.0 (0x42BE), ground 90.0 (0x42B4) instead of 73.0 (0x4292).
#include <ft/fighter.h>
#include "rmx.h"

extern f32 rmxSizeMultiplier[];        // Size.multiplier_table (per port)
// not declared by the headers on the build box; without a prototype the angle goes out as a double
extern void wpNessPKFireMakeWeapon(GObj *fighter_gobj, Vec3f *pos, Vec3f *vel, f32 angle);

#define RMX_FKIND_KIRBY 0x08
#define RMX_FKIND_JKIRBY 0x30
#define RMX_FKIND_JNESS 0x25
#define RMX_FKIND_LUCAS 0x26

static f32 rmx_pkfire_compute_vel(FTStruct *fp, f32 *vx, f32 *vy)
{
    s32 kind = fp->fkind;
    s32 is_air;

    if (kind == RMX_FKIND_KIRBY)
    {
        kind = *(s32*)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado));
    }
    if (kind == RMX_FKIND_JKIRBY)
    {
        kind = *(s32*)(RMX_AT(fp, 0xADC, passive_vars.mario.is_expend_tornado));
    }
    // Lucas.pkfire_horizontal
    is_air = (kind == RMX_FKIND_LUCAS) ? 0 : fp->ga;

    if (is_air == nMPKineticsAir)
    {
        // NessShared.pkfire_air_speed_1_ / _2_
        *vx = __cosf(FTNESS_PKFIRE_SPARK_ANGLE_AIR) *
              (((kind == RMX_FKIND_JNESS) || (kind == RMX_FKIND_LUCAS)) ? 120.0F : 95.0F) * fp->lr;
        *vy = __sinf(FTNESS_PKFIRE_SPARK_ANGLE_AIR) *
              (((kind == RMX_FKIND_JNESS) || (kind == RMX_FKIND_LUCAS)) ? 120.0F : 95.0F);
        return FTNESS_PKFIRE_SPARK_ANGLE_AIR;
    }
    else
    {
        // NessShared.pkfire_ground_speed_1_ / _2_
        *vx = __cosf(FTNESS_PKFIRE_SPARK_ANGLE_GROUND) *
              (((kind == RMX_FKIND_JNESS) || (kind == RMX_FKIND_LUCAS)) ? 90.0F : 73.0F) * fp->lr;
        *vy = __sinf(FTNESS_PKFIRE_SPARK_ANGLE_GROUND) *
              (((kind == RMX_FKIND_JNESS) || (kind == RMX_FKIND_LUCAS)) ? 90.0F : 73.0F);
        return FTNESS_PKFIRE_SPARK_ANGLE_GROUND;
    }
}

void rmxHP_ftNessSpecialNProcAccessory(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f pos;
    Vec3f vel;
    f32 angle;

    if (fp->motion_vars.flags.flag0 != FALSE)
    {
        fp->motion_vars.flags.flag0 = FALSE;

        pos.x = 0.0F;
        pos.y = 0.0F;
        pos.z = 0.0F;

        gmCollisionGetFighterPartsWorldPosition(fp->joints[FTNESS_PKFIRE_SPAWN_JOINT], &pos);

        // Size.ness.nsp.adjust_pkfire_position_
        pos.x += (100.0F * rmxSizeMultiplier[fp->player]) * fp->lr;
        pos.y += 180.0F * rmxSizeMultiplier[fp->player];
        pos.z = 0.0F;

        vel.z = 0.0F;
        angle = rmx_pkfire_compute_vel(fp, &vel.x, &vel.y);
        wpNessPKFireMakeWeapon(fighter_gobj, &pos, &vel, angle);
    }
}
