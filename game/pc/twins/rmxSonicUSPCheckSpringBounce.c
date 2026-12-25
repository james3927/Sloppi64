/* SRD twin of pc/units/rmxSonicUSPCheckSpringBounce.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9389176b8c1fdc3a28e8ebe4eb8ab8ab1a84d5253385e93d68c1e7db42413659
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicUSP.check_spring_bounce_ (0x805606F4), rmxSonicUSPCheckSpringBounce from src/remix/verified/bulk168_sonicusp_spring.c.
// Verified module SHA-256 (LF) 14d36634103e3ec29b79901277d0c11de21f7d18b0aa52dd4937187aa313ae53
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#include "rmx_sonic_spring.h"
#include "rmx.h"
extern void rmxFGMPlay(s32 fgm_id);
#ifndef PORT
#define D_800466FC (*(GObj **)0x800466FCu)
#endif
#define RMX_SPRING_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_SPRING_S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define RMX_SPRING_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
void rmxSonicUSPCheckSpringBounce(GObj *spring_gobj)
{
    GObj *fighter_gobj;
    void *joint;
    void *fp;
    void *spring_joint;
    void *spring_data;
    void *image;
    u32 action;
    s32 character;
    s32 image_index;
    s32 check_action;
    f32 dx;
    f32 player_y;
    f32 spring_y;
    f32 spring_top;
    /* Padding toward the original 0x30-byte frame; verify IDO layout at the gate. */
#ifndef PORT
    volatile s32 stack_pad;

    (void)stack_pad;
