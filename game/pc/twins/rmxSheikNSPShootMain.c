/* SRD twin of src/remix/callee/rmxSheikNSPShootMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 3fcce5396723bedc0a75adf717efad1d0ee4d3beb3793216b1a099c4f5e3c69b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.shoot_main_ (0x80566218), rmxSheikNSPShootMain from src/remix/verified/sheik_nsp_shoot_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH15_H_
#include <ft/fighter.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftmain.h>
#include <PR/os.h>
#include <math.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH15_H_ */
void rmxSheikNSPShootMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    /* asm: 0x40 frame; pos at sp+0x20, player struct kept at sp+0x2c across the position call, gobj at sp+0x34 */
    volatile s32 pad_hi;
    GObj * volatile gobj_sp;
    volatile s32 pad_30;
    FTStruct * volatile saved_fp;
    Vec3f pos;

    gobj_sp = fighter_gobj;
    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;
        /* charge level is at 0x0AE0 in the asm (header samus.charge_level is 0x0ADC) */
        if ((*(s32 *)(RMX_AT(fp, 0x0AE0, passive_vars.samus.charge_recoil))) != 0)
        {
            (*(s32 *)(RMX_AT(fp, 0x0AE0, passive_vars.samus.charge_recoil)))--;
            pos.x = pos.y = pos.z = 0.0F;
            saved_fp = fp;
            gmCollisionGetFighterPartsWorldPosition(fp->joints[15], &pos);
            pos.z = 0.0F;
            ((void (*)(GObj *, Vec3f *))RMX_VS(0x80566364, ftRemixSheikNeedleStageSetting))(gobj_sp, &pos); /* SheikNSP.needle_stage_setting_ */
        }
    }
    if (gobj_sp->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(gobj_sp);
        ftGetStruct(gobj_sp)->motion_vars.flags.flag0 = 0;
    }
}
