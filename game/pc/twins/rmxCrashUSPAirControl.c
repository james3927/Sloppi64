/* SRD twin of pc/callee/rmxCrashUSPAirControl.c (callee twin, written by make_callee.py).
 * source-sha256-lf: da6f2891fc46e9b605a24ced03ee4d7498f51e7c6cccb5a86dfdd62c8f8ad252
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashUSP.air_control_ (0x80580800), rmxCrashUSPAirControl from src/remix/verified/bs_003_crashusp_air_control.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include "rmx.h"
void rmxCrashUSPAirControl(FTStruct *fp)
{
    union { u32 u; f32 f; } accel;
    union { u32 u; f32 f; } speed;

    if (*(s32 *)RMX_AT(fp, 0x180, motion_vars.flags.flag1) != 0)
    {
        accel.u = 0x3D4D0000;
        speed.u = 0x41A00000;
    }
    else
    {
        accel.u = 0x3DA40000;
        speed.u = 0x42400000;
    }
    ftPhysicsClampAirVelXStickRange(fp, 8, accel.f, speed.f);
}
