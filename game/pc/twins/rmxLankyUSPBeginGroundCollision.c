/* SRD twin of pc/callee/rmxLankyUSPBeginGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7613c86ae30831a8aee534337351131a7fcc91ea82b6ca30b48ea2ff10c9de8d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): LankyUSP.begin_ground_collision_ (0x805898C4), rmxLankyUSPBeginGroundCollision from src/remix/verified/lanky_usp_begin_ground_collision.c.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH61_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <mp/mptypes.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxLankyUSPBeginGroundToAir(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH61_H_ */
sb32 rmxLankyUSPBeginGroundCollision(GObj *fighter_gobj)
{
    return mpCommonProcFighterOnFloor(fighter_gobj, rmxLankyUSPBeginGroundToAir);
}
