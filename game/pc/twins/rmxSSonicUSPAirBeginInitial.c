/* SRD twin of src/remix/callee/rmxSSonicUSPAirBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 31ba729e8d79433e6ab4de01604b3e7dcdb9bd7024ae619e1aad0ac034db4898
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): SSonicUSP.air_begin_initial_ (0x805614E8), rmxSSonicUSPAirBeginInitial from src/remix/verified/bulk134_ssonicusp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#define RMX_P0_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_P0_F32(fp, off) (*(f32 *)((u8 *)(fp) + (off)))
void rmxSSonicUSPAirBeginInitial(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    u32 count = (u32)RMX_AM(RMX_P0_S32, fp, 0x0ADC, passive_vars.mario.is_expend_tornado);

    if (count < 2)
    {
        RMX_AM(RMX_P0_S32, fp, 0x0ADC, passive_vars.mario.is_expend_tornado) = count + 1;
        ftMainSetStatus(gobj, 0x103, 0.0F, 1.0F, 0);
        ftMainPlayAnimEventsAll(gobj);
        fp = ftGetStruct(gobj);
        RMX_AM(RMX_P0_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
        RMX_AM(RMX_P0_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
        RMX_AM(RMX_P0_S32, fp, 0x0184, motion_vars.flags.flag2) = 0;
        RMX_AM(RMX_P0_F32, fp, 0x0048, physics.vel_air.x) = RMX_AM(RMX_P0_F32, fp, 0x0048, physics.vel_air.x) * 0.5F;
        RMX_AM(RMX_P0_F32, fp, 0x004C, physics.vel_air.y) = RMX_AM(RMX_P0_F32, fp, 0x004C, physics.vel_air.y) * 0.5F;
        RMX_BC(u8, fp, 0x018D, ~7, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
    }
}
