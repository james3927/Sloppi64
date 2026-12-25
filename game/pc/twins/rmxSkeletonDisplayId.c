/* SRD twin of src/remix/hook-parents/ftDisplayMainDrawAll.c (skeleton_display_layout.py).
 * source-sha256-lf: aec9ab3d95793437c40747d733ec50d7983d1577f88a7db146a259e75da4171f
 * PC shares only the skeleton ID calculation across the two draw sites. */
#ifdef PORT
#include <ft/fighter.h>
#include <gm/gmremixpanel.h>
#include "rmx.h"

#define RMX_SKELETON_ENABLED(fp) rmxSkeletonEnableForPort(REMIX_PANEL_SKELETON, (fp)->player)

s32 rmxSkeletonDisplayId(FTStruct *fp)
{
    /* Only bits 28 and 27 of the console word survive the extraction.
     * Read the native bitfield without loading any neighboring flags. */
    u32 skel_word = (u32)fp->colanim.skeleton_id << 27;
    s32 skeleton_id;

#else
#define RMX_SKELETON_ENABLED(fp) rmxSkeletonEnableForPort[(fp)->player]
// Hook parent: ftDisplayMainDrawAll (ft/ftdisplaymain.c, ovl2 vram 0x800F24A0, rom 0x06DCA0, 228 bytes).
// Folds both Remix 2.0.1 hooks:
//   0x800F24B0 jal 0x804EA164 Skeleton.skeleton_mode_1_ (forces skeleton_id bitfield word = 0x08000000 -> id 1 when Skeleton.enable_for_port[fp->player] != 0)
//   0x800F253C j   0x80509370 SwordTrail.second_check_ (also draws afterimage for custom sword trail IDs 2..22)
#include <ft/fighter.h>

extern void ftDisplayMainDrawSkeleton(DObj *dobj);
extern void ftDisplayMainDrawDefault(DObj *dobj);
extern void ftDisplayMainDrawAfterImage(FTStruct *fp);
extern u32 rmxSkeletonEnableForPort[];

void rmxHP_ftDisplayMainDrawAll(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    u32 skel_word = *(u32 *)((u8 *)fp + 0xA88);
    s32 skeleton_id;

#endif
    if (RMX_SKELETON_ENABLED(fp) != 0)
    {
        skel_word = 0x08000000U;
    }
    skeleton_id = (skel_word << 3) >> 30;
#ifdef PORT
    return skeleton_id;
}
#else

    if
    (
        (skeleton_id)                                   &&
        (attr->skeleton != NULL)                        &&
        (attr->skeleton[skeleton_id] != NULL)           &&
        (fp->joints[(s32)(attr->skeleton[0])] != NULL)  &&
        (fp->joints[(s32)(attr->skeleton[0])]->dl != NULL)
    )
    {
        ftDisplayMainDrawSkeleton(DObjGetStruct(fighter_gobj));
    }
    else ftDisplayMainDrawDefault(DObjGetStruct(fighter_gobj));

    if (fp->afterimage.drawstatus >= 2)
    {
        u8 is_itemswing = fp->afterimage.is_itemswing;

        if ((is_itemswing >= 2) && (is_itemswing < 23))
        {
            ftDisplayMainDrawAfterImage(fp);
        }
        else
        {
            switch (is_itemswing)
            {
            case FALSE:
                ftDisplayMainDrawAfterImage(fp);
                break;

            case TRUE:
                ftDisplayMainDrawAfterImage(fp);
                break;
            }
        }
    }
}
#endif
