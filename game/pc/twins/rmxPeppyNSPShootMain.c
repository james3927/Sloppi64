/* SRD twin of src/remix/callee/rmxPeppyNSPShootMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f055cb0656b44e23a45b417504ab59118a116feeb9f67647823d2ee139157ffc
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeppyNSP.shoot_main_ (0x805745BC), rmxPeppyNSPShootMain from src/remix/verified/peppy_nsp_shoot_main.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define FTKIND_PEPPY        66  /* 0x42: Peppy Hare */
#define PEPPY_ACTION_NSPG_SHOOT                 237 /* 0x00ED: Peppy Ground Blaster Shot */
#define PEPPY_ACTION_NSPA_SHOOT                 243 /* 0x00F3: Peppy Aerial Blaster Shot */
#define KIRBY_ACTION_PEPPY_NSP_GROUND_SHOOT     407 /* 0x0197: Kirby Ground Peppy Blaster Shot */
#define KIRBY_ACTION_PEPPY_NSP_AIR_SHOOT        410 /* 0x019A: Kirby Aerial Peppy Blaster Shot */
#ifdef PORT
extern void ftRemixPeppyNSPLaserStageSetting(GObj *, FTStruct *, Vec3f *);
static void rmxPeppyNSPLaserStageSetting(GObj *g, Vec3f *pos)
{
    ftRemixPeppyNSPLaserStageSetting(g, ftGetStruct(g), pos);
}
#else
extern void rmxPeppyNSPLaserStageSetting(GObj *fighter_gobj, Vec3f *pos);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH24_H_ */
#ifdef PORT
static void rmxPeppyNSPShootRepeat(GObj *fighter_gobj, FTStruct *fp)
{
    s32 stale = FTSTATUS_PRESERVE_NONE;
#else
static void rmxPeppyNSPShootRepeat(fighter_gobj, fp, pad2, pad3, stale)
GObj *fighter_gobj;
FTStruct *fp;
s32 pad2;
s32 pad3;
s32 stale;
{
#endif
    ftMainSetStatus(fighter_gobj,
        (fp->fkind == FTKIND_PEPPY)
            ? ((fp->status_id == PEPPY_ACTION_NSPG_SHOOT) ? PEPPY_ACTION_NSPG_SHOOT : PEPPY_ACTION_NSPA_SHOOT)
            : ((fp->status_id == KIRBY_ACTION_PEPPY_NSP_GROUND_SHOOT) ? KIRBY_ACTION_PEPPY_NSP_GROUND_SHOOT : KIRBY_ACTION_PEPPY_NSP_AIR_SHOOT),
        24.0F, 1.0F, stale);
}
void rmxPeppyNSPShootMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    volatile s32 pad_top;
    GObj * volatile gobj_sp;
    volatile s32 pad_mid;
    FTStruct * volatile saved_fp;
    Vec3f pos;
    gobj_sp = fighter_gobj;

    if (RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) != 0)
    {
        if (fp->motion_vars.flags.flag0 != 0)
        {
            fp->motion_vars.flags.flag0 = 0;
            RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) = RMX_AM(RMX_FP_S32, fp, 0x0AE0, passive_vars.samus.charge_recoil) - 1; /* asm: 0x0AE0; samus.charge_level in the header is 0x0ADC */

            pos.z = 0.0F;

            if (fp->fkind == FTKIND_PEPPY)
            {
                pos.x = 128.0F;
                pos.y = 52.0F;
            }
            else
            {
                pos.x = 160.0F;
                pos.y = -32.5F;
            }

            saved_fp = fp;
            gmCollisionGetFighterPartsWorldPosition(fp->joints[17], &pos);
            fp = saved_fp;
            pos.z = 0.0F;

            rmxPeppyNSPLaserStageSetting(gobj_sp, &pos);
            fp = ftGetStruct(gobj_sp);
        }

        if (gobj_sp->anim_frame == 32.0F)
        {
            rmxPeppyNSPShootRepeat(gobj_sp, fp);
            return;
        }
    }

    if (gobj_sp->anim_frame <= 0.0F)
    {
        fp->motion_vars.flags.flag0 = 0;
        mpCommonSetFighterWaitOrFall(gobj_sp);
    }
}
