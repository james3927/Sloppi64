/* SRD twin of src/remix/hook-parents/ftMainProcPhysicsMap.c (written by make_twin.py).
 * source-sha256-lf: f65145cf4a7f1c0deb93b71ebd1c7021e332ece056bfb7068e1360c6ea23d283
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMainProcPhysicsMap -> BSR's ftMainProcPhysicsMap through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMainProcPhysicsMap (vanilla 0x800E2048, ovl2, ROM 0x05D848, 1,468 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftmain.c, with every Remix 2.0.1 patch inside it folded in
// (12 sites; the ROM diff against the base ROM shows exactly these words):
//
//   0x800E2068  Size.adjust_top_joint_and_ecb_          (Size.asm:241, jal)  per-port size: top joint scale, map ECB, ledge box
//   0x800E2088  Item.Stopwatch.physics_map.hitlag_check_1 (Stopwatch.asm:959) Stopwatch 'freeze' frame counts as hitlag
//   0x800E213C  Sandbag.preserve_sandbag_momentum_      (Sandbag.asm:252, jal) Sandbag keeps its knockback x velocity
//   0x800E21DC  Surface.get_friction_ (inline)          (Surface.asm:209)    friction table -> Surface.friction_table
//   0x800E22F0  HRC.turn_off_blastzones_                (HRC.asm:642)        no blast-zone check in Home-Run Contest
//   0x800E234C  BlastZone.skip_bottom_blast_sfx         (BlastZone.asm:91)   no altitude warning when top/bottom warp is on
//   0x800E23D0  Rage.gen_gfx                            (Rage.asm:227)       rage smoke at 100/125/150 %
//   0x800E23D8  Surface.fighter_apply_conveyor_surface  (Surface.asm:394)    conveyor floors push vel_push.x
//   0x800E23E0  Bowser.bowser_nsp_recharge              (Bowser.asm:503)     fire-breath ammo recharge (Bowser, Kirby with Bowser power)
//   0x800E23E8  JigglypuffKirbyShared.kirby_cpu_inhale_4 (jigglypuffkirbyshared.asm:618) map star effect for JKirby, Dedede too
//   0x800E240C  Item.Stopwatch.physics_map.hitlag_check_2 (Stopwatch.asm:965)
//   0x800E2420  Item.Stopwatch.physics_map.hitlag_check_3 (Stopwatch.asm:971)
//
// Live-in registers: none. Every register the fragments read is set by the parent at that point (s1 = fp, s0 =
// &fp->physics.vel_damage_air at the Sandbag site, t8/t9 at hitlag_check_1, t9 = mask_curr at Rage.gen_gfx, t0/at in
// the delay slots of the 0x800E23D8..E8 chain, sp+0x70 = fighter_gobj).
//
// Reverse live-in (Remix hooks in functions this parent calls, reading this parent's registers). No shim: the C is
// written so IDO gives the callees what the asm parent gives them, and that was read in the objdump of the blob:
//  - s1 = fp for the whole body (lw s1, 0x84(a0) at entry, never rewritten), as in vanilla. Readers:
//    ftCommonDeadCheckInterruptCommon's BlastZone.loop_screen_* / GBowser fragments, and NessShared.pkfire_ground_speed_2_
//    / pkfire_air_speed_2_ inside ftNessSpecialNProcAccessory and ftKirbyCopyNessSpecialNProcAccessory (proc_accessory).
//  - a2 = &fp->coll_data.pos_prev at the ftCommonDeadCheckInterruptCommon call. The asm leaves it there from
//    syVectorDiff3D's third argument; the C passes it as an explicit third argument (a1 is dead in the callee).
//  - s0 at every callback is what vanilla has there (&vel_damage_air, &vel_speed or the caller's): mask_curr is
//    volatile so it lives in the frame, not in s0, across the Rage call.
//  - frame 0x70, the same sp for every callee as vanilla: PikaShared.get_thunder_playerstruct1_ (in
//    wpManagerMakeWeapon) copies 0xDC(its sp) into wp+0x7C, which for a Thunder Jolt spawned from proc_accessory is
//    0x0C of this frame. Recheck s1, a2, s0 and the frame in objdump after any edit here.
//  - the Remix checks that run every frame are leaf code without a frame (Size, Rage test, conveyor, Bowser), so the
//    stack below this frame is written as in the asm except on a frame where the rage effect is made.
#include <ft/fighter.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include "rmx.h"

extern s32 dSYAudioCurrentTic;                  // Global.frame_counter (0x8003CB30)

// Remix data (bound by the manifest's data_syms)
extern f32 rmxSizeMultiplierTable[];            // Size.multiplier_table, per port
extern f32 rmxSizeBaseMultiplierTable[];        // Size.base_multiplier_table, per port
extern u32 rmxStopwatchFunctionAbbr;            // Item.Stopwatch.function_abbr: 1 on a Stopwatch 'freeze' frame
extern f32 RMX_XN(rmxSurfaceFrictionTable)[];           // Surface.friction_table (extended dMPCollisionMaterialFrictions)
extern u32 rmxSurfaceConveyorSpeed[];           // Surface.conveyor_speed: 4 float words
extern u32 rmxSinglePlayerModeFlag;             // SinglePlayerModes.singleplayer_mode_flag
extern u32 rmxToggleEntryBlastzoneWarp[];       // Toggles.entry_blastzone_warp; [1] = current value
extern u32 rmxToggleEntryRage[];                // Toggles.entry_rage; [1] = current value
extern s32 RMX_XN(rmxToggleEntryHazardMode)[];          // Toggles.entry_hazard_mode; [1] = current value

#define RMX_FTKIND_JKIRBY    0x30
#define RMX_FTKIND_BOWSER    0x34
#define RMX_FTKIND_SANDBAG   0x3C
#define RMX_FTKIND_DEDEDE    0x40
#define RMX_SP_MODE_HRC      6
#define RMX_GKIND_RTTF       0xBD
#define RMX_SCENE_REMIX_1P   0xBE

// Item.Stopwatch.physics_map: the asm loads function_abbr, and only if it is 0 loads hitlag_tics, then tests the result
#define RMX_IN_HITLAG(fp) ((rmxStopwatchFunctionAbbr != 0) || ((fp)->hitlag_tics != 0))

#define RMX_U16(fp, off) (*(u16*)((u8*)(fp) + (off)))
#define RMX_S32(fp, off) (*(s32*)((u8*)(fp) + (off)))

// ftCommonDeadCheckInterruptCommon with a2 = &fp->coll_data.pos_prev (see the header); the status callbacks are
// plain calls (s1 = fp by allocation)
#define rmxHPPhysCallWithA2(gobj, a2, func) (((void (*)(GObj*, void*, void*))(func))((gobj), NULL, (a2)))
#define rmxHPPhysProc(gobj, fp, func) ((func)((gobj)))

// Size.adjust_top_joint_and_ecb_ (0x80505134)
static void rmxHPPhysSizeAdjust(FTStruct *fp)
{
    f32 mul = rmxSizeMultiplierTable[fp->player];
    f32 body = rmxSizeBaseMultiplierTable[fp->player] * mul;
    DObj *topn = fp->joints[nFTPartsJointTopN];
    FTAttributes *attr;

    topn->scale.vec.f.x = body;
    topn->scale.vec.f.y = body;
    topn->scale.vec.f.z = body;

    attr = fp->attr;

    fp->coll_data.map_coll.top = attr->map_coll.top * mul;
    fp->coll_data.map_coll.center = attr->map_coll.center * mul;
    fp->coll_data.map_coll.bottom = attr->map_coll.bottom * mul;
    fp->coll_data.map_coll.width = attr->map_coll.width * mul;
    fp->coll_data.cliffcatch_coll.x = attr->cliffcatch_coll.x * mul;
    fp->coll_data.cliffcatch_coll.y = attr->cliffcatch_coll.y * mul;
}

// Rage.gen_gfx (0x80513A04): runs between the mask_stat and mask_unk stores, as in the asm. The test is a leaf
// (the asm tests without touching the stack); only the effect call has a frame.
static sb32 rmxHPPhysRageCheck(FTStruct *fp)
{
    s32 damage;
    s32 mod;

    if (rmxToggleEntryRage[1] == 0)
    {
        return FALSE;
    }
    damage = fp->percent_damage;

    if (damage < 100)
    {
        return FALSE;
    }
    mod = 0x3F;

    if (damage >= 125)
    {
        mod = 0x1F;

        if (damage >= 150)
        {
            mod = 0xF;
        }
    }
    if (RMX_PHYS_TIC() & mod)
    {
        return FALSE;
    }
    return TRUE;
}

static void rmxHPPhysRageGfx(FTStruct *fp)
{
    // asm: a0 = fp->fighter_gobj, lr read back through a0->user_data
    ftParamMakeEffect(fp->fighter_gobj, 7, 0, NULL, NULL, ftGetStruct(fp->fighter_gobj)->lr, FALSE, FALSE);
}

// Surface.fighter_apply_conveyor_surface (0x804EA6A4), before proc_map
static void rmxHPPhysConveyor(FTStruct *fp)
{
    s32 clip;
    u32 speed;

    if (fp->ga != nMPKineticsGround)
    {
        return;
    }
    clip = RMX_PHYS_MATERIAL(fp);   // lb 0xF7(s1)

    if (clip == 0)
    {
        return;
    }
    if (clip == 0x1F)
    {
        speed = rmxSurfaceConveyorSpeed[0];
    }
    else if (clip == 0x20)
    {
        speed = rmxSurfaceConveyorSpeed[1];
    }
    else if (clip == 0x21)
    {
        speed = rmxSurfaceConveyorSpeed[2];
    }
    else if (clip == 0x22)
    {
        speed = rmxSurfaceConveyorSpeed[3];
    }
    else return;

    // asm: lb of the stage id (sign-extended) compared with 0xBD, so this test is never true; kept as written
    if ((s32)RMX_PHYS_STAGE() != RMX_GKIND_RTTF)
    {
        if (gSCManagerSceneData.scene_curr != RMX_SCENE_REMIX_1P)
        {
            if (RMX_PHYS_HAZARD() > 1)
            {
                return;                             // hazard movement off
            }
        }
    }
    *(u32*)&fp->coll_data.vel_push.x = speed;
}

// Bowser.bowser_nsp_recharge (0x80550090), after proc_map
static void rmxHPPhysBowserRecharge(FTStruct *fp)
{
    s32 fkind = fp->fkind;
    s32 t;

    if ((fkind == nFTKindKirby) || (fkind == RMX_FTKIND_JKIRBY))
    {
        if (RMX_FWM(RMX_S32, s32, fp, 0xADC) != RMX_FTKIND_BOWSER)  // Kirby's copied power
        {
            return;
        }
        t = RMX_FWM(RMX_U16, u16, fp, 0xAE0) + 1;
        RMX_FWM(RMX_U16, u16, fp, 0xAE0) = t;

        if (t != 30)
        {
            return;
        }
        RMX_FWM(RMX_U16, u16, fp, 0xAE0) = 0;

        if ((fp->status_id == 0x13E) || (fp->status_id == 0x13F))
        {
            return;
        }
        t = RMX_FWM(RMX_U16, u16, fp, 0xAE2);

        if (t != 20)
        {
            RMX_FWM(RMX_U16, u16, fp, 0xAE2) = t + 2;
        }
    }
    else if (fkind == RMX_FTKIND_BOWSER)
    {
        t = RMX_FWM(RMX_U16, u16, fp, 0xADC) + 1;
        RMX_FWM(RMX_U16, u16, fp, 0xADC) = t;

        if (t != 30)
        {
            return;
        }
        RMX_FWM(RMX_U16, u16, fp, 0xADC) = 0;

        if ((fp->status_id == 0xE4) || (fp->status_id == 0xE7))
        {
            return;
        }
        t = RMX_FWM(RMX_U16, u16, fp, 0xADE);

        if (t != 20)
        {
            RMX_FWM(RMX_U16, u16, fp, 0xADE) = t + 2;
        }
    }
}

void rmxHP_ftMainProcPhysicsMap(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f *topn_translate;
    Vec3f *coll_translate;
    Vec3f *floor_angle;
    Vec3f *vel_damage_air;
    f32 size_mul;
    f32 damage_angle;
    Vec2f vel_damage_new;
    s32 i;

    rmxHPPhysSizeAdjust(fp);                        // Size.adjust_top_joint_and_ecb_

    topn_translate = &fp->joints[nFTPartsJointTopN]->translate.vec.f;
    coll_translate = &fp->coll_data.pos_prev;
    floor_angle = &fp->coll_data.floor_angle;

    *coll_translate = *topn_translate;

    if (!RMX_PHYS_LAG(fp))                         // Item.Stopwatch.physics_map.hitlag_check_1
    {
        if (fp->cliffcatch_wait != 0)
        {
            fp->cliffcatch_wait--;
        }
        if (fp->proc_physics != NULL)
        {
            rmxHPPhysProc(fighter_gobj, fp, fp->proc_physics);
        }
        vel_damage_air = &fp->physics.vel_damage_air;

        if ((vel_damage_air->x != 0.0F) || (vel_damage_air->y != 0.0F))
        {
            if (fp->ga == nMPKineticsAir)
            {
                f32 x;

                damage_angle = syUtilsArcTan2(vel_damage_air->y, vel_damage_air->x);

                vel_damage_new.y = vel_damage_air->x;
                vel_damage_new.x = vel_damage_air->y;

                x = vel_damage_air->x - (1.7F * __cosf(damage_angle));

                if (fp->fkind != RMX_FTKIND_SANDBAG)    // Sandbag.preserve_sandbag_momentum_
                {
                    vel_damage_air->x = x;
                }
                vel_damage_air->y -= (1.7F * __sinf(damage_angle));

                if (((vel_damage_air->x * vel_damage_new.y) < 0.0F) || ((vel_damage_air->y * vel_damage_new.x) < 0.0F))
                {
                    vel_damage_air->x = vel_damage_air->y = 0.0F;
                }
                fp->physics.vel_damage_ground = 0.0F;
            }
            else
            {
                if (fp->physics.vel_damage_ground == 0.0F)
                {
                    fp->physics.vel_damage_ground = fp->physics.vel_damage_air.x;
                }
                // Surface.get_friction_: the table is Surface.friction_table (same index)
                ftMainUpdateVelDamageGround(fp, RMX_PHYS_FRICTION(fp) * fp->attr->traction * 0.25F);

                vel_damage_air->x = (floor_angle->y * fp->physics.vel_damage_ground);
                vel_damage_air->y = (-floor_angle->x * fp->physics.vel_damage_ground);
            }
        }
        syVectorAdd3D(topn_translate, &fp->physics.vel_air);

        topn_translate->x += vel_damage_air->x;
        topn_translate->y += vel_damage_air->y;
    }
    if (fp->proc_lagupdate != NULL)
    {
        rmxHPPhysProc(fighter_gobj, fp, fp->proc_lagupdate);
    }
    syVectorDiff3D(&fp->coll_data.pos_diff, topn_translate, coll_translate);

    if ((fp->ga == nMPKineticsGround) && (fp->coll_data.floor_line_id != -1) && (fp->coll_data.floor_line_id != -2) && (mpCollisionCheckExistLineID(fp->coll_data.floor_line_id) != FALSE))
    {
        mpCollisionGetSpeedLineID(fp->coll_data.floor_line_id, &fp->coll_data.vel_speed);
        syVectorAdd3D(topn_translate, &fp->coll_data.vel_speed);
    }
    else fp->coll_data.vel_speed.x = fp->coll_data.vel_speed.y = fp->coll_data.vel_speed.z = 0.0F;

    // HRC.turn_off_blastzones_; the callee's Remix fragments read s1 = fp and a2 = &pos_prev (see the header)
    if (rmxSinglePlayerModeFlag != RMX_SP_MODE_HRC)
    {
        RMX_PHYS_DEAD(fighter_gobj, coll_translate);
    }
    if ((fp->coll_data.pos_prev.y >= gMPCollisionGroundData->alt_warning) && (topn_translate->y < gMPCollisionGroundData->alt_warning) && (fp->fkind != nFTKindBoss))
    {
        if (!(rmxToggleEntryBlastzoneWarp[1] & 2))  // BlastZone.skip_bottom_blast_sfx
        {
            func_800269C0_275C0(nSYAudioFGMAltitudeWarn);
        }
    }
    if (fp->public_knockback != 0)
    {
        if ((fp->joints[nFTPartsJointTopN]->translate.vec.f.x > (gMPCollisionBounds.current.left + 450.0F)) && (fp->joints[nFTPartsJointTopN]->translate.vec.f.x < (gMPCollisionBounds.current.right - 450.0F)))
        {
            fp->public_knockback = 0.0F;
        }
    }
    if (fp->proc_map != NULL)
    {
        volatile u16 mask_curr = fp->coll_data.mask_curr;   // in the frame: s0 stays vanilla's for the callbacks

        fp->coll_data.mask_curr = 0;
        fp->coll_data.is_coll_end = FALSE;
        fp->coll_data.mask_stat = 0;

        if (rmxHPPhysRageCheck(fp) != FALSE)        // Rage.gen_gfx
        {
            rmxHPPhysRageGfx(fp);
        }

        fp->coll_data.mask_unk = 0;
        fp->coll_data.mask_prev = mask_curr;

        rmxHPPhysConveyor(fp);                      // Surface.fighter_apply_conveyor_surface

        rmxHPPhysProc(fighter_gobj, fp, fp->proc_map);

        rmxHPPhysBowserRecharge(fp);                // Bowser.bowser_nsp_recharge

        // JigglypuffKirbyShared.kirby_cpu_inhale_4: Kirby, JKirby and Dedede
        if ((fp->fkind == nFTKindKirby) || (fp->fkind == RMX_FTKIND_JKIRBY) || (fp->fkind == RMX_FTKIND_DEDEDE))
        {
            ftParamKirbyTryMakeMapStarEffect(fighter_gobj);
        }
    }
    if (fp->proc_slope != NULL)
    {
        rmxHPPhysProc(fighter_gobj, fp, fp->proc_slope);
    }
    ftParamsUpdateFighterPartsTransformAll(fp->joints[nFTPartsJointTopN]);

    if (!RMX_PHYS_LAG(fp))                         // Item.Stopwatch.physics_map.hitlag_check_2
    {
        ftMainUpdateMotionEventsForwardEffect(fighter_gobj);
    }
    if (!RMX_PHYS_LAG(fp))                         // Item.Stopwatch.physics_map.hitlag_check_3
    {
        if (fp->proc_accessory != NULL)
        {
            rmxHPPhysProc(fighter_gobj, fp, fp->proc_accessory);
        }
    }
    fp->is_events_forward = FALSE;

    for (i = 0; i < ARRAY_COUNT(fp->attack_colls); i++)
    {
        FTAttackColl *attack_coll = &fp->attack_colls[i];

        switch (attack_coll->attack_state)
        {
        case nGMAttackStateOff:
            break;

        case nGMAttackStateNew:
            attack_coll->pos_curr = attack_coll->offset;

            if (attack_coll->is_scale_pos)
            {
                size_mul = 1.0F / fp->attr->size;

                attack_coll->pos_curr.x *= size_mul;
                attack_coll->pos_curr.y *= size_mul;
                attack_coll->pos_curr.z *= size_mul;
            }
            gmCollisionGetFighterPartsWorldPosition(attack_coll->joint, &attack_coll->pos_curr);

            attack_coll->attack_state = nGMAttackStateTransfer;

            attack_coll->attack_matrix.unk_fthitmtx_0x0 = FALSE;
            attack_coll->attack_matrix.unk_fthitmtx_0x44 = 0.0F;
            break;

        case nGMAttackStateTransfer:
            attack_coll->attack_state = nGMAttackStateInterpolate;

            /* fallthrough */

        case nGMAttackStateInterpolate:
            attack_coll->pos_prev = attack_coll->pos_curr;
            attack_coll->pos_curr = attack_coll->offset;

            if (attack_coll->is_scale_pos)
            {
                size_mul = 1.0F / fp->attr->size;

                attack_coll->pos_curr.x *= size_mul;
                attack_coll->pos_curr.y *= size_mul;
                attack_coll->pos_curr.z *= size_mul;
            }
            gmCollisionGetFighterPartsWorldPosition(attack_coll->joint, &attack_coll->pos_curr);

            attack_coll->attack_matrix.unk_fthitmtx_0x0 = FALSE;
            attack_coll->attack_matrix.unk_fthitmtx_0x44 = 0.0F;

            break;
        }
    }
}
