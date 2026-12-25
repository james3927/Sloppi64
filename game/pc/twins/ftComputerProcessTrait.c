/* SRD twin of src/remix/hook-parents/ftComputerProcessTrait.c (written by make_twin.py).
 * source-sha256-lf: b93d6c64b949bb61b610b59aa91a3ece2c7854eb578af15ae8d9ffaf2334bd31
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftComputerProcessTrait -> BSR's ftComputerProcessTrait through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Vanilla src/ft/ftcomputer.c with AI.level_ten.force_objective_attack
 * (src/AI.asm:3891). The jump replaces the short RNG call. Its delay
 * slot still stores the wait. The earlier syUtilsRandFloat leaves fp
 * in a0 for the unsigned level load at offset 0x13. */
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftComputerProcessTrait(FTStruct *fp)
{
    FTComputer *com = &fp->computer;

    switch (com->trait)
    {
    case nFTComputerTraitDefault:
        if (com->behavior_change_wait == 0)
        {
            com->behavior_change_wait = (syUtilsRandFloat() * 900.0F) + 900.0F;

            /* Levels 10 and above force zero without advancing the RNG again. */
            switch (((fp->level < 10) ? syUtilsRandUShort() : 0) & 3)
            {
            case 0:
                com->behavior = nFTComputerBehaviorDefault;
                break;

            case 1:
                com->behavior = nFTComputerBehaviorUnk2;
                break;

            case 2:
                com->behavior = nFTComputerBehaviorAlly;
                com->behavior_change_wait >>= 2;
                break;

            case 3:
                com->behavior = nFTComputerBehaviorCaptain;
                break;
            }
        }
        break;

    case nFTComputerTraitLink:
#if defined(REGION_US)
        if ((fp->percent_damage >= 14) || (com->behavior_change_wait == 0))
#else
        if ((fp->percent_damage >= 20) || (com->behavior_change_wait == 0))
#endif
        {
            com->behavior = nFTComputerBehaviorDefault;
        }
        else com->behavior = nFTComputerBehaviorStand;
        break;

    case nFTComputerTraitYoshiTeam:
        com->behavior = nFTComputerBehaviorYoshiTeam;
        break;

    case nFTComputerTraitKirbyTeam:
        com->behavior = nFTComputerBehaviorKirbyTeam;
        break;

    case nFTComputerTraitPolyTeam:
        com->behavior = nFTComputerBehaviorPolyTeam;
        break;

    case nFTComputerTraitMarioBros:
        if (fp->fkind == nFTKindMario)
        {
            com->behavior = nFTComputerBehaviorDefault;
        }
        else com->behavior = nFTComputerBehaviorAlly;
        break;

    case nFTComputerTraitGDonkey:
        com->behavior = nFTComputerBehaviorDefault;
        break;

    case nFTComputerTraitUnk1:
        com->behavior = nFTComputerBehaviorUnk2;
        break;

    case nFTComputerTraitBonus3:
        com->behavior = nFTComputerBehaviorBonus3;
        break;

    case nFTComputerTraitAlly:
        com->behavior = nFTComputerBehaviorAlly;
        break;

    case nFTComputerTraitNone:
        break;
    }
}
