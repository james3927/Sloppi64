/* SRD twin of src/remix/callee/rmxBanjoNSPShootBackwardMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a8397a9ec7ea5ac80166436319cdc2258fbd8f324c79d83b93bdb4d3d2ee1088
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoNSP.shoot_backward_main_ (0x80577EA8), rmxBanjoNSPShootBackwardMain from src/remix/verified/banjo_nsp_shoot_backward_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH24_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftparam.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <it/item.h>
#include <PR/os.h>
#include "rmx.h"
/* Pass the computed origin directly into the host setup. The caller ignores the result. */
#ifdef PORT
extern void srdBsrBanjoNSPBackwardEgg(GObj *fighter_gobj, Vec3f *origin);
static void rmxBanjoNSPEggPoopStageSetting(GObj *fighter_gobj, Vec3f *origin)
{
    srdBsrBanjoNSPBackwardEgg(fighter_gobj, origin);
}
#else
GObj *rmxBanjoNSPEggPoopStageSetting(GObj *gobj, Vec3f *pos);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH24_H_ */
void rmxBanjoNSPShootBackwardMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    volatile s32 pad_hi[3];
    FTStruct * volatile saved_fp;
    Vec3f pos;
    volatile s32 pad_a;
    volatile s32 pad_b;

    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;

        pos.x = 0.0F;
        pos.y = 0.0F;
        pos.z = 0.0F;

        saved_fp = fp;
        gmCollisionGetFighterPartsWorldPosition(fp->joints[21], &pos);
        fp = saved_fp;
        pos.z = 0.0F;

        rmxBanjoNSPEggPoopStageSetting(fighter_gobj, &pos);
        fp = ftGetStruct(fighter_gobj);
    }

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        fp->motion_vars.flags.flag0 = 0;
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
