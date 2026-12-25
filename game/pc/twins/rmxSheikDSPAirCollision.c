/* SRD twin of src/remix/callee/rmxSheikDSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c685b618e03b7aad0ba33e35446068dae0404128d500077b4ec8710b70af811a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikDSP.air_collision_ (0x805669DC), rmxSheikDSPAirCollision from src/remix/verified/sheik_dsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikDSPAirToGround srd_pull_rmxSheikDSPAirCollision_rmxSheikDSPAirToGround
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH59_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define SHEIK_ACTION_DSP_LANDING                242 /* 0x00F2: Sheik DSP_Landing */
void rmxSheikDSPAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH59_H_ */
void rmxSheikDSPAirToGround(GObj *fighter_gobj)
{
#ifdef PORT
    FTStruct *fp = ftGetStruct(fighter_gobj);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, SHEIK_ACTION_DSP_LANDING, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
#else
    /* the asm never initialises 0x10(sp) before ftMainSetStatus: the flags word is stack residue; 4 args here, frame padded to the asm's 0x38 */
    volatile u8 frame_pad[0x18];
    FTStruct *fp = ftGetStruct(fighter_gobj);

    frame_pad[0] = 0;
    mpCommonSetFighterGround(fp);
    ((void (*)(GObj *, s32, f32, f32))ftMainSetStatus)(fighter_gobj, SHEIK_ACTION_DSP_LANDING, 0.0F, 1.0F);
#endif
}
void rmxSheikDSPAirCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxSheikDSPAirToGround);
}
