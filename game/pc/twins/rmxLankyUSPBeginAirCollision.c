/* SRD twin of pc/callee/rmxLankyUSPBeginAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ab7cc4b5d160ba04e6d32bb45a5b1965d4023586a422f4021e1ba3e8fabb549f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.begin_air_collision_ (0x805898E8), rmxLankyUSPBeginAirCollision from src/remix/verified/lanky_usp_begin_air_collision.c.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH63_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <sys/utils.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#ifdef PORT
#define rmxLankyUSPBeginAirToGround ftRemixLankyUSPBeginAirToGround
void ftRemixLankyUSPBeginAirToGround(GObj *fighter_gobj);
#else
void rmxLankyUSPBeginAirToGround(GObj *fighter_gobj);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH63_H_ */
sb32 rmxLankyUSPBeginAirCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterLanding(fighter_gobj, rmxLankyUSPBeginAirToGround);
}
