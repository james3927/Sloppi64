/* SRD twin of src/remix/callee/rmxRoyDSPEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 05956e81261b6ea10bbcd06630ced9b8ea9727f486cff13e1bd035180ae7f750
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): RoyDSP.end_main_ (0x80585D8C), rmxRoyDSPEndMain from src/remix/verified/roy_dsp_end_main.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_ROY_CHARGE_LEVEL_OFFSET         0x0B18 /* Charge level offset in player struct */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH25_H_ */
void rmxRoyDSPEndMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 charge_level;
    s32 bonus_damage;
    s32 shield_damage;
    s32 i;

    if (fp->motion_vars.flags.flag2 != 0)
    {
        ftParamUpdateDamage(fp, 10);
        fp->motion_vars.flags.flag2 = 0;
    }

    charge_level = *(s32 *)RMX_SX(fp, 0x0B18, status_vars, 0);
    shield_damage = charge_level + 8;
    bonus_damage = charge_level * 2;

    for (i = 0; i < 4; i++)
    {
        if (fp->attack_colls[i].attack_state == nGMAttackStateNew)
        {
            fp->attack_colls[i].damage += bonus_damage;
            fp->attack_colls[i].shield_damage = shield_damage;
            shield_damage >>= 1;
        }
    }

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
