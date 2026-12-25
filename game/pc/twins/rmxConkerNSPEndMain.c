/* SRD twin of src/remix/callee/rmxConkerNSPEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e21762c839b4205f2f7a5d6fcb4be55e14db8cc5acea408938e10e3bf1e8b9d0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): ConkerNSP.end_main_ (0x80556AF0), rmxConkerNSPEndMain from src/remix/verified/conker_nsp_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH12_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftparam.h>
#include <ft/ftmain.h>
#include <wp/weapon.h>
#include "rmx.h"
#define CONKER_NUT_SPAWN_Y_OFFSET 60.0F /* lui 0x4270 */
#ifdef PORT
extern void ftRemixConkerNSPStageNut(GObj *, Vec3f *);
static void rmxConkerNSPNutStageSetting(GObj *g, Vec3f *pos)
{
    ftRemixConkerNSPStageNut(g, pos);
}
#else
extern void rmxConkerNSPNutStageSetting(GObj *fighter_gobj, Vec3f *pos);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH12_H_ */
void rmxConkerNSPEndMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    /* The asm keeps the player struct at sp+0x2c (saved across the position call) in a 0x40 frame with pos at sp+0x20;
     * the volatile locals reproduce those stack writes under IDO (checked with disasm.ps1). */
    volatile s32 pad_hi[3];
    FTStruct * volatile saved_fp;
    Vec3f pos;
    volatile s32 pad_a;
    volatile s32 pad_b;

    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;

        pos.x = pos.y = pos.z = 0.0F;
        saved_fp = fp;
        gmCollisionGetFighterPartsWorldPosition(fp->joints[17], &pos);
        fp = saved_fp;

        pos.y += CONKER_NUT_SPAWN_Y_OFFSET;
        pos.z = 0.0F;

        rmxConkerNSPNutStageSetting(fighter_gobj, &pos);
    }
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
