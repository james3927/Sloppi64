/* SRD twin of src/remix/callee/rmxEbiNSPGroundToAir.c (callee twin, written by make_callee.py).
 * source-sha256-lf: b08ade6e1be36ad6e8f997dd1392e043f218a64a5aca682382ee98c4a3ba888f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiNSP.ground_to_air_ (0x8057B3BC), rmxEbiNSPGroundToAir from src/remix/verified/bulk045_ebinsp_p2.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#ifdef PORT
#include "remix/remix_ram_image.h"
/* EbiNSP.ground_to_air_table, from the player's ROM: the air status for each ground status (Begin, five Wait phases, End). */
#define RMX_GROUND_TO_AIR(i) ((s32)remix_ram_image_read_half(0x8057b53cU + (u32)(i) * 2))
#else
extern u16 ground_to_air_table[];
#define RMX_GROUND_TO_AIR(i) (ground_to_air_table[i])
#endif
void rmxEbiNSPGroundToAir(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);

    mpCommonSetFighterAir(fp);
    ftMainSetStatus(gobj, RMX_GROUND_TO_AIR(ftGetStruct(gobj)->status_id - 229), gobj->anim_frame, 1.0F, 0x0803);
    ftPhysicsClampAirVelXMax(fp);
}
