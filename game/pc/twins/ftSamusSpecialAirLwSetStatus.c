/* SRD twin of src/remix/hook-parents/ftSamusSpecialAirLwSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 2da4649821c9356bdc9087c540612060bc46be114eaf707e88c399e29fc32430
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftSamusSpecialAirLwSetStatus -> BSR's ftSamusSpecialAirLwSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftSamusSpecialAirLwSetStatus (vanilla 0x8015E274, ovl3, ROM 0x0D8CB4, 156 bytes).
// Vanilla body from ref/ssb-decomp-re ftsamusspeciallw.c with one Remix 2.0.1 patch (fragment 0x8054839C, `j` at
// 0x8015E284, returns to 0x8015E28C). Live-in: s0 = fp, set by the parent.
#include <ft/fighter.h>
#include <ft/ftchar/ftsamus/ftsamus.h>
#include "rmx.h"

#define RMX_FKIND_DSAMUS     0x22
#define RMX_DSAMUS_DSP_AIR   0xE8     // DSamus.Action.DSPAir

extern void ftSamusSpecialLwInitStatusVars(FTStruct *fp);

void rmxHP_ftSamusSpecialAirLwSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;

    // DSamusDSP.air_action_patch_ (DSamusSpecial.asm:887): Dark Samus takes her own aerial bomb action
    ftMainSetStatus(fighter_gobj, (fp->fkind == RMX_FKIND_DSAMUS) ? RMX_DSAMUS_DSP_AIR : nFTSamusStatusSpecialAirLw, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftSamusSpecialLwInitStatusVars(fp);

    fp->physics.vel_air.y = FTSAMUS_BOMB_VEL_Y_BASE - FTSAMUS_BOMB_VEL_Y_SUB;

    ftPhysicsClampAirVelX(fp, attr->air_speed_max_x * FTSAMUS_BOMB_DRIFT);

    fp->jumps_used = attr->jumps_max;
    fp->status_vars.samus.speciallw.unused = TRUE;
}
