/* SRD twin of src/remix/callee/rmxConkerDSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7866494393d9bcf872202e0a720570fcad04ea534470b22419e380d5d7dbf6df
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerDSP.main (0x805570C0), rmxConkerDSPMain from src/remix/verified/conker_dsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH20_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <it/itmain.h>
#include <PR/os.h>
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define CONKER_DSP_CHARGE_FRAME_THRESHOLD   3   /* Minimum frames before B hold adds power */
#define CONKER_DSP_CHARGE_POWER_INCREMENT   5   /* Power increase per charged frame */
#ifdef PORT
#define rmxConkerDSPGrenadeItemInfoArray NULL
#else
extern u8 rmxConkerDSPGrenadeItemInfoArray[];
#endif
#include "rmx.h"
#ifdef PORT
#include <it/itremix/itremixconkergrenade.h>
static void rmxConkerDSPGrenadeStageSetting(GObj *g, void *desc, Vec3f *pos, Vec3f *vel, u32 flags)
{
    (void)itRemixConkerGrenadeMakeItem(g, pos, *(s32 *)RMX_FWO(s32, ftGetStruct(g), 0x0B20, 0x0B18));
}
#else
extern void rmxConkerDSPGrenadeStageSetting(GObj *fighter_gobj, void *item_info,
                                            Vec3f *pos, Vec3f *offset, u32 flag);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH20_H_ */
void rmxConkerDSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 charge_frames = RMX_FWMO(RMX_FP_S32, s32, fp, 0x0B28, 0x0B1C);

    /* 1. Frame counter and hold charge */
    RMX_FWMO(RMX_FP_S32, s32, fp, 0x0B28, 0x0B1C) = charge_frames + 1;

    if (charge_frames >= CONKER_DSP_CHARGE_FRAME_THRESHOLD)
    {
        if (fp->input.pl.button_hold & B_BUTTON)
        {
            RMX_FWMO(RMX_FP_S32, s32, fp, 0x0B20, 0x0B18) += CONKER_DSP_CHARGE_POWER_INCREMENT;
        }
    }

    /* 2. Projectile spawn check */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        Vec3f spawn_pos;
        Vec3f offset;

        fp->motion_vars.flags.flag0 = 0;

        offset.x = 0.0F;
        offset.y = 0.0F;
        offset.z = 0.0F;

        spawn_pos.x = 0.0F;
        spawn_pos.y = 0.0F;
        spawn_pos.z = 0.0F;

        gmCollisionGetFighterPartsWorldPosition(fp->joints[16], &spawn_pos);

        rmxConkerDSPGrenadeStageSetting(fighter_gobj, rmxConkerDSPGrenadeItemInfoArray,
                                        &spawn_pos, &offset, 0x80000002U);
    }

    /* 3. Idle / animation completion check */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
