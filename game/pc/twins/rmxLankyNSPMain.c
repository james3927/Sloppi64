/* SRD twin of src/remix/callee/rmxLankyNSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bb9983bc0f86d918efb92e266bd58f3b9eff09684b76db6c26b0f69a546cd151
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyNSP.main_ (0x80588FB0), rmxLankyNSPMain from src/remix/verified/lanky_nsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH17_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define FTKIND_JKIRBY      48   /* 0x30 */
#define LANKY_ACTION_NSP_GROUND            223  /* 0x00DF: Neutral Special Ground */
#define LANKY_ACTION_NSP_AIR               224  /* 0x00E0: Neutral Special Air */
#ifdef PORT
extern void LankyNSP_grape_stage_setting_(GObj *fighter_gobj, Vec3f *spawn_pos); RMX_XL(LankyNSP_grape_stage_setting_, ftRemixLankyNSPStageGrape)
/* The caller ignores the return value of the N64 setup. */
static void rmxLankyNSPGrapeStageSetting(GObj *gobj, Vec3f *pos)
{
    LankyNSP_grape_stage_setting_(gobj, pos);
}
#else
GObj *rmxLankyNSPGrapeStageSetting(GObj *gobj, Vec3f *pos);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH17_H_ */
static void rmxLankyNSPCancelCheck(GObj *fighter_gobj, FTStruct *fp)
{
    if (fp->motion_vars.flags.flag1 != 0)
    {
        if (fp->input.pl.button_tap & B_BUTTON)
        {
            s32 ammo = RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20);

            RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) = ammo - 1;

            if (ammo == 0)
            {
                RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) = 0;
            }
            else
            {
                s32 status_id;
                s32 delta = (fp->fkind == nFTKindKirby || fp->fkind == FTKIND_JKIRBY) ? 230 : 0;

                if (fp->ga == nMPKineticsGround)
                {
                    status_id = LANKY_ACTION_NSP_GROUND + delta;
                }
                else
                {
                    status_id = LANKY_ACTION_NSP_AIR + delta;
                }

                ftMainSetStatus(fighter_gobj, status_id, 14.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
                ftMainPlayAnimEventsAll(fighter_gobj);
                ftGetStruct(fighter_gobj)->motion_vars.flags.flag1 = 0;
            }
        }
    }
}
void rmxLankyNSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    /* asm: 0x40 frame, pos at sp+0x20, player struct saved at sp+0x2c across the position call, gobj at sp+0x34; volatile locals reproduce those stack writes */
    volatile s32 pad_hi;
    GObj * volatile gobj_sp;
    volatile s32 pad_30;
    FTStruct * volatile saved_fp;
    Vec3f pos;

    gobj_sp = fighter_gobj;

    /* 1. Projectile spawn check */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;

        if (fp->fkind == nFTKindKirby || fp->fkind == FTKIND_JKIRBY)
        {
            pos.x = 300.0F;         /* lui 0x4396 */
            pos.y = 0.0F;
            pos.z = 0.0F;
        }
        else
        {
            pos.x = 0.0F;
            pos.y = -200.0F;        /* lui 0xC348 */
            pos.z = 0.0F;
        }

        saved_fp = fp;
        gmCollisionGetFighterPartsWorldPosition((fp->fkind == nFTKindKirby || fp->fkind == FTKIND_JKIRBY) ? fp->joints[17] : fp->joints[18], &pos);
        fp = saved_fp;
        pos.z = 0.0F;

        rmxLankyNSPGrapeStageSetting(gobj_sp, &pos);
        fp = ftGetStruct(gobj_sp);
    }

    /* 2. Cancel / repeat fire check */
    rmxLankyNSPCancelCheck(gobj_sp, fp);

    /* 3. Idle / animation end check */
    if (gobj_sp->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(gobj_sp);
    }
}
