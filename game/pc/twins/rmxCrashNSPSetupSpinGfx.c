/* SRD twin of src/remix/callee/rmxCrashNSPSetupSpinGfx.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 15020389aa22bca78e159564f23b8bcfffaad3afc9b9546f4180ced6bc846496
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.setup_spin_gfx_ (0x8057FAA0), rmxCrashNSPSetupSpinGfx from src/remix/verified/turbo_crash_nsp_spin_gfx.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
#include <ft/ftremix/ftremixhooks.h>
extern void *srd_home_rmxCrashSpinColors(void);
extern void *srd_home_rmxKirbySpinColors(void);
#endif
#include "rmx.h"
void rmxCrashNSPSetupSpinGfx(FTStruct *fp, GObj *effect_gobj)
{
    s32 kind;
    u32 *entry;
    DObj *dobj1;
    DObj *dobj2;
    MObj *mat1;
    MObj *mat2;

    RMX_BS(u8, fp, 0x18F, 0x10, fp->is_effect_attach = 1);
#ifndef PORT
    *(u32 *)RMX_AT(effect_gobj, 0x2C, proc_display) = RMX_VS(0x8050610C, ftRemixSizeScaleLinkEffect);
#endif

    kind = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    if (kind == 0x48)
    {
        entry = (u32 *)RMX_DH(0x805804E0, rmxCrashSpinColors, 0);
    }
    else
    {
        entry = (u32 *)RMX_DH(0x80580550, rmxKirbySpinColors, 0);
    }
#ifdef PORT
    entry += (fp->costume < 7 ? fp->costume : 0) * 4;
#else
    entry += ((u32)RMX_IX(fp, 0x10, costume, 0) << 2);
#endif

    dobj1 = *(DObj **)RMX_AT((*(DObj **)RMX_AT(effect_gobj, 0x74, obj)), 0x10, child);
    dobj2 = *(DObj **)RMX_AT(dobj1, 0x10, child);
    mat1 = *(MObj **)RMX_AT(dobj1, 0x80, mobj);
    mat2 = *(MObj **)RMX_AT(dobj2, 0x80, mobj);

    *(u32 *)RMX_AT(mat1, 0x58, sub.primcolor.pack) = entry[0];
    *(u32 *)RMX_AT(mat1, 0x60, sub.envcolor.pack) = entry[1];
    *(u32 *)RMX_AT(mat2, 0x58, sub.primcolor.pack) = entry[2];
    *(u32 *)RMX_AT(mat2, 0x60, sub.envcolor.pack) = entry[3];
#ifdef PORT
    ftRemixSizeScaleLinkEffect(fp, effect_gobj);
#endif
}
