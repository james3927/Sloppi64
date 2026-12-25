/* SRD twin of src/remix/callee/rmxBanjoNSPShootForwardMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9bd2922f41d8622cb782330be8f5a08c71b45533a52bbba5d4c49fcc855b4730
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoNSP.shoot_forward_main_ (0x80577E04), rmxBanjoNSPShootForwardMain from src/remix/verified/banjo_nsp_shoot_forward_main.c.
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
#define FTKIND_BANJO        68  /* 0x44: Banjo & Kazooie */
/* Pass the computed origin directly into the host setup. The caller ignores the result. */
#ifdef PORT
extern void srdBsrBanjoNSPForwardEgg(GObj *fighter_gobj, Vec3f *origin);
static void rmxBanjoNSPEggStageSetting(GObj *fighter_gobj, Vec3f *origin)
{
    srdBsrBanjoNSPForwardEgg(fighter_gobj, origin);
}
#else
s32 rmxBanjoNSPEggStageSetting(GObj *gobj, Vec3f *pos);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH24_H_ */
void rmxBanjoNSPShootForwardMain(GObj *fighter_gobj)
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
        pos.z = 0.0F;
        pos.y = (fp->fkind != FTKIND_BANJO) ? -160.0F : 0.0F;
        pos.x = -40.0F;

        saved_fp = fp;
        gmCollisionGetFighterPartsWorldPosition(fp->joints[21], &pos);
        fp = saved_fp;
        pos.z = 0.0F;

        rmxBanjoNSPEggStageSetting(fighter_gobj, &pos);
        fp = ftGetStruct(fighter_gobj);
    }

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        fp->motion_vars.flags.flag0 = 0;
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
