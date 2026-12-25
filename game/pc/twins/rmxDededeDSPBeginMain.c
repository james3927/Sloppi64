/* SRD twin of src/remix/callee/rmxDededeDSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a595d9417fc701b9be3548b9bf696e5515415d02c9caa85aa422f7928d18b892
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeDSP.begin_main_ (0x8056DC64), rmxDededeDSPBeginMain from src/remix/verified/dedede_dsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDededeDSPAirChargeInitial from src/remix/verified/bulk033_dedededsp_p2.c, rmxDededeDSPAirShootInitial from src/remix/verified/bulk034_dedededsp_p0.c, rmxDededeDSPGroundChargeInitial from src/remix/verified/bulk033_dedededsp_p2.c, rmxDededeDSPGroundShootInitial from src/remix/verified/bulk034_dedededsp_p0.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeDSPAirChargeInitial srd_pull_rmxDededeDSPBeginMain_rmxDededeDSPAirChargeInitial
#define rmxDededeDSPAirShootInitial srd_pull_rmxDededeDSPBeginMain_rmxDededeDSPAirShootInitial
#define rmxDededeDSPGroundChargeInitial srd_pull_rmxDededeDSPBeginMain_rmxDededeDSPGroundChargeInitial
#define rmxDededeDSPGroundShootInitial srd_pull_rmxDededeDSPBeginMain_rmxDededeDSPGroundShootInitial
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH17_H_
#include <ft/fighter.h>
#include <ft/ftcommon.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxDededeDSPGroundChargeInitial(GObj *fighter_gobj);
void rmxDededeDSPAirChargeInitial(GObj *fighter_gobj);
void rmxDededeDSPGroundShootInitial(GObj *gobj);
void rmxDededeDSPAirShootInitial(GObj *gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH17_H_ */
void rmxDededeDSPBeginMain(GObj *fighter_gobj)
{
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        FTStruct *fp = ftGetStruct(fighter_gobj);
        s32 is_shoot = RMX_FWM(RMX_FP_S32, s32, fp, 0x0B18);

        if (fp->ga == nMPKineticsAir)
        {
            if (is_shoot != 0)
            {
                rmxDededeDSPAirShootInitial(fighter_gobj);
            }
            else
            {
                rmxDededeDSPAirChargeInitial(fighter_gobj);
            }
        }
        else
        {
            if (is_shoot != 0)
            {
                rmxDededeDSPGroundShootInitial(fighter_gobj);
            }
            else
            {
                rmxDededeDSPGroundChargeInitial(fighter_gobj);
            }
        }
    }
}

// ---- pulled in: rmxDededeDSPAirChargeInitial from src/remix/verified/bulk033_dedededsp_p2.c
#include <ft/fttypes.h>
#include <ft/ftparam.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#define RMX_D_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_D_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
void rmxDededeDSPAirChargeInitial(GObj *fighter_gobj)
{
    RMX_FWM(RMX_D_S32, s32, ftGetStruct(fighter_gobj), 0xB1C) = 0;
    ftMainSetStatus(fighter_gobj, 0xFC, 0.0F, 1.0F, 2);
    RMX_AM(RMX_D_PTR, ftGetStruct(fighter_gobj), 0x9EC, proc_damage) = (void *)RMX_VS(0x8056DDA8, ftRemixDededeDSPOnHit);
}

// ---- pulled in: rmxDededeDSPAirShootInitial from src/remix/verified/bulk034_dedededsp_p0.c
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
extern void rmxDededeDSPAttachMinion(GObj *arg0);
void rmxDededeDSPAirShootInitial(GObj *gobj)
{
    FTStruct *fp;

    fp = ftGetStruct(gobj);
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB28) = 0;
    ftMainSetStatus(gobj, 0xFD, 0.0F, 1.0F, 0);
    RMX_BS(u8, fp, 0x192, 0x80, ((fp)->is_special_interrupt = 1));
    if (RMX_FWMA(RMX_FP_PTR, GObj *, fp, 0xB20, srdBsrDededeDSPMinion, sizeof(GObj *)) == NULL)
    {
        rmxDededeDSPAttachMinion(gobj);
    }
    ftMainPlayAnimEventsAll(gobj);
    RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)RMX_VS(0x8056DDA8, ftRemixDededeDSPOnHit);
}

// ---- pulled in: rmxDededeDSPGroundChargeInitial from src/remix/verified/bulk033_dedededsp_p2.c
void rmxDededeDSPGroundChargeInitial(GObj *fighter_gobj)
{
    RMX_FWM(RMX_D_S32, s32, ftGetStruct(fighter_gobj), 0xB1C) = 0;
    ftMainSetStatus(fighter_gobj, 0xF9, 0.0F, 1.0F, 2);
    RMX_AM(RMX_D_PTR, ftGetStruct(fighter_gobj), 0x9EC, proc_damage) = (void *)RMX_VS(0x8056DDA8, ftRemixDededeDSPOnHit);
}

// ---- pulled in: rmxDededeDSPGroundShootInitial from src/remix/verified/bulk034_dedededsp_p0.c
extern void rmxDededeDSPAttachMinion(GObj *arg0);
void rmxDededeDSPGroundShootInitial(GObj *gobj)
{
    FTStruct *fp;

    fp = ftGetStruct(gobj);
    RMX_FWM(RMX_FP_S32, s32, fp, 0xB28) = 0;
    ftMainSetStatus(gobj, 0xFA, 0.0F, 1.0F, 0);
    RMX_BS(u8, fp, 0x192, 0x80, ((fp)->is_special_interrupt = 1));
    if (RMX_FWMA(RMX_FP_PTR, GObj *, fp, 0xB20, srdBsrDededeDSPMinion, sizeof(GObj *)) == NULL)
    {
        rmxDededeDSPAttachMinion(gobj);
    }
    ftMainPlayAnimEventsAll(gobj);
    RMX_AM(RMX_FP_PTR, fp, 0x9EC, proc_damage) = (void *)RMX_VS(0x8056DDA8, ftRemixDededeDSPOnHit);
}
