/* SRD twin of src/remix/callee/rmxPeppyDSPInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 52bac45cba1058b83f21978e8750538c5e86a442b723cf7ef0a4660dce52caec
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): PeppyDSP.initial_ (0x80574BA0), rmxPeppyDSPInitial from src/remix/verified/bulk107_peppydsp.c.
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
#ifdef PORT
#include <it/itremix/itremixflashbang.h>
#endif
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_FP_U8(fp, off) (*(u8 *)((u8 *)(fp) + (off)))
void rmxPeppyDSPInitial(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;
    
    RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
    RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) = 20;
    RMX_FWM(RMX_FP_S32, s32, fp, 0x0B28) = 0;
    
    status_id = 0xEC;
    /* The host keeps a flag in this slot and the active object in its player table. */
#ifdef PORT
    if (itRemixFlashbangGetActive(fp) != NULL)
#else
    if (RMX_AM(RMX_FP_PTR, fp, 0x0ADC, passive_vars.link.boomerang_gobj) != NULL)
#endif
    {
        status_id = 0xEF;
    }
    
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, 0);
    
    RMX_BS(u8, fp, 0x0192, 0x80, (fp->is_special_interrupt = 1));
    
    ftMainPlayAnimEventsAll(fighter_gobj);
}
