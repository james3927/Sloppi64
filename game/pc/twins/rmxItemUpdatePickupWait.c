/* SRD twin of pc/callee/rmxItemUpdatePickupWait.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 9947bee9ee5b2d6d2fee0b2eafa692220a99a765cb2ba9f5fa301ca7feb6c832
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SinglePlayerModes.heart_persist (0x804F03E0), rmxHP_itProcessProcItemMain from src/remix/hook-parents/itProcessProcItemMain.c.
#include <it/item.h>
#include <sc/scene.h>
#include <mp/map.h>

/* ITREMIX_BASKETBALL_KIND is private to itremixbasketball.c. */
#define RMX_BASKETBALL_KIND 0x40
#define PICKUP_COUNTS_DOWN() (!(SMASHKETBALL_ACTIVE() && (ITEM_KIND() == RMX_BASKETBALL_KIND)))

#ifdef PORT
#include <gm/gmremixsmashketball.h>
#include <sc/sc1pmode/sc1premixallstar.h>
#endif
#include "rmx.h"

#ifdef PORT
/* Test the mode before the host's heart freeze. Check the current object's
 * kind but retain the original timer pointer across the update callback. */
#define SMASHKETBALL_ACTIVE() (gmRemixSmashketballIsActive() != FALSE)
#define ALLSTAR_ACTIVE() (sc1PRemixAllstarIsActive() != FALSE)
#define ITEM_KIND() (itGetStruct(item_gobj)->kind)
void rmxItemUpdatePickupWait(GObj *item_gobj, ITStruct *ip)
{
    if (PICKUP_COUNTS_DOWN())
    {
#else
#define SMASHKETBALL_ACTIVE() (rmxVsModeFlag == 4)
#define ALLSTAR_ACTIVE() (rmxSinglePlayerModeFlag == 5)
#define ITEM_KIND() (ip->kind)
extern void gcPlayAnimAll(GObj *gobj);
extern void itMainDestroyItem(GObj *item_gobj);
extern sb32 mpCollisionCheckExistLineID(s32 line_id);
extern void mpCollisionGetSpeedLineID(s32 line_id, Vec3f *vel);
extern void itProcessUpdateAttackPositions(GObj *item_gobj);
extern void itProcessUpdateAttackRecords(GObj *item_gobj);
extern void itVisualsUpdateColAnim(GObj *item_gobj);

extern u32 rmxSinglePlayerModeFlag;             // SinglePlayerModes.singleplayer_mode_flag
extern u32 rmxVsModeFlag;                       // VsRemixMenu.vs_mode_flag
extern u32 rmxSurfaceGetClippingFlag(s32 id);   // Surface.get_clipping_flag_
extern u32 rmxSurfaceConveyorSpeed[];           // Surface.conveyor_speed
extern u32 rmxToggleHazardMode[];               // Toggles.entry_hazard_mode

// 0x8016F534
void rmxHP_itProcessProcItemMain(register GObj *item_gobj)
{
    ITStruct *ip = itGetStruct(item_gobj);

    if (ip->hitlag_tics > 0)
    {
        ip->hitlag_tics--;
    }
    if (ip->hitlag_tics <= 0)
    {
        gcPlayAnimAll(item_gobj);
        ip = itGetStruct(item_gobj);
    }
    if (ip->hitlag_tics <= 0)
    {
        if (ip->proc_update != NULL)
        {
            if (ip->proc_update(item_gobj) != FALSE)
            {
                itMainDestroyItem(item_gobj);
                return;
            }
            ip = itGetStruct(item_gobj);
        }
    }
    if (ip->is_allow_pickup)
    {
#endif
        // SinglePlayerModes.heart_persist (j 0x804F03E0 @ 0x8016F5BC)
        u32 raw_pw;
        s32 pickup_wait;
        if (ALLSTAR_ACTIVE() && ((s8)gSCManagerSceneData.spgame_stage == 0) && (ITEM_KIND() == 5))
        {
#ifdef PORT
            /* Preserve the native freeze. The ROM's 0x804F0414..41B
             * fixed-timer override is intentionally not ported. */
            return;
#else
            raw_pw = 0x5785;
#endif
        }
        else
        {
#ifdef PORT
            /* Reconstruct only the timer bits of the ROM halfword.
             * Never reinterpret the host bitfield or clobber its flags. */
            raw_pw = (u32)ip->pickup_wait << 4;
#else
            raw_pw = *(u16 *)((u8 *)ip + 0x2D2);
#endif
        }
        pickup_wait = (raw_pw >> 4);

        // Smashketball.prevent_despawn (jal 0x80503D4C @ 0x8016F5C4)
#ifndef PORT
        if (PICKUP_COUNTS_DOWN())
#endif
        {
            pickup_wait -= 1;
        }
#ifdef PORT
        ip->pickup_wait = pickup_wait;
    }
#else
        *(u16 *)((u8 *)ip + 0x2D2) = (u16)(((u32)pickup_wait << 4) | (raw_pw & 0xF));

        if (ip->pickup_wait <= ITEM_DESPAWN_FLASH_BEGIN_DEFAULT)
        {
            if (ip->pickup_wait == 0)
            {
                efManagerSparkleWhiteScaleMakeEffect(&DObjGetStruct(item_gobj)->translate.vec.f, 1.0F);

                itMainDestroyItem(item_gobj);
                return;
            }
            if ((ip->pickup_wait % 2) != 0)
            {
                item_gobj->flags ^= GOBJ_FLAG_HIDDEN;
            }
        }
        if (ip->arrow_timer == 0)
        {
            ip->arrow_timer = ITEM_ARROW_FLASH_INT_DEFAULT;
        }
        ip->arrow_timer--;
    }
    else
    {
        // Item.Cloud.enable_flash (j 0x8044E0DC @ 0x8016F5B4)
        if ((ip->kind != 0x49) && (ip->kind != 0x11A))
        {
            item_gobj->flags = GOBJ_FLAG_NONE;
        }
    }

    if (!(ip->is_hold))
    {
        Vec3f *translate = &DObjGetStruct(item_gobj)->translate.vec.f;

        ip->coll_data.pos_prev = *translate;

        if (ip->hitlag_tics == 0)
        {
            translate->x += ip->physics.vel_air.x;
            translate->y += ip->physics.vel_air.y;
            translate->z += ip->physics.vel_air.z;
        }
        ip->coll_data.pos_diff.x = translate->x - ip->coll_data.pos_prev.x;
        ip->coll_data.pos_diff.y = translate->y - ip->coll_data.pos_prev.y;
        ip->coll_data.pos_diff.z = translate->z - ip->coll_data.pos_prev.z;

        if ((ip->is_attach_surface) && (mpCollisionCheckExistLineID(ip->attach_line_id) != FALSE))
        {
            mpCollisionGetSpeedLineID(ip->attach_line_id, &ip->coll_data.vel_speed);
            ip = itGetStruct(item_gobj);

            translate->x += ip->coll_data.vel_speed.x;
            translate->y += ip->coll_data.vel_speed.y;
            translate->z += ip->coll_data.vel_speed.z;
        }
        else if ((ip->ga == nMPKineticsGround) && (ip->coll_data.floor_line_id != -1) && (ip->coll_data.floor_line_id != -2) && (mpCollisionCheckExistLineID(ip->coll_data.floor_line_id) != FALSE))
        {
            mpCollisionGetSpeedLineID(ip->coll_data.floor_line_id, &ip->coll_data.vel_speed);
            ip = itGetStruct(item_gobj);

            translate->x += ip->coll_data.vel_speed.x;
            translate->y += ip->coll_data.vel_speed.y;
            translate->z += ip->coll_data.vel_speed.z;
        }
        else ip->coll_data.vel_speed.x = ip->coll_data.vel_speed.y = ip->coll_data.vel_speed.z = 0.0F;

        if ((translate->y < gMPCollisionGroundData->map_bound_bottom) || (translate->x > gMPCollisionGroundData->map_bound_right) || (translate->x < gMPCollisionGroundData->map_bound_left) || (translate->y > gMPCollisionGroundData->map_bound_top))
        {
            if ((ip->proc_dead == NULL) || (ip->proc_dead(item_gobj) != FALSE))
            {
                itMainDestroyItem(item_gobj);
                return;
            }
        }
        if (ip->proc_map != NULL)
        {
            u16 prev_mask = ip->coll_data.mask_curr;
            u16 *v0_ptr = NULL;
            ip->coll_data.mask_curr = 0;
            ip->coll_data.is_coll_end = FALSE;
            ip->coll_data.mask_stat = 0;
            ip->coll_data.mask_unk = 0;

            // Surface.item_apply_conveyor_surface (j 0x804EA74C @ 0x8016F8E4)
            if (ip->ga != nMPKineticsGround)
            {
                *(u32 *)(RMX_AT(ip, 0x64, coll_data.vel_push.x)) = 0;
            }
            else if (gSCManagerBattleState->gkind != 7)
            {
                // Surface.get_clipping_flag_ (0x804EA82C) clobbers $t4 = &gMPCollisionVertexData[vid],
                // which 0x804EA820 then stores into ip->coll_data.mask_prev in the delay slot of proc_map.
                u16 v0_idx;
                u16 vid;
                u8 *vtx;
                u32 flag;
                v0_ptr = (u16 *)((u8 *)gMPCollisionVertexLinks + ((u32)ip->coll_data.floor_line_id << 2));
                v0_idx = *v0_ptr;
                vid = *(u16 *)((u8 *)gMPCollisionVertexIDs + ((u32)v0_idx << 1));
                vtx = (u8 *)gMPCollisionVertexData + ((u32)vid << 3) - ((u32)vid << 1);
                flag = (*(u16 *)(vtx + 4)) & 0xFF;
                prev_mask = (u16)(u32)vtx;
                if (((flag == 0x1F) | (flag == 0x20) | (flag == 0x21) | (flag == 0x22)) != 0)
                {
                    if ((((s8)gSCManagerBattleState->gkind == (s32)0xBD) | (((s32)gSCManagerSceneData.scene_curr - 1) == 0xBD) | ((s32)rmxToggleHazardMode[1] <= 0) | ((s32)rmxToggleHazardMode[1] == 1)) != 0)
                    {
                        *(u32 *)(RMX_AT(ip, 0x64, coll_data.vel_push.x)) = rmxSurfaceConveyorSpeed[flag - 0x1F];
                    }
                }
            }
            ip->coll_data.mask_prev = prev_mask;

            if (((sb32 (*)(GObj *, u16 *))ip->proc_map)(item_gobj, v0_ptr) != FALSE)
            {
                itMainDestroyItem(item_gobj);
                return;
            }
        }
        itProcessUpdateAttackPositions(item_gobj);
        itProcessUpdateAttackRecords(item_gobj);
    }
    itVisualsUpdateColAnim(item_gobj);
#endif
}
