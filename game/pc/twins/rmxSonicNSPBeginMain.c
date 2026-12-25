/* SRD twin of src/remix/callee/rmxSonicNSPBeginMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ff68b90a6cc3849d6de3de65d42e4254b97ef65c734bd91e53b997678343dbbe
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicNSP.begin_main_ (0x8055F658), rmxSonicNSPBeginMain from src/remix/verified/sonic_nsp_begin_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH27_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftcommon.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define CHAR_ID_JKIRBY     0x30 /* 48 */
#define SONIC_NSP_TARGET_PTR_OFFSET        0x0B18
extern void rmxSonicNSPCheckForTargets(GObj *fighter_gobj);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH27_H_ */
static s32 rmxSonicNSPPickStatus(FTStruct *fp, s32 sonic, s32 kirby, s32 ssonic)
{
    if ((fp->fkind == 8) || (fp->fkind == CHAR_ID_JKIRBY))
    {
        if (*(s8 *)(RMX_AT(fp, 0x0980, modelpart_status[2].modelpart_id_base)) != 0x2F)
        {
            return kirby;
        }
        return ssonic;
    }
    return sonic;
}
static void rmxSonicNSPMoveInitialC(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 dir;
    DObj *top;

    RMX_CF(0x800E6F24, void (*)(GObj *, s32, f32, f32, u32), ftMainSetStatus)(fighter_gobj, rmxSonicNSPPickStatus(fp, 0xFE, 351, 456), 0.0F, 1.0F, 0); /* ftMainSetStatus */
    RMX_CF(0x800E0830, void (*)(GObj *), ftMainPlayAnimEventsAll)(fighter_gobj); /* ftMainPlayAnimEventsAll */

    *(u32 *)(RMX_FW(u32, fp, 0x0B20)) = 0xBEBBA861; /* DEFAULT_ANGLE */
    dir = (f32)fp->lr;
    top = (*(DObj **)RMX_AT((*(GObj **)RMX_AT(fp, 0x0004, fighter_gobj)), 0x0074, obj));
    *(f32 *)(RMX_AT(top, 0x0038, rotate.vec.f.z)) = dir * (*(f32 *)(RMX_FW(f32, fp, 0x0B20)));
    *(s32 *)(RMX_FW(s32, fp, 0x0B28)) = 12; /* DURATION */
}
static void rmxSonicNSPLockedMoveInitialC(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    f32 dir;
    f32 *pos;
    f32 *tgt;
    f32 xdiff;
    f32 ydiff;
    f32 angle;
    DObj *top;

    RMX_CF(0x800E6F24, void (*)(GObj *, s32, f32, f32, u32), ftMainSetStatus)(fighter_gobj, rmxSonicNSPPickStatus(fp, 0xFF, 352, 457), 0.0F, 1.0F, 0); /* ftMainSetStatus */
    RMX_CF(0x800E0830, void (*)(GObj *), ftMainPlayAnimEventsAll)(fighter_gobj); /* ftMainPlayAnimEventsAll */

    pos = *(f32 **)(RMX_AT(fp, 0x0078, coll_data.p_translate));
    tgt = (f32 *)RMX_AT((*(DObj **)RMX_AT((*(GObj **)RMX_FWA(GObj *, fp, 0x0B18, srdBsrSonicNSPTarget, sizeof(GObj *))), 0x0074, obj)), 0x001C, translate.vec.f);
    dir = (f32)fp->lr;
    xdiff = (tgt[0] - pos[0]) * dir;
    ydiff = tgt[1] - pos[1];
    angle = RMX_CF(0x8001863C, f32 (*)(f32, f32), syUtilsArcTan2)(ydiff, xdiff); /* atan2f(y, x) */
    if (!(-0.6108649969100952F < angle))
    {
        angle = -0.6108649969100952F; /* 0xBF1C61A6 */
    }
    else if (!(angle < 0.6108649969100952F))
    {
        angle = 0.6108649969100952F; /* 0x3F1C61A6 */
    }
    *(f32 *)(RMX_FW(f32, fp, 0x0B20)) = angle;
    top = (*(DObj **)RMX_AT((*(GObj **)RMX_AT(fp, 0x0004, fighter_gobj)), 0x0074, obj));
    *(f32 *)(RMX_AT(top, 0x0038, rotate.vec.f.z)) = dir * angle;
    *(s32 *)(RMX_FW(s32, fp, 0x0B28)) = 20; /* LOCKED_DURATION */
}
void rmxSonicNSPBeginMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    /*
     * Check temp variable 1 at offset 0x017C (motion_vars.flags.flag0):
     * - flag0 == 0: still in initial startup phase.
     * - flag0 == 1: charging phase; continue charging if B is held.
     * - flag0 != 1: forced launch.
     */
    if (fp->motion_vars.flags.flag0 == 0)
    {
        return;
    }

    if (fp->motion_vars.flags.flag0 == 1)
    {
        if (fp->input.pl.button_hold & B_BUTTON)
        {
            return;
        }
    }

    /* Target search and movement initiation */
    rmxSonicNSPCheckForTargets(fighter_gobj);

    if (RMX_FWMA(RMX_FP_PTR, GObj *, fp, SONIC_NSP_TARGET_PTR_OFFSET, srdBsrSonicNSPTarget, sizeof(GObj *)) != NULL)
    {
        rmxSonicNSPLockedMoveInitialC(fighter_gobj);
    }
    else
    {
        rmxSonicNSPMoveInitialC(fighter_gobj);
    }
}
