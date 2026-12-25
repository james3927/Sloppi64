/* SRD twin of pc/callee/rmxLankyUSPTurnIntial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: f08591e1aa587a34d85a9c0c3033282b57d7c2cac892999330d2f2c431d4d90d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.turn_intial_ (0x80589484), rmxLankyUSPTurnIntial from src/remix/verified/bulk075_lankyusp_p1.c.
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void ftMainSetStatus(GObj *gobj, s32 action, f32 start_frame, f32 anim_speed, u32 flags);
extern void ftMainPlayAnimEventsAll(GObj *gobj);
void rmxLankyUSPTurnIntial(GObj *gobj, void *arg1, void *arg2, s32 arg3)
{
    ftMainSetStatus(gobj, 0xE8, 0.0F, 1.0F, 0x803);
    ftMainPlayAnimEventsAll(gobj);
}
