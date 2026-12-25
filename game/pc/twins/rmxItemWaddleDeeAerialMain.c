/* SRD twin of src/remix/callee/rmxItemWaddleDeeAerialMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 189f15bfe0e9d250b409e075acc57c8aca1353035f44c68964989c9d190b0feb
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.WaddleDee.waddle_dee_aerial_main_ (0x8044BC14), rmxItemWaddleDeeAerialMain from src/remix/verified/bs_021_item_waddledee_waddle_dee_aerial_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifdef PORT  /* common.h declares fcos and friends; IDO took them undeclared */
#include <common.h>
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
#include <it/itremix/itremixwaddledee.h>
#include <it/itmap.h>
#include <mp/mpprocess.h>
#include <gm/gmcollision.h>
#include <stddef.h>
#endif
#include "rmx.h"
#ifdef PORT
#include "remix/remix_ram_image.h"
#endif
extern u8 waddle_dee_minion_attributes[];
#ifdef PORT
extern void itRemixWaddleDeeMinionFree(GObj *);
static void rmxItemWaddleDeeMinionFreeRef(GObj *g) { itRemixWaddleDeeMinionFree(g); }
#else
extern void rmxItemWaddleDeeMinionFreeRef(GObj *gobj);
#endif
#ifdef PORT
extern void itRemixWaddleDeeLandingInitial(GObj *);
static void rmxItemWaddleDeeLandingInitialRef(GObj *g) { itRemixWaddleDeeLandingInitial(g); }
#else
extern void rmxItemWaddleDeeLandingInitialRef(GObj *gobj);
#endif
extern f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern f32 RMX_XN(sqrtf)(f32);
#pragma intrinsic(sqrtf)
sb32 rmxItemWaddleDeeAerialMain(GObj *item_gobj)
{
    ITStruct *ip = *(ITStruct **)(RMX_AT(item_gobj, 0x84, user_data.p));
#ifdef PORT
    /* Item.WaddleDee.minion_attributes.struct, from the player's ROM. */
    const f32 *attr = (const f32 *)remix_ram_image_resolve(0x8044b79cU);
#else
    f32 *volatile attr = (f32 *)waddle_dee_minion_attributes; /* keeps the table base, as the asm */
#endif
    f32 vx = *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x);
    f32 vy;
    f32 dir;
    f32 spin;
    s32 t;
    DObj *dobj;
    union { u32 u; f32 f; } c;

    if (*(s32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) != 0)
    {
        *(s32 *)RMX_AT(ip, 0x24, lr) = (vx < 0.0F) ? -1 : 1;
    }
    if (*(s32 *)RMX_AT(ip, 0x108, ga) != 0)
    {
        vx = attr[2];
        vy = *(f32 *)RMX_SX(ip, 0x1C8, item_vars, offsetof(ITRemixWaddleDeeVars, max_speed)) - 1.0F;
        *(f32 *)RMX_SX(ip, 0x1C8, item_vars, offsetof(ITRemixWaddleDeeVars, max_speed)) = vy;
        if (vy <= vx)
        {
            *(f32 *)RMX_SX(ip, 0x1C8, item_vars, offsetof(ITRemixWaddleDeeVars, max_speed)) = vx;
        }
        itMainApplyGravityClampTVel((ITStruct *)ip, attr[1], *(f32 *)RMX_SX(ip, 0x1C8, item_vars, offsetof(ITRemixWaddleDeeVars, max_speed)));
    }
    else
    {
        vx = *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) * 0.9375F;
        *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) = vx;
        if (fabsf(vx) < 2.0F)
        {
            *(s32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) = 0;
            *(s32 *)RMX_AT(ip, 0x10C, attack_coll.attack_state) = 0;
        }
    }
    if (*(s32 *)RMX_AT(ip, 0x2C0, lifetime) == 0)
    {
        rmxItemWaddleDeeMinionFreeRef(item_gobj);
        *(s32 *)RMX_SX(ip, 0x1D4, item_vars, offsetof(ITRemixWaddleDeeVars, is_hitbox_collided)) = 0;
        return TRUE;
    }
    *(s32 *)RMX_AT(ip, 0x2C0, lifetime) -= 1;
    dir = *(f32 *)RMX_SX(ip, 0x1CC, item_vars, offsetof(ITRemixWaddleDeeVars, rotation_direction));
    if (*(s32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) != 0)
    {
        dir = *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x);
        dir = dir / fabsf(dir);
        *(f32 *)RMX_SX(ip, 0x1CC, item_vars, offsetof(ITRemixWaddleDeeVars, rotation_direction)) = dir;
    }
    c.u = 0x3C900000;
    spin = (c.f + (attr[5] * sqrtf((*(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x) * *(f32 *)RMX_AT(ip, 0x2C, physics.vel_air.x)) + (*(f32 *)RMX_AT(ip, 0x30, physics.vel_air.y) * *(f32 *)RMX_AT(ip, 0x30, physics.vel_air.y))))) * dir;
    if (*(s32 *)RMX_AT(ip, 0x108, ga) == 0)
    {
        rmxItemWaddleDeeLandingInitialRef(item_gobj);
    }
    else
    {
        dobj = *(DObj **)(RMX_AT(item_gobj, 0x74, obj));
        *(f32 *)RMX_AT(dobj, 0x38, rotate.vec.f.z) -= spin;
        t = *(s32 *)RMX_SX(ip, 0x1D0, item_vars, offsetof(ITRemixWaddleDeeVars, hitbox_refresh_timer));
        if (t != 0)
        {
            t--;
            *(s32 *)RMX_SX(ip, 0x1D0, item_vars, offsetof(ITRemixWaddleDeeVars, hitbox_refresh_timer)) = t;
            if (t == 0)
            {
                *(GObj **)RMX_AT(ip, 0x224, attack_coll.attack_records[0].victim_gobj) = NULL;
                *(GObj **)RMX_AT(ip, 0x22C, attack_coll.attack_records[1].victim_gobj) = NULL;
                *(GObj **)RMX_AT(ip, 0x234, attack_coll.attack_records[2].victim_gobj) = NULL;
                *(GObj **)RMX_AT(ip, 0x23C, attack_coll.attack_records[3].victim_gobj) = NULL;
            }
        }
    }
    *(s32 *)RMX_SX(ip, 0x1D4, item_vars, offsetof(ITRemixWaddleDeeVars, is_hitbox_collided)) = 0;
    return FALSE;
}
