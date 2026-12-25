/* SRD twin of src/remix/callee/rmxPeachFloatCheckFloat.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7f66d6e37a651a0affe9bda05a8c3b854f3ce342dfa82234e9f16e3bb00aeb2e
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PeachFloat.check_float_ (0x805830F4), rmxPeachFloatCheckFloat from src/remix/verified/b2_09_peachfloat_check_float.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPeachFloatInitial from src/remix/verified/bulk104_peachfloat.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPeachFloatInitial srd_pull_rmxPeachFloatCheckFloat_rmxPeachFloatInitial
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
void rmxPeachFloatInitial(GObj *fighter_gobj);
sb32 rmxPeachFloatCheckFloat(GObj *gobj)
{
    FTStruct *fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));
    s32 id = RMX_AM(RMX_FP_S32, fp, 0x8, fkind);
    s32 status;

    if ((id == 0x5F) || (id == 0x49))
    {
        if (RMX_AM(RMX_FP_S32, fp, 0xADC, passive_vars.purin.unk_0x0) == 0)
        {
            if ((*(s16 *)RMX_AT(fp, 0x1BC, input.pl.button_hold) & 0xF) != 0)
            {
                if (*(s8 *)RMX_AT(fp, 0x1C3, input.pl.stick_range.y) < -39)
                {
                    goto begin_float;
                }
                if (*(s32 *)RMX_AT((*(FTAttributes **)RMX_AT(fp, 0x9C8, attr)), 0x64, jumps_max) != RMX_IX(fp, 0x148, jumps_used, 0))
                {
                    if ((*(s16 *)RMX_AT(fp, 0x1BE, input.pl.button_tap) & 0xF) != 0)
                    {
                        goto end;
                    }
                }
                if (*(f32 *)RMX_AT(fp, 0x4C, physics.vel_air.y) <= 0.0F)
                {
                    status = RMX_AM(RMX_FP_S32, fp, 0x24, status_id);

                    if ((status == 0x18) || (status == 0x19))
                    {
                        if (*(f32 *)(RMX_AT(gobj, 0x78, anim_frame)) <= 20.0F)
                        {
                            goto end;
                        }
                    }
                    goto begin_float;
                }
            }
        }
    }
end:
    return ftCommonJumpAerialCheckInterruptCommon(gobj);

begin_float:
    RMX_AM(RMX_FP_S32, fp, 0xADC, passive_vars.purin.unk_0x0) = 0x96;
    rmxPeachFloatInitial(gobj);
    return 1;
}

// ---- pulled in: rmxPeachFloatInitial from src/remix/verified/bulk104_peachfloat.c
void rmxPeachFloatInitial(GObj *fighter_gobj)
{
    FTStruct *fp;

    ftMainSetStatus(fighter_gobj, 0xDE, 0.0F, 1.0F, 0);

    fp = ftGetStruct(fighter_gobj);

    *(f32 *)RMX_AT(fp, 0x4C, physics.vel_air.y) = 0.25F * *(f32 *)RMX_AT(fp, 0x4C, physics.vel_air.y) + 24.0F /* asm 0x80582fe8: lui at,0x3e80 (0.25) */;
}
