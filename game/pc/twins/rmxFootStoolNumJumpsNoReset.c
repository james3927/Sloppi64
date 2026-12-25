/* SRD twin of src/remix/callee/rmxFootStoolNumJumpsNoReset.c (G3b seam, FootStool.num_jumps_no_reset).
 * source-sha256-lf: 28a5658794302352375becd372d19a7ae0fb9c7a2290809f2ca2eff61e8cd480
 * FootStool.num_jumps_no_reset (0x80511CE4): mpCommonSetFighterAir calls this in place of BSR's inline
 * ftRemixFootStoolPreservesJumps test (pc/patches/decomp/zz-srd-footstool-jumps.patch). RMX_FOOTSTOOL_RESETS_JUMPS
 * compares proc_map with BSR's static footstool map callback, FootStool.footstool_air_collision_ at 0x805121A0. */
// SRD callee unit (make_callee.py): FootStool.num_jumps_no_reset (0x80511CE4), rmxFootStoolNumJumpsNoReset from src/remix/verified/bulk052_footstool.c.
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxFootStoolNumJumpsNoReset(void *fp)
{
    /* Hooked via j from mpCommonSetFighterAir (0x800DEEE4), a leaf function whose
     * _return (0x800DEEEC) is `jr ra; swc1 f6, 0x50(a0)` with f6 = 0.0F and live-in
     * t9 = 1 (nMPKineticsAir) for `sb t9, 0x148(a0)` (fp->jumps_used = 1). */
    if (RMX_FOOTSTOOL_RESETS_JUMPS(fp))
    {
        *(RMX_AT(RMX_NATIVE(FTStruct *, fp), 0x148, jumps_used)) = 1;
    }
    *(s32 *)(RMX_AT(RMX_NATIVE(FTStruct *, fp), 0x50, physics.vel_air.z)) = 0;
}
