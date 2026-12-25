/* SRD twin of src/remix/callee/rmxPianoDSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 52073e12c8ef8c3a98e7560f9ebd8b5bb0a1f57b26721ed66ae0d6d17855bbd7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PianoDSP.ground_collision_ (0x805520C4), rmxPianoDSPGroundCollision from src/remix/verified/piano_dsp_ground_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPianoDSPCmdThrowAirInitial from src/remix/verified/bulk234_pianodsp.c, rmxPianoDSPCommandThrowSetup from src/remix/verified/turbo_piano_cmd_throw_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPianoDSPCmdThrowAirInitial srd_pull_rmxPianoDSPGroundCollision_rmxPianoDSPCmdThrowAirInitial
#define rmxPianoDSPCommandThrowSetup srd_pull_rmxPianoDSPGroundCollision_rmxPianoDSPCommandThrowSetup
#define rmxPianoDSPGroundToAir srd_pull_rmxPianoDSPGroundCollision_rmxPianoDSPGroundToAir
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH25_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <mp/mpcommon.h>
#include <gm/gmdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#define PIANO_ACTION_DSP_GROUND_BEGIN       229  /* 0x00E5: DSP Ground Begin */
#define PIANO_ACTION_DSP_AIR_BEGIN          233  /* 0x00E9: DSP Air Begin */
#define PIANO_ACTION_DSP_AIR_WAIT           234  /* 0x00EA: DSP Air Wait */
#define PIANO_ACTION_DSP_AIR_ABSORB         235  /* 0x00EB: DSP Air Absorb */
#define PIANO_ACTION_DSP_AIR_END            236  /* 0x00EC: DSP Air End */
#define RMX_PIANO_DSP_FLAGS_A               (FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HITSTATUS | FTSTATUS_PRESERVE_TEXTUREPART) /* 0x0092 */
#define RMX_PIANO_DSP_FLAGS_B               (RMX_PIANO_DSP_FLAGS_A | FTSTATUS_PRESERVE_HIT | FTSTATUS_PRESERVE_EFFECT) /* 0x0097 */
typedef struct RMXPianoDSPTransitionEntry
{
    u16 target_status_id;
    u16 status_flags;
    u16 set_absorb_flag;
    u16 command_grab;
} RMXPianoDSPTransitionEntry;
void rmxPianoDSPCmdThrowAirInitial(GObj *gobj);
void rmxPianoDSPGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH25_H_ */
/* PianoDSP.ground_to_air_table: a row of four halfwords for each state (begin, wait, absorb, end), read from the player's ROM. */
#include "remix/remix_ram_image.h"
#define RMX_PIANO_DSP_TABLE 0x805524b8U
static const RMXPianoDSPTransitionEntry *rmxPianoDSPRow(s32 index)
{
    static RMXPianoDSPTransitionEntry row;
    u32 at = RMX_PIANO_DSP_TABLE + (u32)index * 8;

    row.target_status_id = (u16)remix_ram_image_read_half(at);
    row.status_flags = (u16)remix_ram_image_read_half(at + 2);
    row.set_absorb_flag = (u16)remix_ram_image_read_half(at + 4);
    row.command_grab = (u16)remix_ram_image_read_half(at + 6);
    return &row;
}
void rmxPianoDSPGroundToAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 index = fp->status_id - PIANO_ACTION_DSP_GROUND_BEGIN;
    const RMXPianoDSPTransitionEntry *entry;

    if (index < 0 || index >= 4)
    {
        return;
    }

    entry = rmxPianoDSPRow(index);

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, entry->target_status_id, fighter_gobj->anim_frame, 1.0F, entry->status_flags);
    ftPhysicsClampAirVelXMax(fp);

    if (entry->set_absorb_flag != FALSE)
    {
        fp->is_absorb = TRUE;
    }

    if (entry->command_grab != FALSE)
    {
        ftYoshiSpecialNSetCatchParams(fp, rmxPianoDSPCmdThrowAirInitial);
    }
}
void rmxPianoDSPGroundCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxPianoDSPGroundToAir);
}

// ---- pulled in: rmxPianoDSPCmdThrowAirInitial from src/remix/verified/bulk234_pianodsp.c
#include <ft/fttypes.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxPianoDSPCommandThrowSetup(GObj *fighter_gobj);
void rmxPianoDSPCmdThrowAirInitial(GObj *gobj)
{
    ftMainSetStatus(gobj, 0xEE, 0.0F, 1.0F, 0x24);
    ftMainPlayAnimEventsAll(gobj);
    rmxPianoDSPCommandThrowSetup(gobj);
}

// ---- pulled in: rmxPianoDSPCommandThrowSetup from src/remix/verified/turbo_piano_cmd_throw_initial.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxPianoDSPCommandThrowSetup(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftParamSetCaptureImmuneMask(fp, 0x3F);
    *(GObj **)RMX_AT(fp, 0x840, catch_gobj) = *(GObj **)RMX_AT(fp, 0x830, search_gobj);
}
