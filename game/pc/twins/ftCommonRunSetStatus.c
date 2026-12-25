/* SRD twin of src/remix/hook-parents/ftCommonRunSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 610c1287a9e09d68b0afd69b79b642c7d64e2ce91462e74e7f75a08d7f35d7e4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonRunSetStatus -> BSR's ftCommonRunSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonRunSetStatus
#include <ft/fighter.h>
#include "rmx.h"

void rmxHP_ftCommonRunSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftMainSetStatus(fighter_gobj, nFTCommonStatusRun, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);

    fp->physics.vel_ground.x = fp->attr->run_speed;
    fp->physics.vel_ground.x *= 1.0F + ((f32 *)RMX_RA(0x80504FA4))[0] * (((f32 *)RMX_RA(0x80504F54))[fp->player] - 1.0F);
}
