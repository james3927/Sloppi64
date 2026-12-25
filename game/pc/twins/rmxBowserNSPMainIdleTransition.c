/* SRD twin of pc/callee/rmxBowserNSPMainIdleTransition.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 323e8093d236ec8dc5f2a2921d0751a50d54fe5884234bbd20a25673425364f6
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserNSP.main_.idletransition_ (0x8054E314), rmxBowserNSPMainIdleTransition from src/remix/verified/turbo_bowser_nsp_main_idle.c.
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
extern void mpCommonSetFighterWaitOrFall(GObj *fighter_gobj);
void rmxBowserNSPMainIdleTransition(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, mpCommonSetFighterWaitOrFall);
}
