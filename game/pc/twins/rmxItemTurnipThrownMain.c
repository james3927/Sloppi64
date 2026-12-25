/* SRD twin of pc/callee/rmxItemTurnipThrownMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 76b3e94ed1157fa8621f9c88eb87fead3787118dc5986dd5b4d25427c421ef8d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): Item.Turnip.thrown_main_ (0x80450F58), rmxItemTurnipThrownMain from src/remix/verified/b2_274_item_thrown_main.c.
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
#include "rmx.h"
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
extern void itVisualsUpdateSpin(GObj *item_gobj);
sb32 rmxItemTurnipThrownMain(GObj *item_gobj)
{
#ifdef PORT
    GObj *volatile frame[6];
    ITStruct *ip;
    frame[0] = item_gobj;
#else
    volatile s32 frame[6];
    u8 *ip;
    frame[0] = (s32)item_gobj;
#endif
    itVisualsUpdateSpin((GObj *)frame[0]);
#ifdef PORT
    ip = itGetStruct(frame[0]);
    /* The native turnip overlay starts with throw_timer. */
    *(s32 *)RMX_SX(ip, 0x1CC, item_vars, 0) = *(s32 *)RMX_SX(ip, 0x1CC, item_vars, 0) - 1;
    /* Native f32 arguments for the same two o32 words. */
    itMainApplyGravityClampTVel(ip, 1.7546875476837158F, 100.0F);
#else
    ip = *(u8 **)((u8 *)(GObj *)frame[0] + 0x84);
    RMX_AM(RMX_IT_S32, ip, 0x1CC, attack_coll.attack_pos[1].pos_curr.z) = RMX_AM(RMX_IT_S32, ip, 0x1CC, attack_coll.attack_pos[1].pos_curr.z) - 1;
    ((void (*)(ITStruct *, u32, u32))itMainApplyGravityClampTVel)((ITStruct *)ip, 0x3FE0999A, 0x42C80000);
#endif
    itVisualsUpdateSpin((GObj *)frame[0]);
    return 0;
}
