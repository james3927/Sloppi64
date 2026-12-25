/* SRD twin of src/remix/callee/rmxSlippyNSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9fc42dae0c939b9e8dacb20f03179ac3ad9e97180fd73b7e2cdcb1f018842383
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SlippyNSP.main_ (0x80576000), rmxSlippyNSPMain from src/remix/verified/slippy_nsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH25_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <mp/mpcommon.h>
#include <gm/gmdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include "rmx.h"
#define FTSLIPPY_BLASTER_HOLD_JOINT         17   /* Blaster hold joint (matches Fox blaster joint) */
#ifdef PORT
extern void ftRemixSlippyNSPCreateLaser(GObj *, FTStruct *, Vec3f *);
static void rmxSlippyNSPLaserStageSetting(GObj *g, Vec3f *pos)
{
    ftRemixSlippyNSPCreateLaser(g, ftGetStruct(g), pos);
}
#else
extern void rmxSlippyNSPLaserStageSetting(GObj *fighter_gobj, Vec3f *pos);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH25_H_ */
void rmxSlippyNSPMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f pos;

    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;

        pos.x = 0.0F;
        pos.y = 32.0F;
        pos.z = 340.0F;

        gmCollisionGetFighterPartsWorldPosition(fp->joints[FTSLIPPY_BLASTER_HOLD_JOINT], &pos);
        rmxSlippyNSPLaserStageSetting(fighter_gobj, &pos);
    }

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
