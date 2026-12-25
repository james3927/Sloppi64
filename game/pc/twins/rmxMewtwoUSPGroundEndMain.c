/* SRD twin of src/remix/callee/rmxMewtwoUSPGroundEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 47f8c09d3e7a96a438c27b799d4c6f83f9b7a9e9d9ead790c1d4a04acdb13208
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MewtwoUSP.ground_end_main_ (0x8055AA68), rmxMewtwoUSPGroundEndMain from src/remix/verified/bulk098_mewtwousp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMewtwoUSPEndInvisibility srd_pull_rmxMewtwoUSPGroundEndMain_rmxMewtwoUSPEndInvisibility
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
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_FP_U8(fp, off) (*(u8 *)((u8 *)(fp) + (off)))
extern void rmxMewtwoUSPEndInvisibility(FTStruct *fp);
void rmxMewtwoUSPGroundEndMain(GObj *fighter_gobj)
{
    volatile uintptr_t pad[4];
    pad[0] = (uintptr_t)fighter_gobj;
    
    rmxMewtwoUSPEndInvisibility((FTStruct *)RMX_AM(RMX_FP_PTR, fighter_gobj, 0x84, user_data.p));
    ftAnimEndSetWait((GObj *)pad[0]);
}
void rmxMewtwoUSPEndInvisibility(FTStruct *fp)
{
    u32 bit_field = RMX_BR(u8, fp, 0x18D);
    u32 cond = RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2);
    
    bit_field &= 0xFFFE;
    if (cond != 0)
    {
        bit_field |= 1;
    }
    RMX_BW(u8, fp, 0x18D, bit_field);
}
