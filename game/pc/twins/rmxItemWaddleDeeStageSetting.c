/* SRD twin of pc/callee/rmxItemWaddleDeeStageSetting.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 02e1d6a5a09068f1915497e6643e13c13f9e646b631c7d048e1c1796faabf0d9
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.WaddleDee.stage_setting_ (0x8044B8D0), rmxItemWaddleDeeStageSetting from src/remix/verified/mvp_waddledee_stage_setting.c.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#define _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_

/*
 * Derived from 2gifts/smashremix-plus-extra-3ds@d7c1ece
 * Smash Remix 2.0.1 Callback Family Translations (project batch 2, 28 Nov 2026: unplanned IN/UNSURE routines that pass triage_new.py)
 *
 * Types, structs, prototypes, and constants adhering to VetriTheRetri/ssb-decomp-re conventions.
 * Self-contained: only decomp-style types and engine prototypes (no ROM bytes).
 */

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

#ifdef PORT
#include <it/itmanager.h>
#include <it/itremix/itremixwaddledee.h>
extern void itRemixWaddleDeeGroundMoveInitial(GObj *, sb32);
#endif
#include "rmx.h"
#endif

GObj *rmxItemWaddleDeeStageSetting(GObj *parent_gobj, ITDesc *item_desc, Vec3f *pos, Vec3f *vel)
{
    GObj *item_gobj;
#ifdef PORT
    ITStruct *ip;
    DObj *dobj;
    MObj *mobj;
    FTStruct *fp;
    ITRemixWaddleDeeVars *vars;
#else
    u8 *ip;
    u8 *dobj;
    u8 *mobj;
    u8 *fp;
#endif
    u32 lr_flag;

    item_gobj = itManagerMakeItem(parent_gobj, item_desc, pos, vel, 0);
    if (item_gobj == NULL)
    {
        return NULL;
    }

#ifdef PORT
    ip = itGetStruct(item_gobj);
    dobj = DObjGetStruct(item_gobj);
    mobj = dobj->mobj;
    mobj->texture_id_curr = 1;
    dobj->translate.vec.f.z = 0.0F;
    ip->lifetime = 0;
    ip->multi = 0;
#else
    ip = (u8 *)item_gobj->user_data.p;
    dobj = *(u8 **)(RMX_AT(item_gobj, 0x74, obj));
    mobj = *(u8 **)(dobj + 0x80);
    *(u16 *)(mobj + 0x80) = 1;
    *(u32 *)(dobj + 0x24) = 0;
    *(u32 *)(ip + 0x2C0) = 0;
    *(u16 *)(ip + 0x33E) = 0;
#endif

    gcAddXObjForDObjFixed((DObj *)dobj, 0x2E, 0);

#ifdef PORT
    ip->owner_gobj = parent_gobj;
    fp = ftGetStruct(parent_gobj);
    ip->player = fp->player;
    ip->team = fp->team;
    ip->handicap = fp->handicap;
    vars = (ITRemixWaddleDeeVars *)&ip->item_vars;
    vars->player_gobj = parent_gobj;
    ip->damage_coll.hitstatus = 0;
    ip->attack_coll.attack_state = 0;
    /* Item.WaddleDee attributes + 8 in the port's minion layout. */
    vars->max_speed = 48.0F;
    vars->rotation_direction = 0.0F;
    vars->hitbox_refresh_timer = 0;
    vars->is_hitbox_collided = 0;
    ip->proc_dead = itRemixWaddleDeeMinionBlastZone;
    ip->attack_coll.can_setoff = 0;

    lr_flag = (fp->lr == 1) ? 1U : 0U;
    itRemixWaddleDeeGroundMoveInitial(item_gobj, lr_flag);
#else
    *(GObj **)(ip + 8) = parent_gobj;
    fp = (u8 *)parent_gobj->user_data.p;
    *(u8 *)(ip + 0x15) = *(u8 *)(fp + 0xD);
    *(u8 *)(ip + 0x14) = *(u8 *)(fp + 0xC);
    *(u8 *)(ip + 0x12) = *(u8 *)(fp + 0x12);
    *(GObj **)(ip + 0x1C4) = parent_gobj;
    *(u32 *)(ip + 0x248) = 0;
    *(u32 *)(ip + 0x10C) = 0;
    *(u32 *)(ip + 0x1C8) = *(u32 *)(0x8044B79C + 8);
    *(u32 *)(ip + 0x1CC) = 0;
    *(u32 *)(ip + 0x1D0) = 0;
    *(u32 *)(ip + 0x1D4) = 0;
    *(u32 *)(ip + 0x398) = 0x8044CBD0U;
    *(u16 *)(ip + 0x158) = (u16)(*(s16 *)(ip + 0x158) & 0x7FFF);

    lr_flag = (*(s32 *)(fp + 0x44) == 1) ? 1U : 0U;
    ((void (*)(GObj *, u32))RMX_VS(0x8044C400, itRemixWaddleDeeGroundMoveInitial))(item_gobj, lr_flag);
#endif
    return item_gobj;
}
