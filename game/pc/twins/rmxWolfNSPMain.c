/* SRD twin of src/remix/callee/rmxWolfNSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3c1d06177dc55b7792a32f5b5e308873029e812636d40394fbc08f722b6f42fd
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WolfNSP.main (0x80553CDC), rmxWolfNSPMain from src/remix/verified/wolf_nsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH10_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftparam.h>
#include "rmx.h"
/* Pass the computed origin directly into the host setup. The caller ignores the result. */
#ifdef PORT
extern void srdBsrWolfNSPProjectileStageSetting(GObj *fighter_gobj, Vec3f *origin);
static void rmxWolfNSPProjectileStageSetting(GObj *fighter_gobj, Vec3f *origin)
{
    srdBsrWolfNSPProjectileStageSetting(fighter_gobj, origin);
}
#else
extern void rmxWolfNSPProjectileStageSetting(GObj *fighter_gobj, Vec3f *origin);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH10_H_ */
void rmxWolfNSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    /* asm: 0x40 frame, origin at sp+0x20, player struct saved at sp+0x2c across the position call; volatile locals reproduce those stack writes */
    volatile s32 pad_t1;
    GObj * volatile gobj_sp;
#ifndef PORT
    volatile s32 pad_a3;
#endif
    FTStruct * volatile saved_fp;
    Vec3f origin;
    volatile s32 pad_a;
    volatile s32 pad_b;

    gobj_sp = fighter_gobj;

    /* Check if moveset script signaled to fire the blaster (flag0 at 0x017C) */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        /* Clear variable so only one shot fires per trigger */
        fp->motion_vars.flags.flag0 = 0;

        /* Initialize spawn offset to zero */
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;

        /* Calculate world position of the blaster muzzle bone joint (joint 16 at offset 0x0928) */
#ifndef PORT
        pad_a3 = (s32)fighter_gobj;
#endif
        saved_fp = fp;
        gmCollisionGetFighterPartsWorldPosition(fp->joints[16], &origin);
        fp = saved_fp;

        /* Spawn and configure the Blaster laser projectile */
        pad_a = 0;
        rmxWolfNSPProjectileStageSetting(gobj_sp, &origin);
        fp = ftGetStruct(gobj_sp);
    }

    /* Check if the blaster animation has completed */
    if (gobj_sp->anim_frame <= 0.0f)
    {
        /* Return fighter to neutral Wait (ground) or Fall (air) state */
        mpCommonSetFighterWaitOrFall(gobj_sp);
    }
}
