/* SRD twin of src/remix/callee/rmxSonicNSPMoveMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 8a048cf8449cd3a30d0f7a8c259fbb6a069453c6c30918bf84f6152d51a94a9b
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicNSP.move_main_ (0x8055FAFC), rmxSonicNSPMoveMain from src/remix/verified/sonic_nsp_move_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (one verified helper): rmxCharacterGetHitboxCollisionFlags from src/remix/verified/mvp_character_get_hitbox_collision_flags.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxCharacterGetHitboxCollisionFlags srd_pull_rmxSonicNSPMoveMain_rmxCharacterGetHitboxCollisionFlags
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH10_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftparam.h>
#include "rmx.h"
#define HITBOX_COLLISION_FLAG_MASK 0x00F0
typedef struct FTSonicSpecialNStatusVars
{
    u8 pad_00[0x10];                    /* 0x0B18 - 0x0B27 */
    s32 move_timer;                     /* 0x0B28: Homing Attack movement timer */
} FTSonicSpecialNStatusVars;
u32 rmxCharacterGetHitboxCollisionFlags(FTStruct *fp);
#ifdef PORT
extern void SonicNSP_air_recoil_initial_(GObj *fighter_gobj); RMX_XL(SonicNSP_air_recoil_initial_, ftRemixSonicNSPAirRecoilInitial)
static void rmxSonicNSPAirRecoilInitial(GObj *fighter_gobj)
{
    SonicNSP_air_recoil_initial_(fighter_gobj);
}
#else
void rmxSonicNSPAirRecoilInitial(GObj *gobj);
#endif
#ifdef PORT
extern void SonicNSP_ground_end_initial_(GObj *fighter_gobj); RMX_XL(SonicNSP_ground_end_initial_, ftRemixSonicNSPGroundEndInitial)
static void rmxSonicNSPGroundEndInitial(GObj *fighter_gobj)
{
    SonicNSP_ground_end_initial_(fighter_gobj);
}
#else
extern void rmxSonicNSPGroundEndInitial(GObj *fighter_gobj);
#endif
#ifdef PORT
extern void SonicNSP_air_end_initial_(GObj *fighter_gobj); RMX_XL(SonicNSP_air_end_initial_, ftRemixSonicNSPAirEndInitial)
static void rmxSonicNSPAirEndInitial(GObj *fighter_gobj)
{
    SonicNSP_air_end_initial_(fighter_gobj);
}
#else
void rmxSonicNSPAirEndInitial(GObj *gobj);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH10_H_ */
void rmxSonicNSPMoveMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
#ifdef PORT
    s32 *move_timer = (s32 *)RMX_FW(s32, fp, 0x0B28);
#else
    FTSonicSpecialNStatusVars *status_vars = (FTSonicSpecialNStatusVars *)&fp->status_vars;
#endif
    u32 hitbox_flags;

    /* Check if any active hitbox has collided with an opponent/shield */
    hitbox_flags = rmxCharacterGetHitboxCollisionFlags(fp);
    if ((hitbox_flags & HITBOX_COLLISION_FLAG_MASK) != 0)
    {
        /* Hitbox collision occurred: transition to aerial recoil */
        rmxSonicNSPAirRecoilInitial(fighter_gobj);
        return;
    }

    /* Decrement movement countdown timer (at 0x0B28 in status_vars) */
#ifdef PORT
    (*move_timer)--;
    if (*move_timer == 0)
#else
    status_vars->move_timer--;
    if (status_vars->move_timer == 0)
#endif
    {
        /* Movement timer reached zero: transition to appropriate end action (fp->ga at 0x014C) */
        if (fp->ga == nMPKineticsAir)
        {
            rmxSonicNSPAirEndInitial(fighter_gobj);
        }
        else
        {
            rmxSonicNSPGroundEndInitial(fighter_gobj);
        }
    }
}

// ---- pulled in: rmxCharacterGetHitboxCollisionFlags from src/remix/verified/mvp_character_get_hitbox_collision_flags.c
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
u32 rmxCharacterGetHitboxCollisionFlags(FTStruct *fp)
{
#ifdef PORT
    /* Four victim records per active hitbox. Reassemble the N64 high byte
     * from the host fields, including the three group bits and timer bit. */
    u32 flags = 0;
    int i, j;

    for (i = 0; i < ARRAY_COUNT(fp->attack_colls); i++)
    {
        const FTAttackColl *hit = &fp->attack_colls[i];
        if (hit->attack_state == 0)
        {
            continue;
        }
        for (j = 0; j < ARRAY_COUNT(hit->attack_records); j++)
        {
            const GMHitFlags *f = &hit->attack_records[j].victim_flags;
            flags |= (f->is_interact_hurt << 7) | (f->is_interact_shield << 6)
                  | (f->is_interact_reflect << 5) | (f->is_interact_absorb << 4)
                  | (f->group_id << 1) | (f->timer_rehit >> 5);
        }
    }
#else
    u8 *hb = RMX_AT(fp, 0x294, attack_colls[0]);
    u8 *end = hb + 0x24C;
    u32 flags = 0;

    while (1)
    {
        if (*(u32 *)hb != 0)
        {
            flags |= hb[0x60];
            flags |= hb[0x68];
            flags |= hb[0x70];
            flags |= hb[0x78];
        }
        if (hb == end)
        {
            break;
        }
        hb += 0xC4;
    }
#endif
    return flags;
}
