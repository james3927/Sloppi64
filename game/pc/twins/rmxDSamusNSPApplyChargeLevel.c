/* SRD twin of src/remix/verified/bulk030_dsamusnsp.c (G-seams, DSamusNSP.apply_charge_level_).
 * source-sha256-lf: 269e4133b3635600eeec414f726c0063a288c4450aa818f82683399e7332fb3c
 * DSamusNSP.apply_charge_level_ (0x80547F3C): wpSamusChargeShotLaunch delegates Dark Samus launches here. */
/* GATE (project, gate IDENTICAL): compiled with IDO 7.1 -O2 -mips2 and injected in place of the Remix 2.0.1 asm;
 * A/B vs the byte-exact Remix with the engine-call argument trace. scn s159-dsamus-roy-nsp, 3000 frames IDENTICAL, strict coverage.
 * Draft: src/remix/bulk-batch1/bulk030_dsamusnsp.c. draft (15 Nov 2026), gates IDENTICAL */
/* project unit bulk030_dsamusnsp (DSamusNSP): rmxDSamusNSPApplyChargeLevel
 * Written from the Remix 2.0.1 ROM bytes and ref/smashremix source. */
#include "../bulk-batch1/bulk_batch1.h"
#include "rmx.h"

RMX_DECL(extern void func_800269C0_275C0(u16 id), extern int srd_unused_fgm_decl); /* 0x800269C0 (func_800269C0_275C0) */
extern u8 charge_level_array[];

#define RMX_IT_F32(ip, off) (*(f32 *)((u8 *)(ip) + (off)))
#define RMX_IT_U16(ip, off) (*(u16 *)((u8 *)(ip) + (off)))

// Address:  0x80547f3c
void rmxDSamusNSPApplyChargeLevel(GObj *item_gobj)
{
    u8 *ip = *(u8 **)(RMX_AT(item_gobj, 0x84, user_data.p));
    u8 *level;
    u8 *volatile saved_ip;
    f32 radius;
    s32 value;

    level = RMX_LVAL(charge_level_array + RMX_IT_S32(ip, 0x2A4) * 0x24,
                     (u8 *)&((const wpSamusChargeShotAttributes *)charge_level_array)[((WPStruct *)ip)->weapon_vars.charge_shot.charge_size]);
    RMX_LVAL(RMX_IT_F32(ip, 0x20), ((WPStruct *)ip)->physics.vel_air.x) =
        RMX_LVAL(RMX_IT_F32(level, 0x04), ((const wpSamusChargeShotAttributes *)level)->vel_x) *
        (f32)RMX_LVAL(RMX_IT_S32(ip, 0x18), ((WPStruct *)ip)->lr);
    RMX_LVAL(RMX_IT_S32(ip, 0x104), ((WPStruct *)ip)->attack_coll.damage) =
        RMX_LVAL(RMX_IT_S32(level, 0x08), ((const wpSamusChargeShotAttributes *)level)->damage);
    /* 0.5F has the exact single-precision representation 0x3F000000. */
    RMX_LVAL(RMX_IT_F32(ip, 0x128), ((WPStruct *)ip)->attack_coll.size) =
        (f32)RMX_LVAL(RMX_IT_S32(level, 0x0C), ((const wpSamusChargeShotAttributes *)level)->attack_size) * 0.5F;
    radius = (f32)RMX_LVAL(RMX_IT_S32(level, 0x10), ((const wpSamusChargeShotAttributes *)level)->coll_size) * 0.5F;
    RMX_LVAL(RMX_IT_F32(ip, 0x70), ((WPStruct *)ip)->coll_data.map_coll.width) = radius;
    RMX_LVAL(RMX_IT_F32(ip, 0x64), ((WPStruct *)ip)->coll_data.map_coll.top) = radius;
    RMX_LVAL(RMX_IT_F32(ip, 0x6C), ((WPStruct *)ip)->coll_data.map_coll.bottom) = -radius;

    /* Keep the pointer on the stack across the call, as in the 0x20-byte frame. */
    saved_ip = ip;
    func_800269C0_275C0(RMX_LVAL(RMX_IT_U16(level, 0x16), (u16)((const wpSamusChargeShotAttributes *)level)->shoot_fgm_id));
    ip = saved_ip;

    level = RMX_LVAL(charge_level_array + RMX_IT_S32(ip, 0x2A4) * 0x24,
                     (u8 *)&((const wpSamusChargeShotAttributes *)charge_level_array)[((WPStruct *)ip)->weapon_vars.charge_shot.charge_size]);
    RMX_LVAL(RMX_IT_U16(ip, 0x146), ((WPStruct *)ip)->attack_coll.fgm_id) =
        (u16)RMX_LVAL(RMX_IT_S32(level, 0x1C), ((const wpSamusChargeShotAttributes *)level)->attack_fgm_id);
    value = RMX_LVAL(RMX_IT_S32(level, 0x20), ((const wpSamusChargeShotAttributes *)level)->priority);
    RMX_LVAL(RMX_IT_S32(ip, 0x2A8), ((WPStruct *)ip)->weapon_vars.charge_shot.owner_gobj) = 0;
    RMX_LVAL(RMX_IT_S32(ip, 0x140), ((WPStruct *)ip)->attack_coll.priority) = value;
}
