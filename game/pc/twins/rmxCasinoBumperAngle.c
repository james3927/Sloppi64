/* SRD twin of src/remix/m6/rmxCasinoBumperAngle.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 8b110cd28bd6fcc30cd32badea3b0da67407e0814d585ce8608b18eef7a9d918
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): Hazards.casino_night_side_bumper_knockback (0x8048E1BC, 280 B), entered by j from
// ftMainGetGroundHitObstacle with the fighter in $a0. On Casino Night Zone (stage 159), for a fighter in status 0..36
// or above the parent's $t2 | 0x37, touching a side bumper (fp +0xCC 0x00010001 or 0x00200020) with a knockback
// angle byte (fp +0x11F or +0x133) above 0x16, it gives that angle (-3 or +3 when fp +0x44 == 1) in $t8; otherwise $t8
// is unchanged. It makes no store outside its own frame: the shim replays its words (all three exits) and checks the
// $t8 this returns against the replay's on every call.
#ifdef PORT
#include <sc/scene.h>
#endif
#include <ft/fighter.h>
#include "rmx.h"

#ifdef PORT
extern void *srd_home_rmxBGMSceneData(void);
#else
extern u8 *rmxBGMSceneData;   // *0x800A50E8; +1 is the stage id
#endif

s32 rmxCasinoBumperAngle(FTStruct *fp, u32 t2, s32 t8)
{
    s32 status;
    s32 angle;

    t2 |= 0x37;
#ifdef PORT
    SCBattleState *battle = *(SCBattleState **)srd_home_rmxBGMSceneData();
    if (battle->gkind != 159)
#else
    if (rmxBGMSceneData[1] != 159)
#endif
    {
        return t8;
    }
    status = fp->status_id;
    if ((status >= 37) && !((s32)t2 < status))
    {
        return t8;
    }
    if ((fp->coll_data.mask_prev == 0x1) && (fp->coll_data.mask_curr == 0x1))   // fp +0xCC word 0x00010001
    {
        angle = fp->coll_data.lwall_flags & 0xFF;   // fp +0x11F
        if (!(0x16 < angle))
        {
            return t8;
        }
        return (fp->lr == 1) ? angle - 3 : angle;
    }
    if ((fp->coll_data.mask_prev == 0x20) && (fp->coll_data.mask_curr == 0x20))   // 0x00200020
    {
        angle = fp->coll_data.rwall_flags & 0xFF;   // fp +0x133
        if (!(0x16 < angle))
        {
            return t8;
        }
        return (fp->lr == 1) ? angle + 3 : angle;
    }
    return t8;
}
