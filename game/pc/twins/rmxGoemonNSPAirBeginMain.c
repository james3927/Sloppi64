/* SRD twin of src/remix/callee/rmxGoemonNSPAirBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 240ccdc9ff6730dc04c8115392f3a86c9907c57df9894971c1825a127276218f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): GoemonNSP.air_begin_main_ (0x80570634), rmxGoemonNSPAirBeginMain from src/remix/verified/bulk059_goemonnsp_p0.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxGoemonNSPAirEndInitial from src/remix/verified/bulk058_goemonnsp_p2.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxGoemonNSPAirEndInitial srd_pull_rmxGoemonNSPAirBeginMain_rmxGoemonNSPAirEndInitial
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_G_S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
void rmxGoemonNSPAirEndInitial(GObj *gobj);
void rmxGoemonNSPAirBeginMain(GObj *gobj)
{
    FTStruct *fp;
    s32 temp;

    fp = ftGetStruct(gobj);
    temp = RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1);
    if (temp != 0)
    {
        temp = RMX_AM(RMX_G_S16, fp, 0x1BC, input.pl.button_hold) & 0x4000;
        if (temp == 0)
        {
            rmxGoemonNSPAirEndInitial(gobj);
            return;
        }
    }
    ftAnimEndCheckSetStatus(gobj, (void *)RMX_VS(0x805704E4, ftRemixGoemonNSPAirWaitInitial));
}

// ---- pulled in: rmxGoemonNSPAirEndInitial from src/remix/verified/bulk058_goemonnsp_p2.c
void rmxGoemonNSPAirEndInitial(GObj *gobj)
{
    FTStruct *fp;
    s32 status_id;

    fp = ftGetStruct(gobj);
    
    if (fp->fkind == 8) {
        status_id = 0x192;
    } else if (fp->fkind == 0x30) {
        status_id = 0x192;
    } else {
        status_id = 0xee;
    }

    ftMainSetStatus(gobj, status_id, 0.0f, 1.0f, 0);
    ftMainPlayAnimEventsAll(gobj);
}
