/* SRD twin of src/remix/callee/rmxEbiUSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 51a2f1902cc83632e29a61898ba5f638da8a68d78111242aeb030ed72eed0d13
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#undef rmxEbiUSPAirInitial
#define rmxEbiUSPAirInitial srd_pull_rmxEbiUSPGroundInitial_rmxEbiUSPAirInitial
#define rmxEbiUSPGoemonOnHitSubroutineEstablishment srd_pull_rmxEbiUSPGroundInitial_rmxEbiUSPGoemonOnHitSubroutineEstablishment
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxEbiUSPGoemonOnHitSubroutine srd_pull_rmxEbiUSPGroundInitial_rmxEbiUSPGoemonOnHitSubroutine
#endif
// SRD callee unit (make_callee.py): EbiUSP.ground_initial_ (0x8057B5A0), rmxEbiUSPGroundInitial from src/remix/verified/bulk048_ebiusp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxEbiUSPGoemonOnHitSubroutine from src/remix/verified/b2_88_ebiusp_goemon_on_hit_subroutine.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void rmxEbiUSPAirInitial(GObj *fighter_gobj);
extern void rmxEbiUSPGoemonOnHitSubroutineEstablishment(FTStruct *fp);
void rmxEbiUSPGoemonOnHitSubroutine(GObj *gobj);
void rmxEbiUSPGroundInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    fp->physics.vel_air.y = 80.0F;
    mpCommonSetFighterAir(fp);
    rmxEbiUSPAirInitial(fighter_gobj);
}
void rmxEbiUSPAirInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (RMX_AM(RMX_FP_S32, fp, 0xADC, passive_vars.mario.is_expend_tornado) == 0)
    {
        RMX_AM(RMX_FP_S32, fp, 0xADC, passive_vars.mario.is_expend_tornado) = 1;
        ftMainSetStatus(fighter_gobj, 0xDF, 0.0F, 1.0F, 0);
        ftMainPlayAnimEventsAll(fighter_gobj);
        rmxEbiUSPGoemonOnHitSubroutineEstablishment(ftGetStruct(fighter_gobj));

        fp = ftGetStruct(fighter_gobj);
        {
            f32 vel_y = fp->physics.vel_air.y * 0.375F;

            RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
            RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 1;
            RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
            RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.common.dead.wait) = 0;
            RMX_BW(u8, fp, 0x18D, 0);
            *(s8 *)RMX_AT(fp, 0x148, jumps_used) = (u8)fp->attr->jumps_max;
            fp->physics.vel_air.y = vel_y;
        }
    }
}
void rmxEbiUSPGoemonOnHitSubroutineEstablishment(FTStruct *fp)
{
    *(void **)RMX_AT(fp, 0x9EC, proc_damage) = (void *)rmxEbiUSPGoemonOnHitSubroutine;
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB20) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
}

// ---- pulled in: rmxEbiUSPGoemonOnHitSubroutine from src/remix/verified/b2_88_ebiusp_goemon_on_hit_subroutine.c
void rmxEbiUSPGoemonOnHitSubroutine(GObj *gobj)
{
}
