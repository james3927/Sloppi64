/* SRD twin of src/remix/callee/rmxCrashNSPGroundMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 18da67c8acabb2fe24b63748a964f432405d5ed6cf6bed80555efa4cf2667666
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.ground_main_ (0x8057FD18), rmxCrashNSPGroundMain from src/remix/verified/crash_nsp_ground_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftmain.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define CRASH_NSP_ITEM_FLING_VEL_X              300.0F
#define FGM_CRASH_ITEM_THROW                    0x5BD
#ifdef PORT
extern void CrashNSP_ground_to_air_jump_(GObj *fighter_gobj); RMX_XL(CrashNSP_ground_to_air_jump_, ftRemixCrashNSPGroundToAirJump)
static void rmxCrashNSPGroundToAirJump(GObj *fighter_gobj)
{
    CrashNSP_ground_to_air_jump_(fighter_gobj);
}
#else
void rmxCrashNSPGroundToAirJump(void *arg0);
#endif
#ifdef PORT
extern GObj *CrashNSP_spin_detect_item_(GObj *fighter_gobj); RMX_XL(CrashNSP_spin_detect_item_, ftRemixCrashNSPFindSpinItem)
static GObj *rmxCrashNSPSpinDetectItem(GObj *fighter_gobj)
{
    return CrashNSP_spin_detect_item_(fighter_gobj);
}
#else
GObj *rmxCrashNSPSpinDetectItem(GObj *fighter_gobj);
#endif
#ifdef PORT
extern void CrashNSP_item_fling_(GObj *item_gobj); RMX_XL(CrashNSP_item_fling_, ftRemixCrashNSPSetItemFlung)
static void rmxCrashNSPItemFling(GObj *item_gobj)
{
    CrashNSP_item_fling_(item_gobj);
}
#else
void rmxCrashNSPItemFling(GObj *item_gobj);
#endif
void rmxCrashNSPGroundMain(GObj *fighter_gobj)
{
    FTStruct *fp;
    GObj *item_gobj;

    /* 1. Animation frame check */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
    else
    {
        /* 2. Jump input check */
        fp = ftGetStruct(fighter_gobj);
        if (fp->motion_vars.flags.flag1 == 0)
        {
            if (ftCommonKneeBendGetInputTypeCommon(fp) != 0)
            {
                rmxCrashNSPGroundToAirJump(fighter_gobj);
                return;
            }
        }
    }

    /* 3. Nearby item detection & fling */
    item_gobj = rmxCrashNSPSpinDetectItem(fighter_gobj);
    if (item_gobj != NULL)
    {
        DObj *player_dobj = DObjGetStruct(fighter_gobj);
        DObj *item_dobj = DObjGetStruct(item_gobj);
        ITStruct *ip = itGetStruct(item_gobj);

        if (player_dobj->translate.vec.f.x <= item_dobj->translate.vec.f.x)
        {
            ip->physics.vel_air.x = CRASH_NSP_ITEM_FLING_VEL_X; /* 300.0F (0x43960000) */
        }
        else
        {
            ip->physics.vel_air.x = -CRASH_NSP_ITEM_FLING_VEL_X; /* -300.0F (0xC3960000) */
        }

        rmxCrashNSPItemFling(item_gobj);
        func_800269C0_275C0(FGM_CRASH_ITEM_THROW);
    }
}
