/* SRD twin of src/remix/callee/rmxPianoDSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c83ef050eee03d251975f687a1b29f74180ce2fe0705ce1b18bdbbf7d49c30ec
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PianoDSP.air_collision_ (0x805520EC), rmxPianoDSPAirCollision from src/remix/verified/piano_dsp_air_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxPianoDSPCmdThrowGroundInitial from src/remix/verified/turbo_piano_cmd_throw_initial.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxPianoDSPCmdThrowGroundInitial srd_pull_rmxPianoDSPAirCollision_rmxPianoDSPCmdThrowGroundInitial
#define rmxPianoDSPAirToGround srd_pull_rmxPianoDSPAirCollision_rmxPianoDSPAirToGround
#define rmxPianoDSPCommandThrowSetup srd_pull_rmxPianoDSPAirCollision_rmxPianoDSPCommandThrowSetup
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
#define PIANO_ACTION_DSP_GROUND_WAIT        230  /* 0x00E6: DSP Ground Wait */
#define PIANO_ACTION_DSP_GROUND_ABSORB      231  /* 0x00E7: DSP Ground Absorb */
#define PIANO_ACTION_DSP_GROUND_END         232  /* 0x00E8: DSP Ground End */
#define PIANO_ACTION_DSP_AIR_BEGIN          233  /* 0x00E9: DSP Air Begin */
#define RMX_PIANO_DSP_FLAGS_A               (FTSTATUS_PRESERVE_COLANIM | FTSTATUS_PRESERVE_HITSTATUS | FTSTATUS_PRESERVE_TEXTUREPART) /* 0x0092 */
#define RMX_PIANO_DSP_FLAGS_B               (RMX_PIANO_DSP_FLAGS_A | FTSTATUS_PRESERVE_HIT | FTSTATUS_PRESERVE_EFFECT) /* 0x0097 */
typedef struct RMXPianoDSPTransitionEntry
{
    u16 target_status_id;
    u16 status_flags;
    u16 set_absorb_flag;
    u16 command_grab;
} RMXPianoDSPTransitionEntry;
void rmxPianoDSPCmdThrowGroundInitial(GObj *fighter_gobj);
void rmxPianoDSPAirToGround(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH25_H_ */
/* PianoDSP.air_to_ground_table: a row of four halfwords for each state (begin, wait, absorb, end), read from the player's ROM. */
#include "remix/remix_ram_image.h"
#define RMX_PIANO_DSP_TABLE 0x80552498U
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
void rmxPianoDSPAirToGround(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 index = fp->status_id - PIANO_ACTION_DSP_AIR_BEGIN;
    const RMXPianoDSPTransitionEntry *entry;

    if (index < 0 || index >= 4)
    {
        return;
    }

    entry = rmxPianoDSPRow(index);

    mpCommonSetFighterGround(fp);
    ftMainSetStatus(fighter_gobj, entry->target_status_id, fighter_gobj->anim_frame, 1.0F, entry->status_flags);

    if (entry->set_absorb_flag != FALSE)
    {
        fp->is_absorb = TRUE;
    }

    if (entry->command_grab != FALSE)
    {
        ftYoshiSpecialNSetCatchParams(fp, rmxPianoDSPCmdThrowGroundInitial);
    }
}
void rmxPianoDSPAirCollision(GObj *fighter_gobj)
{
    mpCommonProcFighterLanding(fighter_gobj, rmxPianoDSPAirToGround);
}

// ---- pulled in: rmxPianoDSPCmdThrowGroundInitial from src/remix/verified/turbo_piano_cmd_throw_initial.c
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxPianoDSPCommandThrowSetup(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftParamSetCaptureImmuneMask(fp, 0x3F);
    *(GObj **)RMX_AT(fp, 0x840, catch_gobj) = *(GObj **)RMX_AT(fp, 0x830, search_gobj);
}
void rmxPianoDSPCmdThrowGroundInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0xED, 0.0F, 1.0F, 0x24);
    ftMainPlayAnimEventsAll(fighter_gobj);
    rmxPianoDSPCommandThrowSetup(fighter_gobj);
}
