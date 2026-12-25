/* SRD twin of src/remix/callee/rmxPeachNSPAirPhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e83cedf7076e7b3ac3e4c73bdaf69b6e7ce5b0dde63cce3a93f504100f821ffa
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachNSP.air_physics_ (0x80583DC0), rmxPeachNSPAirPhysics from src/remix/verified/peach_nsp_air_physics.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH31_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <ef/efmanager.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define PEACH_NSP_PHASE_BEGIN_MOVE              1   /* Startup transition phase */
#define PEACH_NSP_PHASE_MOVE                    2   /* Active forward dash phase */
#define PEACH_NSP_PHASE_END_MOVE                3   /* Deceleration phase */
#define PEACH_NSP_PHASE_END                     4   /* Recovery / ending phase */
#define PEACH_NSP_AIR_SPEED                     48.0F /* 0x42400000: Standard dash horizontal velocity */
#define PEACH_NSP_AIR_SMASH_SPEED               60.0F /* 0x42700000: Smash-input dash horizontal velocity */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH31_H_ */
void rmxPeachNSPAirPhysics(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    switch (fp->motion_vars.flags.flag2)
    {
    case PEACH_NSP_PHASE_BEGIN_MOVE:
    {
        f32 speed = RMX_AM(RMX_FP_S32, fp, 0x0B18, status_vars.common.dead.wait) ? PEACH_NSP_AIR_SMASH_SPEED : PEACH_NSP_AIR_SPEED;

        fp->physics.vel_air.x = speed * (f32)fp->lr;
        fp->physics.vel_air.y = 0.0F;
        fp->motion_vars.flags.flag2 = PEACH_NSP_PHASE_MOVE;
        break;
    }

    case PEACH_NSP_PHASE_MOVE:
        /* Velocity preserved; no physics modifications during active dash */
        break;

    case PEACH_NSP_PHASE_END_MOVE:
        fp->physics.vel_air.x *= 0.5F;
        /* PeachNSP.air_end_physics_ (0x80583E74): gravity + Peach-specific air friction, not the stock clamp */
        ((void (*)(GObj *))RMX_VS(0x80583E74, ftRemixPeachNSPEndAirPhysics))(fighter_gobj);
        fp->motion_vars.flags.flag2 = PEACH_NSP_PHASE_END;
        break;

    case PEACH_NSP_PHASE_END:
        /* PeachNSP.air_end_physics_ (0x80583E74): gravity + Peach-specific air friction, not the stock clamp */
        ((void (*)(GObj *))RMX_VS(0x80583E74, ftRemixPeachNSPEndAirPhysics))(fighter_gobj);
        break;

    default:
        ftPhysicsApplyAirVelDrift(fighter_gobj);
        break;
    }
}
