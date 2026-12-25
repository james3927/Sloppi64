/* SRD twin of src/remix/hook-parents/gmCameraUpdateInterests.c (written by make_twin.py).
 * source-sha256-lf: 01772e2f7065f8afbb7c21468c2d21486c7699aee63d8605bb5c330fb21cdbec
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_gmCameraUpdateInterests -> BSR's gmCameraUpdateInterests through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include <gr/ground.h>
#include <it/item.h>
#include <wp/weapon.h>
#include <if/interface.h>
#include <sc/scene.h>
#include <sys/debug.h>
#include <sys/rdp.h>
#include "rmx.h"

#define RMX_VS_SMASHKETBALL 4
#define RMX_IT_BASKETBALL 0x40

extern f32 rmxSizeMultiplierTable[];
extern s32 rmxVSModeFlag;
extern const char rmxCameraPlayerOverflow[];
extern f32 gmCameraCalcFighterZoomRange(FTStruct *fp, f32 camera_zoom);

void rmxHP_gmCameraUpdateInterests(Vec3f *vec, f32 *hz, f32 *vt)
{
    s32 players_num;
    s32 i;
    FTCamera cams[GMCOMMON_PLAYERS_MAX];
    FTStruct *fp;
    WPStruct *wp;
    f32 pos_top;
    f32 pos_left;
    f32 pos_bottom;
    f32 ft_right;
    f32 ft_top;
    f32 ft_left;
    f32 ft_bottom;
    f32 zoom;
    GObj *fighter_gobj;
    FTStruct *cam_fp;
    f32 wp_top;
    f32 wp_bottom;
    f32 wp_left;
    f32 wp_right;
    f32 adjust;
    f32 gm_top;
    f32 gm_bottom;
    f32 gm_left;
    f32 gm_right;
    f32 pos_right;
    GObj *weapon_gobj;
    s32 lr;
    Vec3f weapon_pos;

    fighter_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];

    players_num = 0;

    while (fighter_gobj != NULL)
    {
        fp = ftGetStruct(fighter_gobj);

        switch (fp->camera_mode)
        {
        default:
            if (players_num >= ARRAY_COUNT(cams))
            {
                while (TRUE)
                {
                    syDebugPrintf(rmxCameraPlayerOverflow);
                    scManagerRunPrintGObjStatus();
                }
            }
            cams[players_num].target_fp = fp;

            switch (fp->camera_mode)
            {
            default:
                cams[players_num].target_pos = DObjGetStruct(fighter_gobj)->translate.vec.f;
                break;

            case nFTCameraModeEntry:
            case nFTCameraModeExplain:
                cams[players_num].target_pos = fp->entry_pos;
                break;

            case nFTCameraModeDeadUp:
                cams[players_num].target_pos = fp->status_vars.common.dead.pos;
                break;
            }
            /* Size.adjust_camera_center_point_ scales only the offset. */
            cams[players_num].target_pos.y += fp->attr->cam_offset_y * rmxSizeMultiplierTable[fp->player];

            if ((gSCManagerBattleState->game_type == nSCBattleGameType1PGame) && (gSCManagerBattleState->players[fp->player].is_spgame_enemy != FALSE))
            {
                /* Keep the vanilla switch before the team bounds call. */
                switch (fp->camera_mode)
                {
                default:
                    break;
                }
                gmCameraSetTeamBoundsPosition(&cams[players_num].target_pos);
            }
            else switch (fp->camera_mode)
            {
            case nFTCameraModeDeadUp:
                gmCameraSetDeadUpStarPosition(&cams[players_num].target_pos);
                break;

            default:
                gmCameraSetBoundsPosition(&cams[players_num].target_pos);
                break;
            }
            players_num++;
            break;

        case nFTCameraModeGhost:
            break;
        }
        fighter_gobj = fighter_gobj->link_next;
    }
    if (players_num != 0)
    {
        ft_top = 65536.0F;
        ft_bottom = -65536.0F;
        ft_left = -65536.0F;
        ft_right = 65536.0F;

        gm_bottom = 65536.0F;
        gm_top = -65536.0F;
        gm_left = 65536.0F;
        gm_right = -65536.0F;

        zoom = gmCameraGetPlayerNumZoomRange(players_num);

        for (i = 0; i < players_num; i++)
        {
            cam_fp = cams[i].target_fp;

            adjust = gmCameraCalcFighterZoomRange(cam_fp, zoom);

            lr = ((cam_fp->camera_mode == nFTCameraModeEntry) || (cam_fp->camera_mode == nFTCameraModeExplain)) ?
            cam_fp->status_vars.common.entry.lr : cam_fp->lr;

            if (lr == -1)
            {
                pos_left = cams[i].target_pos.x - (1000.0F * adjust);
                pos_right = cams[i].target_pos.x + (700.0F * adjust);
            }
            else
            {
                pos_left = cams[i].target_pos.x - (700.0F * adjust);
                pos_right = cams[i].target_pos.x + (1000.0F * adjust);
            }
            if (gm_left > pos_left)
            {
                gm_left = pos_left;
            }
            if (gm_right < pos_right)
            {
                gm_right = pos_right;
            }
            pos_top = cams[i].target_pos.y + (700.0F * adjust);
            pos_bottom = cams[i].target_pos.y + (-700.0F * adjust);

            if (gm_bottom > pos_bottom)
            {
                gm_bottom = pos_bottom;
            }
            if (gm_top < pos_top)
            {
                gm_top = pos_top;
            }
            if (cams[i].target_pos.x < ft_right)
            {
                ft_right = cams[i].target_pos.x;
            }
            if (cams[i].target_pos.x > ft_left)
            {
                ft_left = cams[i].target_pos.x;
            }
            if (cams[i].target_pos.y < ft_top)
            {
                ft_top = cams[i].target_pos.y;
            }
            if (cams[i].target_pos.y > ft_bottom)
            {
                ft_bottom = cams[i].target_pos.y;
            }
            cams[i].unk_ftcobj_0x10 = adjust;
        }
        weapon_gobj = gGCCommonLinks[nGCCommonLinkIDWeapon];

        while (weapon_gobj != NULL)
        {
            wp = wpGetStruct(weapon_gobj);

            if (wp->is_camera_follow)
            {
                weapon_pos = DObjGetStruct(weapon_gobj)->translate.vec.f;

                wp_left = ft_right - 1000.0F;
                wp_right = ft_left + 1000.0F;
                wp_bottom = ft_top - 1000.0F;
                wp_top = ft_bottom + 1000.0F;

                gmCameraSetBoundsPosition(&weapon_pos);

                if (weapon_pos.x < wp_left)
                {
                    weapon_pos.x = wp_left;
                }
                if (weapon_pos.x > wp_right)
                {
                    weapon_pos.x = wp_right;
                }
                if (weapon_pos.y < wp_bottom)
                {
                    weapon_pos.y = wp_bottom;
                }
                if (weapon_pos.y > wp_top)
                {
                    weapon_pos.y = wp_top;
                }
                if ((weapon_pos.x - 1000.0F) < gm_left)
                {
                    gm_left = (weapon_pos.x - 1000.0F);
                }
                if ((weapon_pos.x + 1000.0F) > gm_right)
                {
                    gm_right = (weapon_pos.x + 1000.0F);
                }
                if ((weapon_pos.y - 1000.0F) < gm_bottom)
                {
                    gm_bottom = (weapon_pos.y - 1000.0F);
                }
                if ((weapon_pos.y + 1000.0F) > gm_top)
                {
                    gm_top = (weapon_pos.y + 1000.0F);
                }
            }
            weapon_gobj = weapon_gobj->link_next;
        }

        /* Smashketball.camera_follow runs before the half-extents are computed. */
        if (rmxVSModeFlag == RMX_VS_SMASHKETBALL)
        {
            GObj *item_gobj = gGCCommonLinks[nGCCommonLinkIDItem];

            while (item_gobj != NULL)
            {
                ITStruct *ip = itGetStruct(item_gobj);

                if (ip->kind == RMX_IT_BASKETBALL)
                {
                    Vec3f *pos;

                    /* A respawning ball ends the entire item scan. */
                    if (RMX_BBALL_RESPAWN(ip) != 0)
                    {
                        break;
                    }
                    pos = &DObjGetStruct(item_gobj)->translate.vec.f;
                    if (pos->x - 1000.0F < gm_left)
                    {
                        gm_left = pos->x - 1000.0F;
                    }
                    if (pos->x + 1000.0F > gm_right)
                    {
                        gm_right = pos->x + 1000.0F;
                    }
                    /* Keep the floor visible even when the ball falls below it. */
                    if (-1000.0F < gm_bottom)
                    {
                        gm_bottom = -1000.0F;
                    }
                    if (pos->y + 1000.0F > gm_top)
                    {
                        gm_top = pos->y + 1000.0F;
                    }
                }
                item_gobj = item_gobj->link_next;
            }
        }
        *hz = (gm_right - gm_left) * 0.5F;
        *vt = (gm_top - gm_bottom) * 0.5F;

        vec->x = ((gm_left + gm_right) * 0.5F);
        vec->y = (0.5F - gmCameraGetTargetAtY((*vt < *hz) ? *hz : *vt)) * (gm_bottom + gm_top);
        vec->z = 0.0F;
    }
    else
    {
        vec->x = vec->y = vec->z = 0.0F;

        *hz = *vt = 2000.0F;
    }
}
