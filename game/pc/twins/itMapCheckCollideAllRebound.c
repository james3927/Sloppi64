/* SRD twin of src/remix/hook-parents/itMapCheckCollideAllRebound.c (written by make_twin.py).
 * source-sha256-lf: b40cf57a62e417701ad52b2f6ffd93671ba1af8256806be135ecd462309b0d9d
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_itMapCheckCollideAllRebound -> BSR's itMapCheckCollideAllRebound through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: itMapCheckCollideAllRebound (vanilla 0x801737EC, ovl3, ROM 0x0EE22C, 604 bytes).
// Folded Remix 2.0.1 patches:
//   0x80173874/8EC/95C/9BC  Item.Basketball.bounce_patch_ (0x804536B4, 308 B):
//                           for Basketball (kind 0x40), applies squash/stretch scale & offset when speed >= 40.0F,
//                           sets hitlag_tics = round(0.030029296875F * speed) + 1, plays fire/normal bounce FGM when scaled.
//   0x801738A4/914/9DC      Item.Basketball.prevent_bounce_fgm_ (0x804537E8, 52 B):
//                           skips vanilla nSYAudioFGMItemMapCollide when Basketball is_bounce_scaled != 0.
#include <it/item.h>
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include <lb/library.h>
#include <sys/audio.h>
#include "rmx.h"

extern f32 sqrtf(f32 x);
#pragma intrinsic(sqrtf)

static s32 rmxHP_cvtWS(f32 x)
{
    s32 i = (s32)x;
    f32 frac = x - (f32)i;
    f32 two_frac = frac + frac;
    volatile s32 one_i = 1;
    f32 one_f = (f32)one_i;

    if ((two_frac > one_f) || ((two_frac == one_f) && ((i & 1) != 0)))
    {
        i++;
    }
    return i;
}

static void rmxHP_itBasketballReflect(ITStruct *ip, Vec3f *angle, f32 sx, f32 sy, f32 ox, f32 oy)
{
    if (ip->kind == 0x40)
    {
        f32 vx = ip->physics.vel_air.x;
        f32 vy = ip->physics.vel_air.y;
        f32 speed = sqrtf((vx * vx) + (vy * vy));

        if (speed >= 40.0F)
        {
            DObj *dobj = DObjGetStruct(ip->item_gobj);
            dobj->scale.vec.f.x = sx;
            dobj->scale.vec.f.y = sy;
            *(f32 *)(RMX_BBALL(ip, 0x1DC)) = ox;
            *(f32 *)(RMX_BBALL(ip, 0x1E0)) = oy;
            *(s32 *)(RMX_BBALL(ip, 0x1E4)) = 1;
            dobj->translate.vec.f.x += ox;
            dobj->translate.vec.f.y += oy;
        }
        ip->hitlag_tics = rmxHP_cvtWS(0.030029296875F * speed) + 1;

        if (*(s32 *)(RMX_BBALL(ip, 0x1E4)) != 0)
        {
            u32 fgm = (*(s32 *)(RMX_BBALL(ip, 0x1D4)) != 0) ? 0x42FU : 0x42EU;
            func_800269C0_275C0(fgm);
        }
    }
    lbCommonReflect2D(&ip->physics.vel_air, angle);
}

static void rmxHP_itBasketballPlayMapFGM(ITStruct *ip)
{
    if ((ip->kind != 0x40) || (*(s32 *)(RMX_BBALL(ip, 0x1E4)) == 0))
    {
        func_800269C0_275C0(nSYAudioFGMItemMapCollide);
    }
}

sb32 rmxHP_itMapCheckCollideAllRebound(GObj *item_gobj, u32 check_flags, f32 mod_vel, Vec3f *pos)
{
    ITStruct *ip = itGetStruct(item_gobj);
    MPCollData *coll_data = &ip->coll_data;
    Vec3f *translate = &DObjGetStruct(item_gobj)->translate.vec.f;
    Vec3f mod_pos;
    sb32 return_bool = FALSE;
    u16 coll_flags = (ip->coll_data.mask_prev ^ ip->coll_data.mask_curr) & ip->coll_data.mask_curr & MAP_FLAG_MAIN_MASK;

    if (coll_flags & check_flags & MAP_FLAG_LWALL)
    {
        if (lbCommonSim2D(&ip->physics.vel_air, &coll_data->lwall_angle) < 0.0F)
        {
            rmxHP_itBasketballReflect(ip, &coll_data->lwall_angle, 0.625F, 1.75F, 40.0F, 0.0F);

            mod_pos.x = translate->x + coll_data->map_coll.width;
            mod_pos.y = translate->y + coll_data->map_coll.center;

            return_bool = TRUE;

            rmxHP_itBasketballPlayMapFGM(ip);
        }
    }
    if (coll_flags & check_flags & MAP_FLAG_RWALL)
    {
        if (lbCommonSim2D(&ip->physics.vel_air, &coll_data->rwall_angle) < 0.0F)
        {
            rmxHP_itBasketballReflect(ip, &coll_data->rwall_angle, 0.625F, 1.75F, -40.0F, 0.0F);

            mod_pos.x = translate->x - coll_data->map_coll.width;
            mod_pos.y = translate->y + coll_data->map_coll.center;

            return_bool = TRUE;

            rmxHP_itBasketballPlayMapFGM(ip);
        }
    }
    if (coll_flags & check_flags & MAP_FLAG_CEIL)
    {
        if (lbCommonSim2D(&ip->physics.vel_air, &coll_data->ceil_angle) < 0.0F)
        {
            rmxHP_itBasketballReflect(ip, &coll_data->ceil_angle, 1.75F, 0.625F, 0.0F, 40.0F);

            mod_pos.x = translate->x;
            mod_pos.y = translate->y + coll_data->map_coll.top;

            return_bool = TRUE;
        }
    }
    if (coll_flags & check_flags & MAP_FLAG_FLOOR)
    {
        if (lbCommonSim2D(&ip->physics.vel_air, &coll_data->floor_angle) < 0.0F)
        {
            rmxHP_itBasketballReflect(ip, &coll_data->floor_angle, 1.75F, 0.625F, 0.0F, -40.0F);

            mod_pos.x = translate->x;
            mod_pos.y = translate->y + coll_data->map_coll.bottom;

            return_bool = TRUE;

            rmxHP_itBasketballPlayMapFGM(ip);
        }
    }
    if (return_bool != FALSE)
    {
        lbCommonScale2D(&ip->physics.vel_air, mod_vel);

        if (pos != NULL)
        {
            pos->x = mod_pos.x;
            pos->y = mod_pos.y;
            pos->z = translate->z;
        }
    }
    return return_bool;
}
