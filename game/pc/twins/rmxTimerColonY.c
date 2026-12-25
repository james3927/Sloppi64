/* SRD twin of pc/callee/rmxTimerColonY.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 1f91003a62309cb6bae5384334b63d09589df9293bc69e40c955696e9897fdc2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DragonKingHUD.adjust_timer_position_._colon (0x80516CC8), rmxHP_ifCommonTimerMakeDigits from src/remix/hook-parents/ifCommonTimerMakeDigits.c.
#include <if/interface.h>
#include <ef/effect.h>
#include <ft/fighter.h>
#include <it/item.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include <sys/video.h>
#include <sys/rdp.h>
#include <reloc_data.h>

#ifdef PORT
#include <gm/gmremixtoggle.h>
#include <gm/gmremixpanel.h>
#endif
#include "rmx.h"

#ifdef PORT
/* The native timer uses this Y for the colon. The selected digit
 * display computes its own position. Preserve the override order. */
f32 rmxTimerColonY(void)
{
    f32 timer_y;
    s32 input_state;
    u32 dk_toggle;
#else
extern u8 sIFCommonTimerDigitsInterface[4];
extern void ifCommonTimerProcDisplay(GObj *interface_gobj);
extern void ifCommonTimerSetAttr(void);
extern s32 rmxInputDisplayStateTable[];

SObj* rmxHP_ifCommonTimerMakeDigits(void)
{
    GObj *interface_gobj;
    SObj *sobj;
    f32 timer_y;
    volatile s32 *input_tbl;
    s32 input_state;
    u32 dk_toggle;

    if (!(gSCManagerBattleState->game_rules & SCBATTLE_GAMERULE_TIME) || (gSCManagerBattleState->time_limit == SCBATTLE_TIMELIMIT_INFINITE))
    {
        return NULL;
    }

    ifCommonTimerSetAttr();

    interface_gobj = gcMakeGObjSPAfter(nGCCommonKindInterface, NULL, nGCCommonLinkIDInterface, GOBJ_PRIORITY_DEFAULT);

    gcAddGObjDisplay(interface_gobj, ifCommonTimerProcDisplay, 23, GOBJ_PRIORITY_DEFAULT, ~0);

    lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[3], (intptr_t)RMX_LL(llIFCommonTimerDigit0Sprite)));
    lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[3], (intptr_t)RMX_LL(llIFCommonTimerDigit0Sprite)));
    lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[3], (intptr_t)RMX_LL(llIFCommonTimerDigit0Sprite)));
    lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[3], (intptr_t)RMX_LL(llIFCommonTimerDigit0Sprite)));

    sobj = lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[3], RMX_LL(llIFCommonTimerSymbolColonSprite)));
#endif
    timer_y = 30.0F;
#ifdef PORT
    input_state = gmRemixPanel(INPUT_DISPLAY, 3);
#else
    input_tbl = rmxInputDisplayStateTable;
    input_state = input_tbl[3];
#endif
    if (input_state == 1)
    {
        timer_y = 52.0F;
    }

#ifdef PORT
    dk_toggle = gmRemixToggle(dragon_king_hud);
#else
    dk_toggle = *(u32 *)RMX_RA(0x80466FF4);
#endif
    if (dk_toggle != 2)
    {
        if ((dk_toggle == 1) || (gSCManagerBattleState->gkind == 0x35) || (gSCManagerBattleState->gkind == 0xAD))
        {
            timer_y = 212.0F;
        }
    }

#ifdef PORT
    return timer_y;
#else
    sobj->pos.x = (s32)(260.0F - (sobj->sprite.width * 0.5F));
    sobj->pos.y = (s32)(timer_y - (sobj->sprite.height * 0.5F));

    sIFCommonTimerDigitsInterface[0] = sIFCommonTimerDigitsInterface[1] = sIFCommonTimerDigitsInterface[2] = sIFCommonTimerDigitsInterface[3] = 10;

    return sobj;
#endif
}
