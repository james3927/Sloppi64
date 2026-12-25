/* SRD twin of src/remix/callee/rmxBowserNSPMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e59f263a8690fcd68b80d52c73da2d69bf9ec797b807da84f01105f070e34aea
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BowserNSP.main_ (0x8054DAA0), rmxBowserNSPMain from src/remix/verified/bulk202_bowsernsp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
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
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
#define RMX_FP_U16(fp, off) (*(u16 *)((u8 *)(fp) + (off)))
static s32 rmxBowserNSPGetAmmo(FTStruct *fp)
{
    s32 kind = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);

    if (kind == 0x35)
    {
        return RMX_FWM(RMX_FP_S32, s32, fp, 0x0B30);
    }
    if (kind == 0x34)
    {
        return RMX_FWM(RMX_FP_U16, u16, fp, 0x0ADE);
    }
    return RMX_FWM(RMX_FP_U16, u16, fp, 0x0AE2);
}
void rmxBowserNSPMain(GObj *gobj)
{
    FTStruct *fp;
    s32 temp_v0;
    s32 limit;
    s32 kind;
    s32 joint;
    Vec3f pos;

    ((void (*)(GObj *))RMX_VS(0x8054E314, ftRemixBowserNSPIdleTransition))(gobj);
    fp = ftGetStruct(gobj);

    if ((RMX_AM(RMX_FP_U16, fp, 0x1BC, input.pl.button_hold) & RMX_AM(RMX_FP_U16, fp, 0x1B6, input.button_mask_b)) == 0)
    {
        RMX_FWM(RMX_FP_S32, s32, fp, 0x0B28) = 1;
    }

    temp_v0 = RMX_FWM(RMX_FP_S32, s32, fp, 0x0B2C);
    if (temp_v0 < 20)
    {
        temp_v0 = temp_v0 + 1;
        RMX_FWM(RMX_FP_S32, s32, fp, 0x0B2C) = temp_v0;
    }

    if (temp_v0 < 20)
    {
        if ((RMX_AM(RMX_FP_U16, fp, 0x1BE, input.pl.button_tap) & RMX_AM(RMX_FP_U16, fp, 0x1B6, input.button_mask_b)) != 0)
        {
            RMX_FWM(RMX_FP_S32, s32, fp, 0x0B2C) = 0;
        }
    }

    if (RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) != 0)
    {
        /* Remix quirk, replicated on purpose (BowserSpecial.asm:177): the asm reads `lw t7, 0x0B24(sp)`, a stack word
         * 0xB24 above main_'s own 0x80-byte frame, where 0x0B24(s0) (the fighter field) was almost certainly meant.
         * Behaviour-identical C must read the same word: main_'s sp = entry sp - 0x80, so the word is at entry sp + 0xAA4.
         * &gobj is the caller's a0 home slot, entry sp + 0 under o32 (the asm stores a0 there too, at 0x80(sp)). */
        limit = (RMX_BOWSER_STEP(gobj, fp) == 0) ? 2 : 1;

        RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) = RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) - 1;
        if (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) == 0)
        {
            RMX_FWM(RMX_FP_S32, s32, fp, 0x0B20) = 12;

            kind = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);

            if (rmxBowserNSPGetAmmo(fp) == 0)
            {
                pos.x = 0.0F;
                pos.y = 0.0F;
                pos.z = 0.0F;

                joint = RMX_AM(RMX_FP_S32, ((FTAttributes *)RMX_AM(RMX_FP_PTR, fp, 0x9C8, attr)), 0x33C, joint_itemlight_id);

                if (kind == 0x35)
                {
                    pos.x = -30.0F;
                    pos.y = 424.0F;
                    pos.z = 260.0F;
                }
                else if (kind == 8 || kind == 0x30)
                {
                    pos.x = -300.0F;
                    pos.y = -97.5F;
                    pos.z = 0.0F;
                    joint = 0x10;
                }
                else
                {
                    pos.x = 81.0F;
                    pos.y = 304.0F;
                    pos.z = 260.0F;
                }

                ftParamMakeEffect(gobj, 0x0B, joint, &pos, NULL, -RMX_AM(RMX_FP_S32, fp, 0x44, lr), 1, 0);
                func_800269C0_275C0(0x30);
            }
            else
            {
                pos.x = 0.0F;
                pos.y = 0.0F;
                pos.z = -180.0F;
                ftParamMakeEffect(gobj, 0x0B, 0, &pos, NULL, RMX_AM(RMX_FP_S32, fp, 0x44, lr), 0, 0);
                func_800269C0_275C0(0x1A);
            }
        }

        RMX_FWM(RMX_FP_S32, s32, fp, 0x0B1C) = RMX_FWM(RMX_FP_S32, s32, fp, 0x0B1C) - 1;
        if (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B1C) == 0)
        {
            RMX_FWM(RMX_FP_S32, s32, fp, 0x0B1C) = 8;
#ifdef PORT
            ftRemixBowserNSPPart2(gobj, limit);
#else
            ((void (*)(FTStruct *, s32))RMX_VS(0x8054DE18, ftRemixBowserNSPPart2))(fp, limit);
#endif
        }

        if (RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) == 1)
        {
            if (rmxBowserNSPGetAmmo(fp) >= limit)
            {
                pos.x = 0.0F;
                pos.y = 0.0F;
                pos.z = -180.0F;
                ftParamMakeEffect(gobj, 0x13, 0, &pos, NULL, RMX_AM(RMX_FP_S32, fp, 0x44, lr), 0, 0);
            }

            RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 2;
            gcSetAnimSpeed(gobj, 0.0F);
        }
    }

    if (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B24) >= 5)
    {
        if (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B28) != 0)
        {
            if (RMX_FWM(RMX_FP_S32, s32, fp, 0x0B2C) >= 20)
            {
                RMX_AM(RMX_FP_S32, fp, 0x017C, motion_vars.flags.flag0) = 0;
                gcSetAnimSpeed(gobj, 1.0F);
            }
        }
    }
}
