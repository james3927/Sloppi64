/* SRD twin of src/remix/verified/w3_8057d4a8_dragonkingusp_throw_setup.c (DragonKingUSP.throw_setup_)
 * source-sha256-lf: 6f0597532a857b09404ad0429b6086b055af6752d04e0513bcfc19e3268bcdda */
#include <ft/fighter.h>
#include <ft/ftmain.h>
#include <ft/ftparam.h>
#include <ft/ftphysics.h>
#include <mp/mpcommon.h>
#include "rmx.h"

#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))

void rmxDragonKingUSPThrowSetup(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftParamSetCaptureImmuneMask(fp, 0x3F);
    RMX_AM(RMX_FP_PTR, fp, 0x840, catch_gobj) = RMX_AM(RMX_FP_PTR, fp, 0x830, search_gobj);
}
