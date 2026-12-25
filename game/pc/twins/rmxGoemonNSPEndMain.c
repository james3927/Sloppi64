/* SRD twin of src/remix/callee/rmxGoemonNSPEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a842a617cb857ad3e6108b1eb11a2fad98b8b2d432e94787f28ba8078392e1b9
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.end_main_ (0x80570780), rmxGoemonNSPEndMain from src/remix/verified/goemon_nsp_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH11_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include "rmx.h"
#define GOEMON_RYO_SPAWN_Y_OFFSET 30.0F /* lui 0x41F0 */
#ifdef PORT
extern GObj *ftRemixGoemonRyoStageSetting(GObj *, Vec3f *);
static void rmxGoemonNSPRyoStageSetting(GObj *g, Vec3f *pos)
{
    (void)ftRemixGoemonRyoStageSetting(g, pos);
}
#else
extern void rmxGoemonNSPRyoStageSetting(GObj *fighter_gobj, Vec3f *pos);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH11_H_ */
void rmxGoemonNSPEndMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    /* asm: 0x40 frame, pos at sp+0x20, player struct saved at sp+0x2c across the position call, gobj at sp+0x34 */
    volatile s32 pad_hi;
    GObj * volatile gobj_sp;
    volatile s32 pad_30;
    FTStruct * volatile saved_fp;
    Vec3f pos;
    volatile s32 pad_a;
    volatile s32 pad_b;

    gobj_sp = fighter_gobj;

    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;

        saved_fp = fp;
#ifdef PORT
        pos.x = RMX_LVAL(0.0F, (fp->fkind == nFTKindKirby || fp->fkind == 0x30) ? 0.0F : fighter_gobj->anim_frame);
#else
        pos.x = RMX_CF(0x80020FA0, f32 (*)(void), func_80020FA0_21BA0)();
#endif
        pos.y = pos.x;
        pos.z = pos.x;
        fp = saved_fp;

        gmCollisionGetFighterPartsWorldPosition(fp->joints[16], &pos);

        pos.y += GOEMON_RYO_SPAWN_Y_OFFSET;
        pos.z = 0.0F;

        fp = saved_fp;

        rmxGoemonNSPRyoStageSetting(gobj_sp, &pos);
    }
    if (gobj_sp->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(gobj_sp);
    }
}
