/* SRD twin of pc/callee/rmxCrashUSPAirFriction.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 55c73807c1f2682360235248cd3f1ccfd6622bc9ac970ac354a6cf2ea8948e2f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashUSP.air_friction_ (0x80580834), rmxCrashUSPAirFriction from src/remix/verified/bulk026_crashusp.c.
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include "rmx.h"
#ifdef PORT
/* The caller passes the fighter struct in a0. Only the drag field of the
 * N64 stack object is used. Give the host its own typed layout. */
void rmxCrashUSPAirFriction(FTStruct *fp)
{
    FTAttributes friction_attr = { 0 };

    friction_attr.air_friction = 2.0F;
    ftPhysicsApplyAirVelXFriction(fp, &friction_attr);
}
#else
void rmxCrashUSPAirFriction(GObj *fighter_gobj)
{
    struct
    {
        u8 pad[0x54];
        f32 air_drag;
        u8 pad2[0x20];
    } fake;

    fake.air_drag = 2.0F;
    ftPhysicsApplyAirVelXFriction((FTStruct *)fighter_gobj, (FTAttributes *)&fake);
}
#endif
