/* SRD twin of src/remix/hook-parents/ftCommonAttack11ProcInterrupt.c (written by make_twin.py).
 * source-sha256-lf: fce738902851e196d02e06b69d4ae52c2c4750b0d87b4e4f6072ba400277d6b8
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAttack11ProcInterrupt -> BSR's ftCommonAttack11ProcInterrupt through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonAttack11ProcInterrupt
#include <ft/fighter.h>
#include <it/item.h>
#include "rmx.h"

#define RMX_FTKIND_EPIKA 0x2D
#define RMX_FTKIND_JPIKA 0x32

void rmxHP_ftCommonAttack11ProcInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->status_vars.common.attack1.interrupt_catch_timer < 2)
    {
        fp->status_vars.common.attack1.interrupt_catch_timer++;

        if (ftCommonCatchCheckInterruptAttack11(fighter_gobj) != FALSE)
        {
            return;
        }
    }
    if (ftCommonAttack100StartCheckInterruptCommon(fighter_gobj) == FALSE)
    {
        if ((fp->fkind == nFTKindPikachu) || (fp->fkind == nFTKindNPikachu) ||
            (fp->fkind == RMX_FTKIND_EPIKA) || (fp->fkind == RMX_FTKIND_JPIKA))
        {
            if (ftCommonAttack11CheckGoto(fighter_gobj) != FALSE)
            {
                return;
            }
        }
        else ftCommonAttack12CheckGoto(fighter_gobj);
    }
}
