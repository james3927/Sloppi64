/* SRD twin of pc/callee/rmxGoemonNSPAirControl.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 21ec728fc6787740915b8ad4470448185ca204f0bc91268c46f89a81d155c618
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.air_control_ (0x80570AC8), rmxGoemonNSPAirControl from src/remix/verified/bulk059_goemonnsp_p1.c.
#ifndef PORT
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_G_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
/* a0 and a1 carry the fighter and its attributes, respectively. */
#ifdef PORT
void rmxGoemonNSPAirControl(FTStruct *arg0, FTAttributes *arg1)
#else
void rmxGoemonNSPAirControl(GObj *arg0, FTStruct *arg1)
#endif
{
    ftPhysicsClampAirVelXStickRange((FTStruct *)arg0, 8, RMX_AM(RMX_G_F32, arg1, 0x4C, air_accel), 28.0F);
}
