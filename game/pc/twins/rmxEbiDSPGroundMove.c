/* SRD twin of src/remix/callee/rmxEbiDSPGroundMove.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f5ddb6d5c7957638b91b689e5029597db111cc7a391ad056af1a589854d57663
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiDSP.ground_move_ (0x8057B9EC), rmxEbiDSPGroundMove from src/remix/verified/ebi_dsp_ground_move.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH64_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/obj.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define EBI_DSP_DECEL                           0.875f      /* 0x3F600000: aerial friction velocity dampening */
#define EBI_DSP_BEGIN                           1           /* 0x0001: BEGIN moveset phase at offset 0x0184 (flag2) */
#define EBI_DSP_INITIAL_X_SPEED                 90.0f       /* 0x42B40000: initial horizontal launch speed */
#define EBI_DSP_INITIAL_Y_SPEED                 180.0f      /* 0x43340000: initial vertical launch speed */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH64_H_ */
void rmxEbiDSPGroundMove(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /* 1. Dampen horizontal aerial velocity */
    fp->physics.vel_air.x *= EBI_DSP_DECEL;

    /* 2. Check BEGIN phase from moveset command 0x5C */
    if (fp->motion_vars.flags.flag2 == EBI_DSP_BEGIN)
    {
        fp->physics.vel_air.y *= EBI_DSP_DECEL;
    }

    /* 3. Check launch detonation trigger from moveset command 0x54 */
    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;
        fp->physics.vel_air.x = EBI_DSP_INITIAL_X_SPEED * (f32)fp->lr;
        fp->physics.vel_air.y = EBI_DSP_INITIAL_Y_SPEED;
        mpCommonSetFighterAir(fp);
    }
}
