/* SRD twin of pc/callee/rmxCrashNSPCreateSpinGfx.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 22721e7690772995ea7271b735d61cc39f1c95c41ad8f7b09e1eb0b1b3a0e721
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.create_spin_gfx_ (0x8058036C), rmxCrashNSPCreateSpinGfx from src/remix/verified/bulk025_crashnsp.c.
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
#ifdef PORT
#include <ef/efmanager.h>
extern EFDesc *rmxCrashSpinDesc(sb32 is_kirby);

/* The O32 a1 only passes through the allocator to the Link effect tail.
 * Both PC callers supply the fighter, which owns the pause callbacks. */
GObj *rmxCrashNSPCreateSpinGfx(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    EFDesc *desc = rmxCrashSpinDesc((fp->fkind == nFTKindKirby) || (fp->fkind == 0x30));
    GObj *spin = efManagerMakeEffectNoForce(desc);
    if (spin == NULL)
    {
        return NULL;
    }
    /* Finish the effect as Link's tail at 0x80103398 does. */
    efGetStruct(spin)->fighter_gobj = gobj;
    fp->proc_lagstart = ftParamProcPauseEffect;
    fp->proc_lagend = ftParamProcResumeEffect;
    DObjGetStruct(spin)->user_data.p = fp->joints[nFTPartsJointTopN];
    DObjGetStruct(spin)->rotate.vec.f.y = (fp->lr == +1) ? F_CLC_DTOR32(30.0F) : F_CLC_DTOR32(210.0F);
    return spin;
}
#else
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
extern u32 spin_gfx_struct[];
extern u32 kirby_spin_gfx_struct[];

// Address:  0x8058036c
/* a1 is a hidden register input passed through to the tail-called routine */
void *rmxCrashNSPCreateSpinGfx(GObj *gobj, s32 a1)
{
    u32 *desc = spin_gfx_struct;
    s32 id = RMX_FP_S32(ftGetStruct(gobj), 8);
    void *ret;

    if ((id == 8) || (id == 0x30))
    {
        desc = kirby_spin_gfx_struct;
        desc[1] = *(u32 *)0x804CB1C0 + 0xCC4;
    }
    ret = RMX_CF(0x800FDAFC, void *(*)(void *, s32), efManagerMakeEffectNoForce)(desc, a1);
    return ((void *(*)(void *, s32, GObj *))0x80103398)(ret, a1, gobj);
}
#endif
