/* SRD twin of src/remix/hook-parents/ftSamusSpecialLwInitStatusVars.c (written by make_twin.py).
 * source-sha256-lf: 136c0637b3b93f47a8b94758dde80f26163dedb825952f36f2526565e4318979
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialLwInitStatusVars -> BSR's ftSamusSpecialLwInitStatusVars through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftSamusSpecialLwInitStatusVars
// Folds DSamusDSP.init_variables_patch_: Dark Samus down special also clears motion vars 0x180 and 0x184
// (BattleShip-Remix: flags.flag1 / flag2), after vanilla's flag0 (0x17C).
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

void rmxHP_ftSamusSpecialLwInitStatusVars(FTStruct *fp)
{
    fp->motion_vars.flags.flag0 = FALSE;
    *(s32 *)(RMX_ATP(fp, 0x180, motion_vars.flags.flag1)) = 0;
    *(s32 *)(RMX_ATP(fp, 0x184, motion_vars.flags.flag2)) = 0;
}
