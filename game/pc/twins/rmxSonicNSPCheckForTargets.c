/* SRD twin of pc/units/t9-10/rmxSonicNSPCheckForTargets.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0aeccd2452ac9712102dc769f148b912bc65e8c030281528d841e3eb1899187c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SonicNSP.check_for_targets_ (0x8055f6ec) from src/remix/verified/bulk139_sonicnsp_p0.c
#ifndef PORT
#include "rmx_n64.h"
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
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_S_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_S_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define RMX_S_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#ifdef PORT
#include <sc/sctypes.h>
#include <sc/scmanager.h>
#include <sys/objman.h>
extern s32 rmxSonicNSPSuperTest(FTStruct *);
#endif
#include "rmx.h"
static GObj *rmx_check_target(FTStruct *fp, void *joint, GObj *target, u32 *x_diff_bits)
{
    f32 *pos = *(f32 **)(RMX_AT(fp, 0x78, coll_data.p_translate));
    f32 *tpos = (f32 *)(RMX_AT(RMX_NATIVE(DObj *, joint), 0x1C, translate.vec.f.x));
    f32 x_diff = (tpos[0] - pos[0]) * (f32)RMX_AM(RMX_S_S32, fp, 0x44, lr);
    f32 y_diff;
    f32 limit;
    union { f32 f; u32 u; } c;

    c.u = (RMX_CF(0x8055F4D8, s32 (*)(FTStruct *), srdBsrSonicNSPIsSuperSonic)(fp) != 0) ? 0x45BB0000 : 0x450A0000;
    limit = c.f;
    if (!(x_diff <= limit)) {
        return NULL;
    }
    if (!(0.0F <= x_diff)) {
        return NULL;
    }
    if (RMX_FWMA(RMX_FP_PTR, GObj *, fp, 0xB18, srdBsrSonicNSPTarget, sizeof(GObj *)) != NULL) {
        if (!(x_diff <= RMX_FWM(RMX_S_F32, f32, fp, 0xB1C))) {
            return NULL;
        }
    }
    y_diff = tpos[1] - pos[1];
    if (y_diff < 0.0F) {
        y_diff = -y_diff;
    }
    c.u = (RMX_CF(0x8055F4D8, s32 (*)(FTStruct *), srdBsrSonicNSPIsSuperSonic)(fp) != 0) ? 0x457A0000 : 0x447A0000;
    limit = c.f + 0.5F * x_diff;
    if (!(y_diff <= limit)) {
        return NULL;
    }
    c.f = x_diff;
    *x_diff_bits = c.u;
    return target;
}
void rmxSonicNSPCheckForTargets(GObj *gobj)
{
    GObj *obj = *(GObj **)RMX_DX(0x800466FC, &gGCCommonLinks[nGCCommonLinkIDFighter]);
    FTStruct *fp = ftGetStruct(gobj);
    u32 bits;
    GObj *found;
    volatile s32 pad[8];

    (void)pad[0];
    while (obj != NULL) {
        if (obj != gobj) {
            u8 *match = *(u8 **)RMX_DX(0x800A50E8, &gSCManagerBattleState);
            s32 ok = 1;

            if ((RMX_BYTE_VAL(SCBattleState, match, 2, is_team_battle) != 0) && (RMX_BYTE_VAL(SCBattleState, match, 9, is_team_attack) == 0)) {
                if (RMX_AM(RMX_S_U8, RMX_NATIVE(FTStruct *, *(u8 **)(RMX_AT(obj, 0x84, user_data.p))), 0x0C, team) == RMX_AM(RMX_S_U8, fp, 0x0C, team)) {
                    ok = 0;
                }
            }
            if (ok && (RMX_NATIVE(u32, RMX_AM(RMX_S_S32, RMX_NATIVE(FTStruct *, *(u8 **)(RMX_AT(obj, 0x84, user_data.p))), 0x24, status_id)) >= 7)) {
                found = rmx_check_target(fp, *(void **)(RMX_AT(obj, 0x74, obj)), obj, &bits);
                if (found != NULL) {
                    RMX_FWMA(RMX_FP_PTR, GObj *, fp, 0xB18, srdBsrSonicNSPTarget, sizeof(GObj *)) = found;
                    RMX_FWM(RMX_FP_U32, u32, fp, 0xB1C) = bits;
                }
            }
        }
        obj = *(GObj **)(RMX_AT(obj, 4, link_next));
    }
    if (RMX_FWMA(RMX_FP_PTR, GObj *, fp, 0xB18, srdBsrSonicNSPTarget, sizeof(GObj *)) == NULL) {
        obj = *(GObj **)RMX_DX(0x80046700, &gGCCommonLinks[nGCCommonLinkIDItem]);
        while (obj != NULL) {
            if ((RMX_AM(RMX_S_S32, RMX_NATIVE(ITStruct *, *(u8 **)(RMX_AT(obj, 0x84, user_data.p))), 0x248, damage_coll.hitstatus) & 1) != 0) {
                found = rmx_check_target(fp, *(void **)(RMX_AT(obj, 0x74, obj)), obj, &bits);
                if (found != NULL) {
                    RMX_FWMA(RMX_FP_PTR, GObj *, fp, 0xB18, srdBsrSonicNSPTarget, sizeof(GObj *)) = found;
                    RMX_FWM(RMX_FP_U32, u32, fp, 0xB1C) = bits;
                }
            }
            obj = *(GObj **)(RMX_AT(obj, 4, link_next));
        }
    }
}
