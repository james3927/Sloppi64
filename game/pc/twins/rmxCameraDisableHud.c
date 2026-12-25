/* SRD twin of src/remix/hook-parents/ifCommonAnnounceGoSetStatus.c (go_hud_layout.py).
 * source-sha256-lf: 7384bbe8f15ad1d5cee9c2b0ab29a6f8aba7b0a47fab358c3ed7437337f7631b
 * PC uses only Camera.disable_hud_ [0x8048A2E0, 0x8048A314). */
#ifdef PORT
#include <if/interface.h>
#include "rmx.h"

#undef rmxToggleDisableHud
extern void *srd_home_rmxToggleDisableHud(void);
#define rmxToggleDisableHud ((const u32 *)srd_home_rmxToggleDisableHud())

sb32 rmxCameraDisableHud(void)
{
#else
// Hook parent: ifCommonAnnounceGoSetStatus (vanilla 0x801121C4, ovl2, ROM 0x08D9C4, 112 bytes).
// Folded Remix 2.0.1 patches:
//   0x801121F4  Item.match_begin_with_item_ (src/Item.asm:1729, 0x80453A58, 188 B):
//               spawns per-port start_with_item (or random 1..18 when idx == 0x13) on GO.
//   0x80112228  Camera.disable_hud_ (src/Camera.asm:917, 0x8048A2E0, 52 B):
//               when Toggles.entry_disable_hud (+4) & 2, hides HUD GObjs and clears is_magnify_display.
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>
#include <sys/obj.h>

extern FTStruct *rmxUnlockPlayerControl(GObj *fighter_gobj);
extern void ifCommonInterfaceSetGObjFlagsAll(u32 flags);
extern s32 syUtilsRandIntRange(s32 range);
extern IFPlayerCommon gIFCommonPlayerInterface;

extern u32 rmxStartWithItem[];
extern u32 rmxStartWithTable[];
extern void rmxItemCreateAndAssign(GObj *fighter_gobj, u32 item_id, u32 skip_gfx, u32 skip_sfx);
extern u32 rmxToggleDisableHud[];

static u32 rmxHP_readSwi(u32 port)
{
    u32 pad_hi[9];
    u32 * volatile slot;
    slot = rmxStartWithItem;
    (void)pad_hi;
    return slot[port];
}

static void rmxHP_spawnStartItem(FTStruct *ufp, u32 idx)
{
    u32 pad_sp[2];
    volatile u32 *vp = pad_sp;
    GObj *fg = ufp->fighter_gobj;
    (void)*vp;

    if (fg != NULL)
    {
        if (idx == 0x13)
        {
            s32 r = syUtilsRandIntRange(0x13);
            if (r == 0)
            {
                r += 1;
            }
            idx = (u32)r;
        }
        rmxItemCreateAndAssign(fg, rmxStartWithTable[idx], 1, 1);
    }
}

void rmxHP_ifCommonAnnounceGoSetStatus(void)
{
    GObj *fighter_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];

    while (fighter_gobj != NULL)
    {
        FTStruct *ufp = rmxUnlockPlayerControl(fighter_gobj);
        u32 idx;

        ftGetStruct(fighter_gobj)->camera_mode = nFTCameraModeDefault;

        idx = rmxHP_readSwi(ufp->player);
        if (idx != 0)
        {
            rmxHP_spawnStartItem(ufp, idx);
        }

        fighter_gobj = fighter_gobj->link_next;
    }
    gSCManagerBattleState->game_status = nSCBattleGameStatusGo;

#endif
    if ((rmxToggleDisableHud[1] & 2) != 0)
    {
        ifCommonInterfaceSetGObjFlagsAll(1);
#ifdef PORT
        return TRUE;
    }
    return FALSE;
}
#else
        gIFCommonPlayerInterface.is_magnify_display = FALSE;
    }
    else
    {
        gIFCommonPlayerInterface.is_magnify_display = TRUE;
    }
}
#endif
