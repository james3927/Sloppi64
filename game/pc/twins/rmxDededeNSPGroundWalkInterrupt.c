/* SRD twin of src/remix/callee/rmxDededeNSPGroundWalkInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: d5c41fcc144b52efb82667086f0f85fded86b0a4fa14ec431d234e5b7b944652
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeNSP.ground_walk_interrupt_ (0x8056D5B4), rmxDededeNSPGroundWalkInterrupt from src/remix/verified/bulk036_dededensp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxDededeNSPCheckForSpit from src/remix/verified/bulk035_dededensp_p2.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxDededeNSPCheckForSpit srd_pull_rmxDededeNSPGroundWalkInterrupt_rmxDededeNSPCheckForSpit
#define rmxDededeNSPGroundWalkToIdleTransitionCheck srd_pull_rmxDededeNSPGroundWalkInterrupt_rmxDededeNSPGroundWalkToIdleTransitionCheck
#define rmxDededeNSPGroundWalkToIdleInitial srd_pull_rmxDededeNSPGroundWalkInterrupt_rmxDededeNSPGroundWalkToIdleInitial
#define rmxDededeNSPGroundSpitTransition srd_pull_rmxDededeNSPGroundWalkInterrupt_rmxDededeNSPGroundSpitTransition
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
#ifdef PORT
/* Use the native float interface for the starting frame. */
extern void DededeNSP_ground_walk_initial_2_(GObj *gobj, f32 start_frame); RMX_XL(DededeNSP_ground_walk_initial_2_, ftRemixDededeNSPGroundWalkInitial)
static void rmxDededeNSPGroundWalkInitial2(GObj *gobj, f32 start_frame)
{
    DededeNSP_ground_walk_initial_2_(gobj, start_frame);
}
#else
extern void rmxDededeNSPGroundWalkInitial2(GObj *gobj, f32 start_frame);
#endif
s32 rmxDededeNSPCheckForSpit(GObj *gobj, void (*spit)(GObj *));
extern s32 rmxDededeNSPGroundWalkToIdleTransitionCheck(GObj *volatile gobj);
extern void rmxDededeNSPGroundWalkToIdleInitial(GObj *volatile gobj);
extern void rmxDededeNSPGroundSpitTransition(GObj *volatile gobj);
void rmxDededeNSPGroundWalkInterrupt(GObj *gobj)
{
    /* Keep the fighter pointer on the stack and gobj in s0: frame 0x30. */
    volatile struct
    {
        s32 unused[3];
        FTStruct *fp;
    } saved;
    FTStruct *fp;
    s32 stick_x;
    s32 walk_action;

    saved.fp = RMX_AM(RMX_FP_PTR, gobj, 0x0084, user_data.p);
    if (rmxDededeNSPCheckForSpit(gobj, rmxDededeNSPGroundSpitTransition) != 0)
    {
        return;
    }
    if (rmxDededeNSPGroundWalkToIdleTransitionCheck(gobj) != 0)
    {
        return;
    }

    fp = saved.fp;
    stick_x = *(s8 *)(RMX_AT(fp, 0x01C2, input.pl.stick_range.x));
    if (stick_x < 0)
    {
        stick_x = -stick_x;
    }
    /* The sll/sra pair sign-extends the low byte, including abs(-128). */
    walk_action = ftCommonWalkGetWalkStatus((s8)stick_x);
    fp = saved.fp;
    if (RMX_AM(RMX_FP_S32, fp, 0x0008, fkind) == 0x40)
    {
        walk_action += 0xF4;
    }
    else
    {
        walk_action += 0x171;
    }
    if (walk_action == RMX_AM(RMX_FP_S32, fp, 0x0024, status_id))
    {
        return;
    }

    /* Load the frame word directly. IDO still emits the original lw into a1. */
    rmxDededeNSPGroundWalkInitial2(gobj, gobj->anim_frame);
}
s32 rmxDededeNSPGroundWalkToIdleTransitionCheck(GObj *volatile gobj)
{
    /* Keep gobj in its argument home slot, retaining the 0x18 frame. */
    if (ftCommonWaitCheckInputSuccess(gobj) == 0)
    {
        return 0;
    }
    rmxDededeNSPGroundWalkToIdleInitial(gobj);
    return 1;
}
void rmxDededeNSPGroundWalkToIdleInitial(GObj *volatile gobj)
{
    FTStruct *fp = RMX_AM(RMX_FP_PTR, gobj, 0x0084, user_data.p);
    s32 action;

    if (RMX_AM(RMX_FP_S32, fp, 0x014C, ga) == 1)
    {
        mpCommonSetFighterGround(fp);
    }
    fp = RMX_AM(RMX_FP_PTR, gobj, 0x0084, user_data.p);
    if (RMX_AM(RMX_FP_S32, fp, 0x0008, fkind) == 0x40)
    {
        action = 0xEC;
    }
    else
    {
        action = 0x170;
    }
    /* Exact float bits: zero and 0x3F800000; fifth argument at 0x10(sp). */
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0);
}
void rmxDededeNSPGroundSpitTransition(GObj *volatile gobj)
{
    /* Stack-backed fp survives the status call in the original 0x28 frame. */
    FTStruct *volatile fp = RMX_AM(RMX_FP_PTR, gobj, 0x0084, user_data.p);
    s32 action;

    if (RMX_AM(RMX_FP_S32, fp, 0x0008, fkind) == 0x40)
    {
        action = 0xED;
    }
    else
    {
        action = 0x171;
    }
    ftMainSetStatus(gobj, action, 0.0F, 1.0F, 0xA4);
    ftParamSetCaptureImmuneMask(fp, 0x3F);
    ftMainPlayAnimEventsAll(gobj);
}

// ---- pulled in: rmxDededeNSPCheckForSpit from src/remix/verified/bulk035_dededensp_p2.c
s32 rmxDededeNSPCheckForSpit(GObj *gobj, void (*spit)(GObj *))
{
    FTStruct *fp = ftGetStruct(gobj);
    u32 pressed = *(u16 *)(RMX_AT(fp, 0x01BE, input.pl.button_tap));
    GObj *held;

    if (((pressed & *(u16 *)(RMX_AT(fp, 0x01B4, input.button_mask_a))) == 0) && ((pressed & *(u16 *)(RMX_AT(fp, 0x01B6, input.button_mask_b))) == 0)) {
        return 0;
    }
    held = *(GObj **)(RMX_AT(fp, 0x0840, catch_gobj));
    if (held != NULL) {
        RMX_CF(0x80161CA0, void (*)(GObj *, GObj *, s32), ftKirbySpecialNApplyCaptureDamage)(gobj, held, 16);
    }
    spit(gobj);
    return 1;
}
