/* SRD twin of src/remix/hook-parents/mpCommonRunFighterSpecialCollisions.c (written by make_twin.py).
 * source-sha256-lf: 4962e9ec644fc2b2cdcad049fdb891503c320a0b442fed0d9c6e0b5afaf66cf5
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_mpCommonRunFighterSpecialCollisions -> BSR's mpCommonRunFighterSpecialCollisions through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Vanilla mp/mpcommon.c (ovl2, 596 bytes) with the cliff hooks from
 * LedgeTrump.asm lines 22 and 86 and Peach/Peach.asm line 579. */
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <it/item.h>
#include "rmx.h"

extern u32 rmxToggleLedgeTrumpArr[];
extern GObj *RMX_XN(rmxPlayerOnCliff);
extern u32 rmxPeachLedgeFlag;
extern u32 RMX_XN(rmxLedgeGrabTracker)[4];

#define rmxToggleLedgeTrump (rmxToggleLedgeTrumpArr[1])

typedef sb32 (*RmxProcPass)(GObj *);

/* Keep the five-argument status call out of the collision frame. The hook
 * reloads both the fighter and the list cursor via player_on_cliff. */
static GObj *rmxTrumpCliffHolder(GObj *holder, FTStruct *fp)
{
    RMX_LEDGE_SAVE(holder);
    ftMainSetStatus(fp->fighter_gobj, nFTCommonStatusDamageAir3, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);

    fp = ftGetStruct(rmxPlayerOnCliff);
    fp->physics.vel_air.y = 50.0F;
    fp->physics.vel_air.x = (50.0F * (f32)fp->lr) * -1.0F;
    fp->status_vars.common.damage.hitstun_tics = 30;
    return rmxPlayerOnCliff;
}

sb32 rmxHP_mpCommonRunFighterSpecialCollisions(MPCollData *coll_data, GObj *fighter_gobj, u32 flags)
{
    FTStruct *this_fp = ftGetStruct(fighter_gobj);
    GObj *cliffcatch_gobj;
    FTStruct *cliffcatch_fp;
    s32 unused;
    sb32 is_ceilstop = FALSE;
    sb32 is_collide;

    if (mpProcessCheckTestLWallCollisionAdjNew(coll_data) != FALSE)
    {
        mpProcessRunLWallCollisionAdjNew(coll_data);
    }
    if (mpProcessCheckTestRWallCollisionAdjNew(coll_data) != FALSE)
    {
        mpProcessRunRWallCollisionAdjNew(coll_data);
    }
    if (mpProcessCheckTestCeilCollisionAdjNew(coll_data) != FALSE)
    {
        mpProcessRunCeilCollisionAdjNew(coll_data);

        if (coll_data->mask_stat & MAP_FLAG_CEIL)
        {
            mpProcessRunCeilEdgeAdjust(coll_data);
        }
        if ((flags & MAP_PROC_TYPE_CEILHEAVY) && (this_fp->physics.vel_air.y >= 30.0F))
        {
            coll_data->mask_curr |= MAP_FLAG_CEILHEAVY;

            is_ceilstop = TRUE;

            coll_data->is_coll_end = TRUE;
        }
    }
    /* Load the sMPCommonProcPass slot from mpcommon.c with its declared type. */
    is_collide = (flags & MAP_PROC_TYPE_PASS)
        ? mpProcessCheckTestFloorCollisionAdjNew(coll_data, RMX_LEDGE_PASS(), fighter_gobj)
        : mpProcessRunFloorCollisionAdjNewNULL(coll_data);

    if (is_collide != FALSE)
    {
        if (flags & MAP_PROC_TYPE_PROJECT)
        {
            mpProcessSetCollideFloor(coll_data);

            if (coll_data->mask_stat & MAP_FLAG_FLOOR)
            {
                mpProcessRunFloorEdgeAdjust(coll_data);
            }
            else mpProcessSetCollProjectFloorID(coll_data);
        }
        else
        {
            mpProcessSetLandingFloor(coll_data);
            mpCommonSetFighterLandingParams(fighter_gobj);

            if (coll_data->mask_stat & MAP_FLAG_FLOOR)
            {
                mpProcessRunFloorEdgeAdjust(coll_data);

                coll_data->is_coll_end = TRUE;

                return TRUE;
            }
        }
    }
    else mpProcessSetCollProjectFloorID(coll_data);

    if ((flags & MAP_PROC_TYPE_CLIFF) && (this_fp->cliffcatch_wait == 0))
    {
        if ((mpProcessCheckTestLCliffCollision(coll_data) != FALSE) || (mpProcessCheckTestRCliffCollision(coll_data) != FALSE))
        {
            cliffcatch_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];

            while (cliffcatch_gobj != NULL)
            {
                if (cliffcatch_gobj != fighter_gobj)
                {
                    cliffcatch_fp = ftGetStruct(cliffcatch_gobj);

                    if (cliffcatch_fp->is_cliff_hold &&
                        (this_fp->coll_data.cliff_id == cliffcatch_fp->coll_data.cliff_id) &&
                        (this_fp->lr == cliffcatch_fp->lr))
                    {
                        /* With trump enabled every holder allows the search to continue. */
                        if (rmxToggleLedgeTrump == 0)
                        {
                            return is_ceilstop;
                        }
                        if ((cliffcatch_fp->status_id == nFTCommonStatusCliffCatch) ||
                            (cliffcatch_fp->status_id == nFTCommonStatusCliffWait))
                        {
                            cliffcatch_gobj = rmxTrumpCliffHolder(cliffcatch_gobj, cliffcatch_fp);
                        }
                    }
                }
                cliffcatch_gobj = cliffcatch_gobj->link_next;
            }
            /* Peach reloads the arriving fighter here. The landing routine
             * leaves this same pointer in v0 for track_ledge_grabs. */
            this_fp = ftGetStruct(fighter_gobj);
            if ((this_fp->fkind == 0x49) || (this_fp->fkind == 0x5F))
            {
                rmxPeachLedgeFlag = TRUE;
            }
            mpCommonSetFighterLandingParams(fighter_gobj);

            coll_data->is_coll_end = TRUE;
            RMX_LEDGE_COUNT(this_fp);

            return TRUE;
        }
    }
    return is_ceilstop;
}
