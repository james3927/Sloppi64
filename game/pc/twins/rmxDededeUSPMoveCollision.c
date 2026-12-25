/* SRD twin of src/remix/callee/rmxDededeUSPMoveCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 055242a93568fc66d665bc1cb21791d01806262c00c4499b926afa6df60c7c55
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeUSP.move_collision_ (0x8056C8C8), rmxDededeUSPMoveCollision from src/remix/verified/dedede_usp_move_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH50_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftfox/ftfoxfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define DEDEDE_ACTION_USP_LAND                  230 /* 0x00E6: King Dedede USP Landing (Action.USP_LAND) */
#define DEDEDE_ACTION_USP_CEILING_BONK          258 /* 0x0102: King Dedede USP Ceiling Bonk (Action.USP_CEILING_BONK) */
#define DEDEDE_USP_CEILING_BONK_FGM             0x0134  /* Ceiling collision impact sound effect */
#ifndef PORT  /* rmx_pc_decls.h declares it for the PC */
extern void *RMX_XN(func_800269C0_275C0)(u16 fgm_id);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH50_H_ */
void rmxDededeUSPMoveCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* Test environmental collision clipping */
    if (RMX_CF(0x800DE87C, sb32 (*)(GObj*), mpCommonCheckFighterCeilHeavyCliff)(fighter_gobj) != FALSE) /* mpCommonCheckFighterCeilHeavyCliff, 1 arg; absolute call since the manifest lacks the symbol */
    {
        /* Floor collision: touchdown on ground surface */
        if (fp->coll_data.mask_stat & MAP_FLAG_FLOOR)
        {
            mpCommonSetFighterGround(fp);
            ftMainSetStatus(fighter_gobj, DEDEDE_ACTION_USP_LAND, 0.0F, 1.0F, 0);
            fp->physics.vel_ground.x = 0.0F;
            return;
        }

        /* Cliff / ledge collision: grab cliff */
        if (fp->coll_data.mask_stat & MAP_FLAG_CLIFF_MASK)
        {
            ftCommonCliffCatchSetStatus(fighter_gobj);
            return;
        }

        /* Ceiling collision: bonk against ceiling surface */
        if (fp->coll_data.mask_stat & MAP_FLAG_CEIL)
        {
            ftMainSetStatus(fighter_gobj, DEDEDE_ACTION_USP_CEILING_BONK, 0.0F, 1.0F, 0);
            func_800269C0_275C0(DEDEDE_USP_CEILING_BONK_FGM);
            return;
        }
    }
}
