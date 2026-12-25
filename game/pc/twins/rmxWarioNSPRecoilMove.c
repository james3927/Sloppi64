/* SRD twin of src/remix/callee/rmxWarioNSPRecoilMove.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9e60e733ab331cd2503231566beb42cebdb3209e246e34f43fb8b9194118d4df
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WarioNSP.recoil_move_ (0x8054510C), rmxWarioNSPRecoilMove from src/remix/verified/wario_nsp_recoil_move.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH30_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include "rmx.h"
#define FTKIND_WARIO        33   /* 0x21: Wario */
#define WARIO_NSP_RECOIL_X_FACTOR           0.96875F       /* 0x3F78: float 0.96875 */
#define WARIO_NSP_RECOIL_Y_BOOST_WARIO      1.25F          /* 0x3FA0: float 1.25 */
#define WARIO_NSP_RECOIL_Y_BOOST_KIRBY      0.550000012F   /* 0x3F0CCCCD: float 0.55 */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH30_H_ */
void rmxWarioNSPRecoilMove(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 y_boost;

    /* Check if special recoil movement has ended */
    if (fp->motion_vars.flags.flag1 != 0)
    {
        return;
    }

    /* Decelerate horizontal air velocity by factor 0.96875F */
    fp->physics.vel_air.x *= WARIO_NSP_RECOIL_X_FACTOR;

    /* Select character-specific vertical lift boost */
    if (fp->fkind == FTKIND_WARIO)
    {
        y_boost = WARIO_NSP_RECOIL_Y_BOOST_WARIO;
    }
    else
    {
        y_boost = WARIO_NSP_RECOIL_Y_BOOST_KIRBY;
    }

    /* Apply vertical boost to soften fall */
    fp->physics.vel_air.y += y_boost;
}
