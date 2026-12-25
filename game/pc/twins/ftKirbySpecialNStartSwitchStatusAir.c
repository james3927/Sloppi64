/* SRD twin of src/remix/hook-parents/ftKirbySpecialNStartSwitchStatusAir.c (written by make_twin.py).
 * source-sha256-lf: 1e8207c69332554b49e3b5be9b64514bb128f961ddbe7394986df6ca043462af
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftKirbySpecialNStartSwitchStatusAir -> BSR's ftKirbySpecialNStartSwitchStatusAir through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftKirbySpecialNStartSwitchStatusAir
// Folds DededeNSP.inhale_begin_ground_to_air_: Dedede (Remix fkind 0x40) takes its own air status 0xF0; Kirby
// wearing a hat id >= 0x20 (Dedede hat; the byte is loaded signed and compared unsigned, so a negative id also
// counts) takes 0x174; otherwise the vanilla 0x116.
#include <ft/fighter.h>
#include <reloc_data.h>
#include "rmx.h"

void rmxHP_ftKirbySpecialNStartSwitchStatusAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;

    mpCommonSetFighterAir(fp);

    if (*(s32 *)(RMX_AT(fp, 0x8, fkind)) == 0x40)
    {
        status_id = 0xF0;
    }
    else if ((u32)(s32)*(s8 *)(RMX_AT(fp, 0x980, modelpart_status[2].modelpart_id_base)) < 0x20)
    {
        status_id = 0x116;
    }
    else
    {
        status_id = 0x174;
    }
    ftMainSetStatus(fighter_gobj, status_id, fighter_gobj->anim_frame, 1.0F, 0x824);
    ftKirbySpecialNGotoSetCatchParams(fighter_gobj);
}
