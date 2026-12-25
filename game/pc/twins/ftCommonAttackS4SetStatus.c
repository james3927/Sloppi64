/* SRD twin of src/remix/hook-parents/ftCommonAttackS4SetStatus.c (written by make_twin.py).
 * source-sha256-lf: 1b83626108aba4ab07a0d1676c85643936fdbde5bbd9195d597e86b7202b2cfd
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAttackS4SetStatus -> BSR's ftCommonAttackS4SetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonAttackS4SetStatus (vanilla 0x8014FFE0, ovl3, ROM 0x0CAA20, 512 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftcommon/ftcommonattacks4.c (matches the vanilla bytes), with every
// Remix 2.0.1 patch inside the function folded in. Remix patches four sites, all `beq v0, at` on fp->fkind in the
// two switches below, each replaced by `j <hook>` to a fragment that adds clone IDs to the case:
//
//   0x80150114  PikaShared.forward_smash_fix_3  (pikashared.asm:287)   first switch,  Pikachu case += EPIKA, JPIKA
//   0x80150120  NessShared.reflect_fix_1_       (nessshared.asm:1042)  first switch,  Ness case    += JNESS, LUCAS, NLUCAS
//   0x80150170  PikaShared.forward_smash_fix_2  (pikashared.asm:265)   second switch, Pikachu case += EPIKA, JPIKA
//   0x8015017C  NessShared.reflect_fix_2_       (nessshared.asm:1073)  second switch, Ness case    += JNESS, LUCAS, NLUCAS
//
// IDs read from the hook bytes in the Remix ROM: JNESS 0x25, LUCAS 0x26, NLUCAS 0x4E, EPIKA 0x2D, JPIKA 0x32.
// The Ness clones use the vanilla Ness reflector special_coll (the asm jumps to the vanilla Ness case body).
#include <ft/fighter.h>
#include <it/item.h>
#include <reloc_data.h>
#include "rmx.h"

#define RMX_FTKIND_JNESS  0x25
#define RMX_FTKIND_LUCAS  0x26
#define RMX_FTKIND_NLUCAS 0x4E
#define RMX_FTKIND_EPIKA  0x2D
#define RMX_FTKIND_JPIKA  0x32

void rmxHP_ftCommonAttackS4SetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 stick_angle;
    s32 status_id;

    if (fp->data->mainmotion->motion_desc[nFTCommonMotionAttackS4HiS].anim_file_id != 0)
    {
        stick_angle = ftParamGetStickAngleRads(fp);

        status_id = (stick_angle > FTCOMMON_ATTACKS4_5ANGLE_HI_MIN)  ? nFTCommonStatusAttackS4Hi  :
                    (stick_angle > FTCOMMON_ATTACKS4_5ANGLE_HIS_MIN) ? nFTCommonStatusAttackS4HiS :
                    (stick_angle < FTCOMMON_ATTACKS4_5ANGLE_LW_MIN)  ? nFTCommonStatusAttackS4Lw  :
                    (stick_angle < FTCOMMON_ATTACKS4_5ANGLE_LWS_MIN) ? nFTCommonStatusAttackS4LwS :
                                                                       nFTCommonStatusAttackS4;
    }
    else if (fp->data->mainmotion->motion_desc[nFTCommonMotionAttackS4Hi].anim_file_id != 0)
    {
        stick_angle = ftParamGetStickAngleRads(fp);

        status_id = (stick_angle > FTCOMMON_ATTACKS4_3ANGLE_HI_MIN)  ? nFTCommonStatusAttackS4Hi  :
                    (stick_angle < FTCOMMON_ATTACKS4_3ANGLE_LW_MIN)  ? nFTCommonStatusAttackS4Lw  :
                                                                       nFTCommonStatusAttackS4;
    }
    else status_id = nFTCommonStatusAttackS4;

    switch (fp->fkind)
    {
    case nFTKindPikachu:
    case RMX_FTKIND_EPIKA:      // PikaShared.forward_smash_fix_3
    case RMX_FTKIND_JPIKA:
    case nFTKindNPikachu:
        fp->motion_vars.flags.flag2 = 0;
        fp->motion_vars.flags.flag1 = 0;
        break;

    case nFTKindNess:
    case RMX_FTKIND_JNESS:      // NessShared.reflect_fix_1_
    case RMX_FTKIND_LUCAS:
    case RMX_FTKIND_NLUCAS:
    case nFTKindNNess:
        fp->motion_vars.flags.flag1 = 0;
        break;
    }
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);

    switch (fp->fkind)
    {
    case nFTKindPikachu:
    case RMX_FTKIND_EPIKA:      // PikaShared.forward_smash_fix_2
    case RMX_FTKIND_JPIKA:
    case nFTKindNPikachu:
        fp->status_vars.common.attack4.gfx_id = 0;

        fp->proc_lagstart = ftParamProcPauseEffect;
        fp->proc_lagend = ftParamProcResumeEffect;
        break;

    case nFTKindNess:
    case RMX_FTKIND_JNESS:      // NessShared.reflect_fix_2_
    case RMX_FTKIND_LUCAS:
    case RMX_FTKIND_NLUCAS:
    case nFTKindNNess:
        fp->special_coll = (FTSpecialColl*) ((uintptr_t)gFTNessFileMainMotion + (intptr_t)RMX_LL(llNessMainMotionAttackS4ReflectorFTSpecialColl));
        break;
    }
}
