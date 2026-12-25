/* SRD twin of src/remix/callee/rmxDededeUSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6ac7fdb45d9bc19ebde81f40f3003c9e6aee471f21f8201696060e766914583d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeUSP.begin_main_ (0x8056C614), rmxDededeUSPBeginMain from src/remix/verified/dedede_dragonking_special_anim_end.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDededeUSPMoveInitial from src/remix/verified/bulk038_dededeusp.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeUSPMoveInitial srd_pull_rmxDededeUSPBeginMain_rmxDededeUSPMoveInitial
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH29_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftanimend.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <gm/gmdef.h>
#include <PR/os.h>
void rmxDededeUSPMoveInitial(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH29_H_ */
void rmxDededeUSPBeginMain(GObj *fighter_gobj)
{
    ftAnimEndCheckSetStatus(fighter_gobj, rmxDededeUSPMoveInitial);
}

// ---- pulled in: rmxDededeUSPMoveInitial from src/remix/verified/bulk038_dededeusp.c
#include <ft/fttypes.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpdef.h>
#include <PR/gu.h>
#include "rmx.h"
void rmxDededeUSPMoveInitial(GObj *fighter_gobj)
{
    ftMainSetStatus(fighter_gobj, 0xE5, 0.0F, 1.0F, 1);
    ftMainPlayAnimEventsAll(fighter_gobj);
}
