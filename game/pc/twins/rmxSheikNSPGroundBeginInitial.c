/* SRD twin of src/remix/callee/rmxSheikNSPGroundBeginInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7be559c19a385cea5626f324819117f6ee5dfbca5d7c18b3557f5d1344eefca2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.ground_begin_initial_ (0x8056585C), rmxSheikNSPGroundBeginInitial from src/remix/verified/bulk122_sheiknsp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSheikNSPBeginInitial from src/remix/verified/bulk122_sheiknsp_p1.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikNSPBeginInitial srd_pull_rmxSheikNSPGroundBeginInitial_rmxSheikNSPBeginInitial
#endif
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
void rmxSheikNSPBeginInitial(GObj *gobj, s32 action_id);
void rmxSheikNSPGroundBeginInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 character_id;
    s32 action_id;

    character_id = fp->fkind;
    if (character_id == 8)
    {
        action_id = 0x166;
    }
    else if (character_id == 0x30)
    {
        action_id = 0x166;
    }
    else
    {
        action_id = 0xea;
    }

    rmxSheikNSPBeginInitial(fighter_gobj, action_id);
}

// ---- pulled in: rmxSheikNSPBeginInitial from src/remix/verified/bulk122_sheiknsp_p1.c
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
void rmxSheikNSPBeginInitial(GObj *gobj, s32 action_id)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 id;

    ftMainSetStatus(gobj, action_id, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);

    id = RMX_AM(RMX_FP_S32, fp, 8, fkind);
    if ((id == 8) || (id == 0x30))
    {
        RMX_CF(0x801576B4, void (*)(FTStruct *), ftKirbyCopySamusSpecialNInitStatusVars)(fp);
    }
    else
    {
        RMX_CF(0x8015DB4C, void (*)(FTStruct *), ftSamusSpecialNStartInitStatusVars)(fp);
    }
    if (RMX_AM(RMX_FP_S32, fp, 0xAE0, passive_vars.samus.charge_recoil) != 6)
    {
        RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.common.dead.wait) = 0;
    }
    else
    {
        RMX_AM(RMX_FP_S32, fp, 0xB18, status_vars.common.dead.wait) = 1;
    }
}
