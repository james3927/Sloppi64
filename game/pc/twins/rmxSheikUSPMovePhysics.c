/* SRD twin of src/remix/callee/rmxSheikUSPMovePhysics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 390ed058aa71040a67b5236121db526cae3a855ff90419a8851c74ce99972d23
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikUSP.move_physics_ (0x805653C0), rmxSheikUSPMovePhysics from src/remix/verified/bulk126_sheikusp_p1.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
// Pulled in (BSR has no void(GObj *) port to call; renamed per twin on PC): rmxSheikUSPApplyMovement from src/remix/verified/bulk127_sheikusp_p2.c.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxSheikUSPApplyMovement srd_pull_rmxSheikUSPMovePhysics_rmxSheikUSPApplyMovement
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxSheikUSPApplyMovement(FTStruct *fp);
void rmxSheikUSPMovePhysics(GObj *gobj)
{
    rmxSheikUSPApplyMovement(ftGetStruct(gobj));
}

// ---- pulled in: rmxSheikUSPApplyMovement from src/remix/verified/bulk127_sheikusp_p2.c
#define RMX_S_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define RMX_S_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
void rmxSheikUSPApplyMovement(FTStruct *fp)
{
    f32 x;
    f32 y;
    f32 angle;

    if (RMX_FWMA(RMX_S_S32, s32, fp, 0x0B18, srdBsrSheikUSPMoveTics, 4) < 6)
    {
        angle = RMX_FWMA(RMX_S_F32, f32, fp, 0x0B20, srdBsrSheikUSPMoveAngle, 4);
        x = 280.0F * ((f32 (*)(f32))RMX_VS(0x80035CD0, __cosf))(angle);
        y = 280.0F * ((f32 (*)(f32))RMX_VS(0x800303F0, __sinf))(angle);
        if (RMX_AM(RMX_S_S32, fp, 0x014C, ga) == 0)
        {
            RMX_AM(RMX_S_F32, fp, 0x0060, physics.vel_ground.x) = x;
            RMX_AM(RMX_S_F32, fp, 0x0048, physics.vel_air.x) = x * (f32)RMX_AM(RMX_S_S32, fp, 0x0044, lr);
        }
        else
        {
            RMX_AM(RMX_S_F32, fp, 0x0048, physics.vel_air.x) = x * (f32)RMX_AM(RMX_S_S32, fp, 0x0044, lr);
            RMX_AM(RMX_S_F32, fp, 0x004C, physics.vel_air.y) = y;
        }
    }
}