#endif
    fighter_gobj = RMX_SPRING_FIGHTERS();
    while (fighter_gobj != NULL)
    {
        joint = RMX_AM(RMX_FP_PTR, fighter_gobj, 0x74, obj);
        fp = RMX_AM(RMX_FP_PTR, fighter_gobj, 0x84, user_data.p);
        if (RMX_SPRING_FIELD(RMX_FP_S32, fp, 0x08, FTStruct, fkind) == 0x0C)
        {
            goto next;
        }
        if (RMX_SPRING_FIELD(RMX_FP_S32, fp, 0x14C, FTStruct, ga) == 0)
        {
            goto next;
        }
        /* The Z test is on the raw word, so negative zero also skips. */
        if (RMX_SPRING_Z(joint) != 0)
        {
            goto next;
        }
        if (!(RMX_SPRING_FIELD(RMX_SPRING_F32, fp, 0x90, FTStruct, coll_data.pos_diff.y) < 0.0F))
        {
            goto next;
        }

        spring_joint = RMX_AM(RMX_FP_PTR, spring_gobj, 0x74, obj);
        spring_data = RMX_AM(RMX_FP_PTR, spring_gobj, 0x84, user_data.p);
        dx = RMX_SPRING_FIELD(RMX_SPRING_F32, joint, 0x1C, DObj, translate.vec.f.x) - RMX_SPRING_FIELD(RMX_SPRING_F32, spring_joint, 0x1C, DObj, translate.vec.f.x);
        if (dx < 0.0F)
        {
            dx = -dx;
        }
        if (!(dx <= RMX_SPRING_FIELD(RMX_SPRING_F32, spring_data, 0x70, WPStruct, coll_data.map_coll.width)))
        {
            goto next;
        }
        player_y = RMX_SPRING_FIELD(RMX_SPRING_F32, joint, 0x20, DObj, translate.vec.f.y);
        spring_y = RMX_SPRING_FIELD(RMX_SPRING_F32, spring_joint, 0x20, DObj, translate.vec.f.y);
        spring_top = spring_y + RMX_SPRING_FIELD(RMX_SPRING_F32, spring_data, 0x64, WPStruct, coll_data.map_coll.top);
        if (player_y < spring_y)
        {
            goto next;
        }
        if (!(player_y <= spring_top))
        {
            goto next;
        }
        action = RMX_SPRING_FIELD(RMX_FP_U32, fp, 0x24, FTStruct, status_id);
        RMX_SPRING_FIELD(RMX_SPRING_F32, joint, 0x20, DObj, translate.vec.f.y) = spring_y;

        spring_joint = RMX_AM(RMX_FP_PTR, spring_gobj, 0x74, obj);
        image = RMX_SPRING_FIELD(RMX_FP_PTR, spring_joint, 0x80, DObj, mobj);
        image_index = RMX_SPRING_FIELD(RMX_SPRING_S16, image, 0x80, MObj, texture_id_curr);
        if ((image_index & 1) == 0)
        {
            image_index++;
            RMX_SPRING_FIELD(RMX_SPRING_S16, image, 0x80, MObj, texture_id_curr) = image_index;
            /* Convert the full signed increment, before halfword truncation. */
            RMX_SPRING_FIELD(RMX_SPRING_F32, image, 0x88, MObj, palette_id) = (f32)image_index;
        }

        if (action < 0x16U)
        {
            goto keep_action;
        }
        if (action < 0x22U)
        {
            goto change_action;
        }
        if (action < 0x39U)
        {
            goto keep_action;
        }
        if (action < 0x3AU)
        {
            goto change_action;
        }
        if (action == 0x9F || action == 0x9E)
        {
            goto change_action;
        }
        if (action == 0xAD)
        {
            goto next;
        }

    keep_action:
        character = RMX_SPRING_FIELD(RMX_FP_S32, fp, 0x08, FTStruct, fkind);
        if (character == 0x01 || character == 0x29 || character == 0x1D)
        {
            if (action == 0xE8)
            {
                goto change_action;
            }
            for (check_action = 0xF1; check_action <= 0xF5; check_action++)
            {
                if (action == (u32)check_action)
                {
                    goto change_action;
                }
            }
        }
        else if (character == 0x42)
        {
            if (action == 0xE8)
            {
                goto change_action;
            }
        }
        else if (character == 0x08 || character == 0x30)
        {
            if (action == 0x100 || action == 0x102 || action == 0x103 || action == 0x109)
            {
                goto change_action;
            }
        }
        else if (character == 0x06 || character == 0x31)
        {
            if (action == 0xE3)
            {
                goto change_action;
            }
        }
        else if (character == 0x34 || character == 0x35)
        {
            if (action == 0xE3)
            {
                goto change_action;
            }
            if (action == 0xE5 || action == 0xE6 || action == 0xE8)
            {
                goto next;
            }
        }
        else if (character == 0x0B || character == 0x25 || character == 0x26)
        {
            for (check_action = 0xF1; check_action <= 0xF4; check_action++)
            {
                if (action == (u32)check_action)
                {
                    RMX_SPRING_MAGNET(fp);
                    goto change_action;
                }
            }
            for (check_action = 0xE8; check_action <= 0xEC; check_action++)
            {
                if (action == (u32)check_action)
                {
                    goto change_action;
                }
            }
        }
        else if (character == 0x38)
        {
            if (action == 0xE4 || action == 0xE6)
            {
                goto change_action;
            }
        }
        else if (character == 0x3A)
        {
            if (action == 0xF1 || action == 0xF2)
            {
                goto change_action;
            }
        }

        joint = RMX_AM(RMX_FP_PTR, fighter_gobj, 0x74, obj);
        efManagerDustHeavyDoubleMakeEffect(RMX_SPRING_POS(joint), 1, 1.0F);
        goto set_y_velocity;

    change_action:
        /* The explicit fifth argument occupies 0x10(sp) in the o32 ABI. */
        ftMainSetStatus(fighter_gobj, 0x16, 0.0F, 1.0F, 0);
        ftMainPlayAnimEventsAll(fighter_gobj);

    set_y_velocity:
        fp = RMX_AM(RMX_FP_PTR, fighter_gobj, 0x84, user_data.p);
        RMX_SPRING_VEL(fp, 0x4C, vel_air) = 0x43020000;
        RMX_SPRING_VEL(fp, 0x58, vel_damage_air) = 0;
        RMX_SPRING_FLAGS(fp);

        rmxFGMPlay(RMX_SPRING_SOUND(spring_gobj));

        fp = RMX_AM(RMX_FP_PTR, fighter_gobj, 0x84, user_data.p);
        if (RMX_SPRING_FIELD(RMX_SPRING_U8, fp, 0x23, FTStruct, pkind) == 0)
        {
            gmRumbleSetPlayerRumbleParams(RMX_SPRING_FIELD(RMX_SPRING_U8, fp, 0x0D, FTStruct, player), 0, 5);
        }

        fp = RMX_AM(RMX_FP_PTR, fighter_gobj, 0x84, user_data.p);
        character = RMX_SPRING_FIELD(RMX_FP_S32, fp, 0x08, FTStruct, fkind);
        if (character == 0x3B || character == 0x3D || character == 0x46)
        {
            RMX_SPRING_SPECIAL(fp) = 0;
        }

    next:
        fighter_gobj = (GObj *)RMX_AM(RMX_FP_PTR, fighter_gobj, 0x04, link_next);
    }
}
