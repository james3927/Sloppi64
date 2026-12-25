/* SRD twin of pc/callee/rmxCrashNSPJumpFromGround.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c6f15fa0f37089519fef1b233a240382d168c079b4a3d9fa2405230ef6821553
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): CrashNSP.ground_to_air_jump_ (0x805801C0), rmxCrashNSPJumpFromGround from src/remix/verified/rc_805801c0_crashnsp_ground_to_air_jump.c.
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
extern void rmxCrashNSPSwitchToAir(GObj *fighter_gobj);

/* GroundMain has its own local rmxCrashNSPGroundToAirJump adapter.
 * Give the typed entry a separate name so both twins can be selected. */
void rmxCrashNSPJumpFromGround(GObj *fighter_gobj)
{
    FTStruct *fp;
    f32 jump_speed = 72.0F;

    rmxCrashNSPSwitchToAir(fighter_gobj);
    fp = ftGetStruct(fighter_gobj);
    /* The second O32 comparison uses 0x42900000, so J Kirby keeps 72. */
    if (fp->fkind == nFTKindKirby)
    {
        jump_speed = 64.0F;
    }
    fp->physics.vel_air.y = jump_speed;
    efManagerDustHeavyDoubleMakeEffect(fp->coll_data.p_translate, 1, 1.0F);
}
#else
// Address:  0x805801C0
void rmxCrashNSPGroundToAirJump(void *arg0) {
    void *fp;
    s32 char_id;
    s32 jump_speed;
    volatile s32 jkirby;
    volatile u32 make_fx_addr;

    ((void (*)(void *))0x8058015C)(arg0);
    make_fx_addr = 0x800FF3F4U;
    fp = *(void **)((u8 *)arg0 + 0x84);
    jump_speed = 0x42900000;
    char_id = *(s32 *)(RMX_AT(fp, 0x8, fkind));
    jkirby = 0x30;
    (void)jkirby;
    if ((char_id == 8) || (char_id == 0x42900000)) {
        jump_speed = 0x42800000;
    }
    *(s32 *)(RMX_AT(fp, 0x4C, physics.vel_air.y)) = jump_speed;
    ((void (*)(void *, s32, u32))make_fx_addr)(*(void **)(RMX_AT(fp, 0x78, coll_data.p_translate)), 1, 0x3F800000U);
}
#endif
