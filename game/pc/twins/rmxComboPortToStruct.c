/* SRD twin of pc/callee/rmxComboPortToStruct.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d2e0acfdbbee93961c9ecef8967ea2ef7e2ba5fcbf21881a70ad43172b821f4f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Character.port_to_struct_ (0x8049EA34), rmxCharacterPortToStruct from src/remix/verified/rc_8049ea34_character_port_to_struct.c.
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

#include "rmx.h"
#ifdef PORT
#include <sc/scene.h>
#include <sys/objman.h>

/* Combo setup supplies a signed player index. VS creates one fighter per
 * occupied port. Keep the native slot lookup for 1P, which can have a
 * different fighter roster, and preserve the empty-slot result. */
FTStruct *rmxComboPortToStruct(s32 port)
{
    GObj *gobj = gSCManagerBattleState->players[port].fighter_gobj;

    if (gobj == NULL || gSCManagerSceneData.scene_curr != nSCKindVSBattle)
    {
        return gobj ? ftGetStruct(gobj) : NULL;
    }
    gobj = gGCCommonLinks[nGCCommonLinkIDFighter];
#else
FTStruct *rmxCharacterPortToStruct(u32 port)
{
    GObj *gobj = *(GObj **)RMX_DX(0x800466FC, &gGCCommonLinks[3]);
#endif

    while (gobj != NULL)
    {
        FTStruct *fp = (FTStruct *)gobj->user_data.p;
        if (fp->player == port)
        {
            return fp;
        }
        gobj = gobj->link_next;
    }
    return NULL;
}
