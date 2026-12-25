/* SRD twin of src/remix/callee/rmxPeppyDSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d5d60102b83a85b12d0e0d22477a2893ee6ac7aab9fbd8901829a3500808f2b4
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyDSP.main (0x80574CA8), rmxPeppyDSPMain from src/remix/verified/peppy_dsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH56_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftness/ftnessfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <gm/gmcollision.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define PEPPY_DSP_CHARGE_FRAME_THRESHOLD        3           /* Minimum frames before B hold increases throw speed */
#define PEPPY_DSP_FLASHBANG_FLAGS               0x80000002U /* Flashbang item spawn parameter */
#ifdef PORT
#include <it/itremix/itremixflashbang.h>
static void rmxItemFlashbangStageSetting(GObj *g, void *desc, Vec3f *pos, Vec3f *vel, u32 flags)
{
    (void)itRemixFlashbangMakeItem(g, pos, vel, flags);
}
#else
extern void rmxItemFlashbangStageSetting(GObj *fighter_gobj, void *item_info_array, Vec3f *pos, Vec3f *vel, u32 flags);
#endif
#include "rmx.h"
#ifdef PORT
#define dItemFlashbangItemInfoArray NULL
#else
extern u32 dItemFlashbangItemInfoArray[];
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH56_H_ */
void rmxPeppyDSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 frame_count;

    /* 1. Track throw charge time */
    frame_count = RMX_FWM(RMX_FP_S32, s32, fp, 0x0B28);
    RMX_FWM(RMX_FP_S32, s32, fp, 0x0B28) = frame_count + 1;

    /* 2. From frame 3 onward, hold B to increase throw power/speed */
    if (frame_count >= PEPPY_DSP_CHARGE_FRAME_THRESHOLD)
    {
        if (fp->input.pl.button_hold & B_BUTTON)
        {
            RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) += 1;
        }
    }

    /* 3. Check moveset animation trigger to spawn flashbang projectile */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        Vec3f spawn_pos;
        Vec3f spawn_vel;

        /* Reset trigger flag */
        fp->motion_vars.flags.flag0 = 0;

        spawn_vel.x = 0.0F;
        spawn_vel.y = 0.0F;
        spawn_vel.z = 0.0F;

        /* Get world coordinates of right hand joint (part 0xC / joint index 12 at offset 0x0928) */
        spawn_pos.x = 0.0F;
        spawn_pos.y = 0.0F;
        spawn_pos.z = 0.0F;
        gmCollisionGetFighterPartsWorldPosition(fp->joints[16], &spawn_pos);
        spawn_pos.z = 0.0F;

        /* Instantiate flashbang item */
        rmxItemFlashbangStageSetting(fighter_gobj, dItemFlashbangItemInfoArray, &spawn_pos, &spawn_vel, PEPPY_DSP_FLASHBANG_FLAGS);
    }

    /* 4. Check if moveset animation has completed */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
