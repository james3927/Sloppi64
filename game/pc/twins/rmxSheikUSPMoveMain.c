/* SRD twin of src/remix/callee/rmxSheikUSPMoveMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 920a0c66176895ad3acd0fc92c957d99cd793139fd75b6dc9c64b34b582dea15
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikUSP.move_main_ (0x80565370), rmxSheikUSPMoveMain from src/remix/verified/bulk126_sheikusp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSheikUSPAirEndInitial from src/remix/verified/bulk127_sheikusp_p0.c, rmxSheikUSPGroundEndInitial from src/remix/verified/b2_68_sheikusp_ground_end_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikUSPAirEndInitial srd_pull_rmxSheikUSPMoveMain_rmxSheikUSPAirEndInitial
#define rmxSheikUSPGroundEndInitial srd_pull_rmxSheikUSPMoveMain_rmxSheikUSPGroundEndInitial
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
void rmxSheikUSPAirEndInitial(GObj *gobj);
void rmxSheikUSPGroundEndInitial(GObj *gobj);
#define RMX_S_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
void rmxSheikUSPMoveMain(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 timer = RMX_FWMA(RMX_S_S32, s32, fp, 0x0B18, srdBsrSheikUSPMoveTics, 4) - 1;

    RMX_FWMA(RMX_S_S32, s32, fp, 0x0B18, srdBsrSheikUSPMoveTics, 4) = timer;
    if (timer == 0)
    {
        if (RMX_AM(RMX_S_S32, fp, 0x014C, ga) == 0)
        {
            rmxSheikUSPGroundEndInitial(gobj);
        }
        else
        {
            rmxSheikUSPAirEndInitial(gobj);
        }
    }
}

// ---- pulled in: rmxSheikUSPAirEndInitial from src/remix/verified/bulk127_sheikusp_p0.c
#define RMX_S_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxSheikUSPAirEndInitial(GObj *gobj)
{
    FTStruct *fp;

    ftMainSetStatus(gobj, 0xE9, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = ftGetStruct(gobj);
    RMX_AM(RMX_S_F32, fp, 0x0048, physics.vel_air.x) = RMX_AM(RMX_S_F32, fp, 0x0048, physics.vel_air.x) * 0.109375F;
    RMX_AM(RMX_S_F32, fp, 0x004C, physics.vel_air.y) = RMX_AM(RMX_S_F32, fp, 0x004C, physics.vel_air.y) * 0.109375F;
    RMX_AM(RMX_S_S32, fp, 0x0180, motion_vars.flags.flag1) = 0;
}

// ---- pulled in: rmxSheikUSPGroundEndInitial from src/remix/verified/b2_68_sheikusp_ground_end_initial.c
void rmxSheikUSPGroundEndInitial(GObj *gobj)
{
    FTStruct *fp;

    ftMainSetStatus(gobj, 0xE6, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    fp = *(FTStruct **)(RMX_AT(gobj, 0x84, user_data.p));
    *(f32 *)(RMX_AT(fp, 0x60, physics.vel_ground.x)) = *(f32 *)(RMX_AT(fp, 0x60, physics.vel_ground.x)) * 0.25F;
}
