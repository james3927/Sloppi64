/* SRD twin of src/remix/callee/rmxPeachDSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 428a99d342bd684ab6d6d51310bc1788157b2544ce9c89e84716f7b10540deff
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachDSP.main (0x805833C0), rmxPeachDSPMain from src/remix/verified/peach_dsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT
#include "rmx_n64.h"
#endif
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeachDSPCreateAndAssignItem srd_pull_rmxPeachDSPMain_rmxPeachDSPCreateAndAssignItem
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH42_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#define FGM_PEACH_BINGO                         0x05D6 /* Voice clip: Peach saying 'BINGO' upon pulling a Stitch turnip */
#ifdef PORT
/* The native turnip kind is PEACH_DSP_TURNIP_ITEM_ID in ftremixpeach.c. */
#define ITEM_KIND_TURNIP 0x4B
#else
#define ITEM_KIND_TURNIP                        76     /* 0x4C: Custom item ID for Turnip */
#endif
#define TURNIP_BASE_DAMAGE_OFFSET               0x0110 /* Offset in custom Turnip item struct for base damage */
#define TURNIP_STITCH_BASE_DAMAGE               30     /* Base damage indicating rare Stitch-face turnip */
#ifndef PORT  /* rmx_pc_decls.h declares it for the PC */
extern void RMX_XN(func_800269C0_275C0)(u16 fgm_id);
#endif
extern void rmxPeachDSPCreateAndAssignItem(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH42_H_ */
#ifdef PORT
#include <it/itcommon/itbombhei.h>
#include <it/itcommon/itsword.h>
#include <it/itremix/itremixturnip.h>
#include <it/itremix/itremixmrsaturn.h>
#include <it/itremix/itremixpickupskip.h>
#define PEACH_SKIP_GFX(value) itRemixPickupSkipSetGfx(value)
#define PEACH_DAMAGE(ip) ((ip)->attack_coll.damage)
#define PEACH_SPAWN_BOBOMB itBombHeiMakeItem
#define PEACH_SPAWN_TURNIP itRemixTurnipMakeItem
#define PEACH_SPAWN_MR_SATURN itRemixMrSaturnMakeItem
#define PEACH_SPAWN_SWORD itSwordMakeItem
#define PEACH_PICKUP itMainSetFighterHold
#else
#define PEACH_SKIP_GFX_FLAG (*(u32 *)RMX_VS(0x804539BC, sITRemixPickupSkipGfx)) /* Item.skip_item_spawn_gfx_.flag */
#define PEACH_SPAWN_BOBOMB ((GObj *(*)(GObj *, Vec3f *, Vec3f *, u32))RMX_VS(0x80177D9C, itBombHeiMakeItem)) /* Item.Bobomb.SPAWN_ITEM */
#define PEACH_SPAWN_TURNIP ((GObj *(*)(GObj *, Vec3f *, Vec3f *, u32))RMX_VS(0x80450D08, itRemixTurnipMakeItem)) /* Item.Turnip.SPAWN_ITEM */
#define PEACH_SPAWN_MR_SATURN ((GObj *(*)(GObj *, Vec3f *, Vec3f *, u32))RMX_VS(0x80451324, itRemixMrSaturnMakeItem)) /* Item.MrSaturn.SPAWN_ITEM */
#define PEACH_SPAWN_SWORD ((GObj *(*)(GObj *, Vec3f *, Vec3f *, u32))RMX_VS(0x80174DA0, itSwordMakeItem)) /* Item.BeamSword.SPAWN_ITEM */
#define PEACH_PICKUP ((void (*)(GObj *, GObj *))RMX_VS(0x80172CA4, itMainSetFighterHold)) /* initiate item pickup */
#define PEACH_SKIP_GFX(value) (PEACH_SKIP_GFX_FLAG = (value))
#define PEACH_DAMAGE(ip) RMX_IT_S32(ip, TURNIP_BASE_DAMAGE_OFFSET)
#endif
void rmxPeachDSPCreateAndAssignItem(GObj *fighter_gobj)
{
    Vec3f vel;
    GObj *item_gobj;
    u32 rnd;

    PEACH_SKIP_GFX(1);

    vel.x = 0.0F;
    vel.y = 0.0F;

    if (syUtilsRandIntRange(128) == 127)
    {
        rnd = syUtilsRandIntRange(6);

        if (rnd == 0)
        {
            vel.z = 0.0F;
            item_gobj = PEACH_SPAWN_SWORD(fighter_gobj, &DObjGetStruct(fighter_gobj)->translate.vec.f, &vel, 0);
        }
        else if ((s32)rnd < 3)
        {
            vel.z = 0.0F;
            item_gobj = PEACH_SPAWN_BOBOMB(fighter_gobj, &DObjGetStruct(fighter_gobj)->translate.vec.f, &vel, 0);
        }
        else
        {
            vel.z = 0.0F;
            item_gobj = PEACH_SPAWN_MR_SATURN(fighter_gobj, &DObjGetStruct(fighter_gobj)->translate.vec.f, &vel, 0);
        }
    }
    else
    {
        vel.z = 0.0F;
        item_gobj = PEACH_SPAWN_TURNIP(fighter_gobj, &DObjGetStruct(fighter_gobj)->translate.vec.f, &vel, 0);
    }

    if (item_gobj != NULL)
    {
        PEACH_PICKUP(item_gobj, fighter_gobj);
    }

    PEACH_SKIP_GFX(0);
}
void rmxPeachDSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Item spawn phase (triggered when moveset flag0 is set) */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        rmxPeachDSPCreateAndAssignItem(fighter_gobj);
        fp->motion_vars.flags.flag0 = 0;
        return;
    }

    /* 2. Bingo voice check phase (triggered when moveset flag1 is set) */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        fp->motion_vars.flags.flag1 = 0;
        if (fp->item_gobj != NULL)
        {
            ITStruct *ip = itGetStruct(fp->item_gobj);

            if (ip->kind == ITEM_KIND_TURNIP)
            {
                /* Check for Stitch-face turnip base damage (30) */
                if (PEACH_DAMAGE(ip) == TURNIP_STITCH_BASE_DAMAGE)
                {
                    func_800269C0_275C0(FGM_PEACH_BINGO);
                }
            }
        }
        return;
    }

    /* 3. Animation end check: transition to wait or fall */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
