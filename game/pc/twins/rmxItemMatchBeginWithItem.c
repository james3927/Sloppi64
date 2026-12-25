/* SRD twin of pc/callee/rmxItemMatchBeginWithItem.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 72e9b459183055a2d346b76dbb5003e268ecef42dcf10a51347e988bfcff2a52
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.match_begin_with_item_ (0x80453A58), rmxHP_ifCommonAnnounceGoSetStatus from src/remix/hook-parents/ifCommonAnnounceGoSetStatus.c.
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>
#include <sys/obj.h>
#include "rmx.h"

#ifdef PORT
extern u32 srdBsrGoItemIndex(u32 port);
extern u32 srdBsrGoItemKind(u32 index);
extern void srdBsrItemCreateAndAssign(GObj *fighter_gobj, s32 kind, s32 skip_spawn_gfx, s32 skip_pickup_sfx);
#else
extern FTStruct *rmxUnlockPlayerControl(GObj *fighter_gobj);
extern void ifCommonInterfaceSetGObjFlagsAll(u32 flags);
extern s32 RMX_XN(syUtilsRandIntRange)(s32 range);
extern IFPlayerCommon gIFCommonPlayerInterface;

extern u32 rmxStartWithItem[];
extern u32 rmxStartWithTable[];
extern void rmxItemCreateAndAssign(GObj *fighter_gobj, u32 item_id, u32 skip_gfx, u32 skip_sfx);
extern u32 rmxToggleDisableHud[];

#endif
static u32 rmxHP_readSwi(u32 port)
{
#ifdef PORT
    return srdBsrGoItemIndex(port);
#else
    u32 pad_hi[9];
    u32 * volatile slot;
    slot = rmxStartWithItem;
    (void)pad_hi;
    return slot[port];
#endif
}

static void rmxHP_spawnStartItem(FTStruct *ufp, u32 idx)
{
#ifdef PORT
    GObj *fg = ufp->fighter_gobj;

    /* Keep the host's held-item check before a random draw. The padding
     * accesses below are part of the original O32 stack layout only. */
    if (ufp->item_gobj != NULL)
    {
        return;
    }
#else
    u32 pad_sp[2];
    volatile u32 *vp = pad_sp;
    GObj *fg = ufp->fighter_gobj;
    (void)*vp;
#endif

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
#ifdef PORT
        srdBsrItemCreateAndAssign(fg, srdBsrGoItemKind(idx), 1, 1);
#else
        rmxItemCreateAndAssign(fg, rmxStartWithTable[idx], 1, 1);
#endif
    }
}

#ifdef PORT
/* The host already unlocks control and owns camera, GO and HUD state.
 * Select only the start-item hook, once per fighter. */
void rmxItemMatchBeginWithItem(GObj *fighter_gobj)
{
        FTStruct *ufp = ftGetStruct(fighter_gobj);
        u32 idx;
#else
void rmxHP_ifCommonAnnounceGoSetStatus(void)
{
    GObj *fighter_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];

    while (fighter_gobj != NULL)
    {
        FTStruct *ufp = rmxUnlockPlayerControl(fighter_gobj);
        u32 idx;

        ftGetStruct(fighter_gobj)->camera_mode = nFTCameraModeDefault;

#endif
        idx = rmxHP_readSwi(ufp->player);
        if (idx != 0)
        {
            rmxHP_spawnStartItem(ufp, idx);
        }

#ifdef PORT
}
#else
        fighter_gobj = fighter_gobj->link_next;
    }
    gSCManagerBattleState->game_status = nSCBattleGameStatusGo;

    if (rmxToggleDisableHud[1] & 2)
    {
        ifCommonInterfaceSetGObjFlagsAll(1);
        gIFCommonPlayerInterface.is_magnify_display = FALSE;
    }
    else
    {
        gIFCommonPlayerInterface.is_magnify_display = TRUE;
    }
}
#endif
