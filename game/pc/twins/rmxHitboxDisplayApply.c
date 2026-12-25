/* SRD twin of src/remix/hook-parents/ftDisplayMainProcDisplay.c (hitbox_display_layout.py).
 * source-sha256-lf: a474cacd4f8d0ba0f007d1025cda4c52477a3b789d7008e73ef6400edcb82da8
 * The PC uses only rmxHitboxDisplayApply. */
#ifdef PORT
#include <ft/fighter.h>
#include <it/item.h>
#include <sys/develop.h>
#include "rmx.h"

#undef rmxToggleEntrySpecialModel
extern void *srd_home_rmxToggleEntrySpecialModel(void);
#define RMX_SPECIAL_MODEL (((const u32 *)srd_home_rmxToggleEntrySpecialModel())[1])

void rmxHitboxDisplayApply(FTStruct *fp)
{
    s32 display_mode;
    s32 item_display_mode;
    GObj *item_gobj;
    ITStruct *ip;

#else
// Hook parent: ftDisplayMainProcDisplay (vanilla 0x800F293C, ovl2, ROM 0x06E13C, 3,492 bytes): draws a fighter, its
// hurtboxes / hitboxes / ECB and the magnifying glass.
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftdisplaymain.c (the NON_MATCHING `dist` variant), with all 17 Remix
// 2.0.1 patch sites inside it folded in (asm lines in Remix src/):
//
//   0x800F296C  DKMode._resize_head                     (DKMode.asm:17)   DK / Lanky mode: scale head and arm joints
//   0x800F29A0  Hitbox (inline)                         (Hitbox.asm:775)  `lw t3, 0xB4C(s8)` -> `move t3, zero`
//   0x800F2A5C  Size.adjust_camera_center_point_._2     (Size.asm:1245)   cam_offset_y * size multiplier
//   0x800F2A80  Size.adjust_camera_center_point_._3     (Size.asm:1250)   ~
//   0x800F2A9C  Size.adjust_camera_center_point_._4     (Size.asm:1255)   ~
//   0x800F2BFC  Hitbox.hitbox_mode_                     (Hitbox.asm:27)   display mode from the Special Model toggle
//   0x800F2E74  ChargeSmashAttacks.custom_shuffle       (ChargeSmashAttacks.asm:298) shuffle kinds >= 2
//   0x800F2FD0  Hitbox.render_hitbox_plus_model_        (Hitbox.asm:511)  hitbox+model: model, then hurt/hitboxes
//   0x800F3004  Size.adjust_ecb_display_._lower_y       (Size.asm:166)    ECB scaled by size multiplier
//   0x800F3058  Size.adjust_ecb_display_._center_y_and_width              (Size.asm:171)
//   0x800F30F0  Size.adjust_ecb_display_._center_y      (Size.asm:176)
//   0x800F3148  Size.adjust_ecb_display_._center_y_upper_y_and_width      (Size.asm:181)
//   0x800F3310  Hitbox.fix_hitbox_position_             (Hitbox.asm:714)  CSS / results etc.: draw as main camera
//   0x800F3358  Hitbox.add_reflect_absorb_hitboxes      (Hitbox.asm:342)  draw the reflect/absorb sphere
//   0x800F336C  Hitbox.skip_rendering_hitboxes_         (Hitbox.asm:782)  no hitboxes in ECB / Kirby cube mode
//   0x800F33B0  Hitbox.make_hitboxes_transparent_       (Hitbox.asm:326)  outline test reads the toggle
//   0x800F3648  Hitbox.render_ecb_over_hurtboxes_       (Hitbox.asm:809)  Kirby cube + ECB: ECB over the cube
//
// Registers: every register the fragments read is set by the parent itself at that point (s8 = fp, s6 = fighter
// gobj or the hitbox iterator, t3/t5/t7 the shuffle indices and camera pointer, at = 3 at 0x800F2BFC, sp+88 the loop
// counter), so the C has no live-in registers from its callers. The other direction does matter: the Remix hook
// CharEnvColor.override_env_color_ inside mpCollisionSetLightColorGetAlpha (0x800FC9DC) and
// scSubsysFighterDrawLightColorGetAlpha (0x80390548) reads s8 as the player struct, i.e. it relies on this
// parent's s8 = fp. IDO puts fp elsewhere in this C, so both calls go through rmxHPDisplayCallWithS8Code.
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>
#include <sys/malloc.h>
#include <sys/matrix.h>
#include <sys/develop.h>

extern SYMallocRegion gSYTaskmanGraphicsHeap;
extern LBInternBuffer sLBRelocInternBuffer;

// vanilla ftdisplaymain.c data
extern u8 sFTDisplayMainSkyFogAlpha;
extern ub8 sFTDisplayMainIsShadeFog;
extern Vec2f dFTDisplayMainShufflePositions[/* */][4];
extern Gfx dFTDisplayMainHurtCollisionCuboidDL[];
extern Gfx dFTDisplayMainHitCollisionEdgeDL[];
extern Gfx dFTDisplayMainHitCollisionBlendDL[];
extern Gfx dFTDisplayMainHitCollisionCubeDL[];
extern Gfx dFTDisplayMainMapCollisionBottomDL[];
extern Gfx dFTDisplayMainMapCollisionTopDL[];

// Remix data (bound by the manifest's data_syms)
extern u32 rmxDKModeEnabled;                     // DKMode.dk_mode_enabled: 1 = DK mode, 2 = Lanky mode
extern s8 rmxCharacterFighterDKModeTable[];      // Character.fighter_DK_mode.table: 4 joint bytes per fkind
extern s32 rmxToggleEntrySpecialModel[];         // Toggles.entry_special_model; [1]: 1 hitbox, 2 hitbox+model, 3 ECB
extern u32 rmxHitboxKirbyCubeEnabled;            // Hitbox.kirby_cube_enabled
extern f32 rmxSizeMultiplierTable[];             // Size.multiplier_table, per port
extern Vec2f rmxCustomShuffleTable[/* */][4];    // ChargeSmashAttacks.CUSTOM_SHUFFLE_TABLE (shuffle kind 2 onwards)
extern FTSpecialColl rmxMarinaDSPAbsorbStruct;   // MarinaDSP.absorb_struct
extern FTSpecialColl rmxDededeNSPAbsorbStruct;   // DededeNSP.absorb_struct

// Register contract for the two light-colour calls: CharEnvColor.override_env_color_ (Remix hook inside
// mpCollisionSetLightColorGetAlpha at 0x800FC9DC and scSubsysFighterDrawLightColorGetAlpha at 0x80390548) reads the
// player struct from s8, which vanilla IDO left there (this parent keeps fp in s8). Our IDO build allocates fp to
// another register, so the call goes through this 10-instruction shim: save s8, s8 = fp, call, restore s8. It lives
// in the blob's .rodata, which the boot DMA loads with .text and nothing writes.
static const u32 rmxHPDisplayCallWithS8Code[] =
{
    0x27BDFFE8,     // addiu   sp, sp, -0x18
    0xAFBF0014,     // sw      ra, 0x14(sp)
    0xAFBE0010,     // sw      s8, 0x10(sp)
    0x00A0F025,     // or      s8, a1, r0          s8 = fp
    0x00C0F809,     // jalr    a2
    0x00000000,     // nop
    0x8FBF0014,     // lw      ra, 0x14(sp)
    0x8FBE0010,     // lw      s8, 0x10(sp)
    0x03E00008,     // jr      ra
    0x27BD0018      // addiu   sp, sp, 0x18
};
typedef u8 (*RMXHPLightAlphaFunc)(Gfx **dls);
#define rmxHPDisplayCallWithS8(dls, fp, func) \
    (((u8 (*)(Gfx**, FTStruct*, RMXHPLightAlphaFunc))rmxHPDisplayCallWithS8Code)((dls), (fp), (func)))

#define RMX_FTKIND_JKIRBY   0x30
#define RMX_FTKIND_SANDBAG  0x3C
#define RMX_SPECIAL_MODEL   (rmxToggleEntrySpecialModel[1])
#define RMX_SIZE(fp)        (rmxSizeMultiplierTable[(fp)->player])
#define RMX_IS_KIRBY(fp)    (((fp)->fkind == nFTKindKirby) || ((fp)->fkind == RMX_FTKIND_JKIRBY))

// DKMode._resize_head (0x800F296C): DK mode scales the first joint in the fighter's table by 1.5 (Lanky mode 0.5)
// and the rest by 1.5. Joint byte b is fp->joints[b + 4] (asm: s8 + 0x8F8 + b * 4).
static void rmxHPDisplayResizeHead(FTStruct *fp)
{
    u32 mode = rmxDKModeEnabled;
    s8 *entry;
    f32 scale;
    DObj *joint;

    if (mode == 0)
    {
        return;
    }
    scale = (mode == 2) ? 0.5F : 1.5F;

    if ((fp->fkind == nFTKindBoss) || (fp->fkind == RMX_FTKIND_SANDBAG))
    {
        return;
    }
    entry = &rmxCharacterFighterDKModeTable[fp->fkind * 4];

    if (*(u32*)entry == 0)
    {
        entry = rmxCharacterFighterDKModeTable;     // nothing set: Mario's entry
    }
    while (*entry != 0)
    {
        joint = fp->joints[*entry + 4];

        joint->scale.vec.f.x = scale;
        joint->scale.vec.f.y = scale;
        joint->scale.vec.f.z = scale;

        scale = 1.5F;                               // ARM_SIZE_MULTIPLIER
        entry++;
    }
}

// Hitbox.fix_hitbox_position_ (0x800F3310): TRUE if the hurtboxes are drawn as for the main camera although the
// camera is not the main one (CSS, results, intro and 1P screens), FALSE for the vanilla camera test.
static sb32 rmxHPDisplayFixHitboxPosition(void)
{
    s32 special = RMX_SPECIAL_MODEL;
    s32 screen;

    if ((special != 1) && (special != 2) && (rmxHitboxKirbyCubeEnabled == 0))
    {
        return FALSE;
    }
    screen = *(s8*)&gSCManagerSceneData;            // Global.current_screen, `lb`

    if (screen == 0x01)                             // TITLE_AND_1P: only with file 0x4F loaded first
    {
        return (sLBRelocInternBuffer.status_buffer->id == 0x4F) ? TRUE : FALSE;
    }
    if ((screen == 0x0E) || (screen == 0x1C) || (screen == 0x26))
    {
        return TRUE;
    }
    if (screen < 0x10)
    {
        return FALSE;
    }
    if (screen < 0x15)                              // 0x10..0x14: character select screens
    {
        return TRUE;
    }
    if ((screen == 0x18) || (screen == 0x30))       // results, 1P leave in room
    {
        return TRUE;
    }
    return FALSE;
}

// Hitbox.add_reflect_absorb_hitboxes (0x800F3358): while a reflect or absorb sphere is active, append to the
// display list one G_MTX per joint from the top joint down to the sphere's joint, the sphere's offset and scale
// matrices, and the hitbox cube in orange (reflect) or purple (absorb).
static void rmxHPDisplayReflectAbsorb(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTSpecialColl *special_coll = fp->special_coll;
    Gfx *dl;
    DObj *joint;
    DObj *dobj;
    DObj *curr;
    u32 push;
    Mtx *m_tra;
    Mtx *m_sca;
    u32 color;

    if (special_coll == NULL)
    {
        return;
    }
    if (!(*(u32*)((u8*)fp + 0x18C) & 0x04800000))  // is_reflect | is_absorb (asm: `lui t2, 0x0480; and`)
    {
        return;
    }
    dl = gSYTaskmanDLHeads[0];
    joint = fp->joints[special_coll->joint_id];
    dobj = DObjGetStruct(fighter_gobj);
    push = 0;

    do
    {
        curr = dobj;

        dl->words.w0 = 0xDA380000 | push;
        dl->words.w1 = (u32)&curr->xobjs[0]->mtx;
        dl++;

        push = 1;
        dobj = curr->child;
    }
    while (joint != curr);

    m_tra = gSYTaskmanGraphicsHeap.ptr;
    m_sca = m_tra + 1;
    gSYTaskmanGraphicsHeap.ptr = m_sca + 1;

    dl[0].words.w0 = 0xDA380000;                    // G_MTX push (offset matrix)
    dl[1].words.w0 = 0xDA380000;
    ((u16*)dl)[5] = 1;                              // asm `sh t4, 0x0A(t2)`: dl[1] = 0xDA380001, no push (scale)
    dl[0].words.w1 = (u32)m_tra;
    dl[1].words.w1 = (u32)m_sca;
    dl += 2;
    gSYTaskmanDLHeads[0] = dl;

    syMatrixTra(m_tra, special_coll->offset.x, special_coll->offset.y, special_coll->offset.z);
    syMatrixSca(m_sca, special_coll->size.x / 15.0F, special_coll->size.y / 15.0F, special_coll->size.z / 15.0F);

    fp = ftGetStruct(fighter_gobj);
    color = 0xFF8040FF;

    if (*(u32*)((u8*)fp + 0x18C) & 0x00800000)     // is_absorb
    {
        color = 0xFF4080FF;
    }
    if ((fp->special_coll == &rmxMarinaDSPAbsorbStruct) || (fp->special_coll == &rmxDededeNSPAbsorbStruct))
    {
        color = 0xFF4080FF;
    }
    dl[0].words.w0 = 0xE7000000;                    // gDPPipeSync
    dl[0].words.w1 = 0;
    dl[1].words.w0 = 0xF9000000;                    // gDPSetBlendColor 0, 0, 0, 0xE0
    dl[1].words.w1 = 0xE0;
    dl[2].words.w0 = 0xFA000000;                    // gDPSetPrimColor
    dl[2].words.w1 = color;
    dl[3].words.w0 = 0xFB000000;                    // gDPSetEnvColor 0xFF, 0xFF, 0xFF, 0xFF
    dl[3].words.w1 = 0xFFFFFFFF;
    dl[4].words.w0 = 0xDE000000;                    // gSPDisplayList
    dl[4].words.w1 = (u32)dFTDisplayMainHitCollisionCubeDL;
    dl[5].words.w0 = 0xD8380002;                    // gSPPopMatrixN 2
    dl[5].words.w1 = 0x80;

    gSYTaskmanDLHeads[0] = dl + 6;
}

void rmxHP_ftDisplayMainProcDisplay(GObj *fighter_gobj)
{
    FTStruct *fp;
    FTAttributes *attr;
    FTAttackColl *attack_coll;
    Mtx *m;
    s32 i;
    Vec3f ft_pos;
    f32 cam_pos_x;
    f32 cam_pos_y;
    Vec3f dist;
    s32 display_mode;
    s32 item_display_mode;
    GObj *item_gobj;
    void *ip;
    Vec2f *shuffle;

    fp = ftGetStruct(fighter_gobj);

    rmxHPDisplayResizeHead(fp);                     // DKMode._resize_head

    attr = fp->attr;

    sFTDisplayMainSkyFogAlpha = 0xFF;
    sFTDisplayMainIsShadeFog = FALSE;

    // Hitbox inline patch (0x800F29A0): the display mode test is gone, an invisible fighter is never drawn
    if (fp->is_invisible)
    {
        fp->is_magnify_show = FALSE;

        return;
    }
    if ((fp->pkind == nFTPlayerKindMan) || (fp->pkind == nFTPlayerKindCom) || (fp->pkind == nFTPlayerKindGameKey))
    {
        if (gGCCurrentCamera->id == nGCCommonKindMainCamera)
        {
            switch (fp->status_id)
            {
            case nFTCommonStatusDeadUpStar:
            case nFTCommonStatusDeadUpFall:
                fp->is_magnify_show = FALSE;
                break;

            default:
                ft_pos = fp->joints[nFTPartsJointTopN]->translate.vec.f;
                ft_pos.y += fp->attr->cam_offset_y * RMX_SIZE(fp);             // Size.adjust_camera_center_point_._2

                syVectorDiff3D(&dist, &CObjGetStruct(gGMCameraGObj)->vec.at, &ft_pos);

                if ((fp->attr->cam_offset_y * RMX_SIZE(fp)) < syVectorMag3D(&dist))  // ._3
                {
                    syVectorNorm3D(&dist);
                    syVectorScale3D(&dist, fp->attr->cam_offset_y * RMX_SIZE(fp)); // ._4
                    syVectorAdd3D(&ft_pos, &dist);
                }
                func_ovl2_800EB924(CObjGetStruct(gGMCameraGObj), gGMCameraMatrix, &ft_pos, &cam_pos_x, &cam_pos_y);

                if (gmCameraCheckTargetInBounds(cam_pos_x, cam_pos_y) == FALSE)
                {
                    ft_pos = fp->joints[nFTPartsJointTopN]->translate.vec.f;
                    ft_pos.y += 300.0F;

                    func_ovl2_800EB924(CObjGetStruct(gGMCameraGObj), gGMCameraMatrix, &ft_pos, &fp->magnify_pos.x, &fp->magnify_pos.y);

                    fp->is_magnify_show = TRUE;

                    if (gIFCommonPlayerInterface.is_magnify_display != FALSE)
                    {
                        if (!(fp->is_magnify_ignore) && !(fp->is_rebirth))
                        {
                            gIFCommonPlayerInterface.magnify_mode = 1;

                            ifCommonPlayerArrowsUpdateFlags(cam_pos_x, cam_pos_y);
                        }
                    }
                    return;
                }
                else fp->is_magnify_show = FALSE;

                break;
            }
        }
        else if (!(fp->is_magnify_ignore) && !(fp->is_rebirth) && (fp->is_magnify_show))
        {
            ifCommonPlayerMagnifyUpdateViewport(gSYTaskmanDLHeads, fp);
        }
        else return;
    }
    gLBCommonScale.x = gLBCommonScale.y = gLBCommonScale.z = 1.0F;

    // Hitbox.hitbox_mode_ (0x800F2BFC): the display mode comes from the Special Model toggle every frame (Kirby cube
    // mode: 4 for Kirby / J Kirby), is written back to the fighter, and every item gets its own display mode
#endif
    if (RMX_SPECIAL_MODEL == 1)
    {
        display_mode = item_display_mode = 1;
    }
    else if (RMX_SPECIAL_MODEL == 3)
    {
        display_mode = item_display_mode = 3;
    }
    else
    {
        display_mode = item_display_mode = 0;

#ifdef PORT
#else
        if ((rmxHitboxKirbyCubeEnabled != 0) && RMX_IS_KIRBY(fp))
        {
            display_mode = 4;
        }
#endif
    }
    fp->display_mode = display_mode;

    if (RMX_SPECIAL_MODEL == 2)
    {
        item_display_mode = 2;
    }
    for (item_gobj = gGCCommonLinks[nGCCommonLinkIDItem]; item_gobj != NULL; item_gobj = item_gobj->link_next)
    {
        ip = item_gobj->user_data.p;

        if (ip != NULL)
        {
#ifdef PORT
            ip->display_mode = item_display_mode;
#else
            *(s32*)((u8*)ip + 0x374) = item_display_mode;  // ITStruct display mode
#endif
        }
    }
#ifdef PORT
}
#else
    if ((rmxHitboxKirbyCubeEnabled != 0) && RMX_IS_KIRBY(fp) && (display_mode == nDBDisplayModeMapCollision))
    {
        goto draw_parts;                            // asm: `jr t6` to 0x800F330C
    }
    if ((display_mode != nDBDisplayModeMaster) && (display_mode != nDBDisplayModeMapCollision))
    {
        goto draw_parts;
    }
    gDPPipeSync(gSYTaskmanDLHeads[0]++);

    if (fp->colanim.is_use_light)
    {
        if (fp->pkind != nFTPlayerKindDemo)
        {
            ftDisplayLightsDrawReflect(gSYTaskmanDLHeads, fp->lr * fp->colanim.light_angle_x, fp->colanim.light_angle_y);
        }
        else ftDisplayLightsDrawReflect(gSYTaskmanDLHeads, F_CLC_RTOD32(DObjGetStruct(fighter_gobj)->rotate.vec.f.y) + fp->colanim.light_angle_x, fp->colanim.light_angle_y);
    }
    gDPSetCycleType(gSYTaskmanDLHeads[0]++, G_CYC_2CYCLE);
    gSPSetGeometryMode(gSYTaskmanDLHeads[0]++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
    gDPSetRenderMode(gSYTaskmanDLHeads[0]++, G_RM_FOG_PRIM_A, G_RM_AA_ZB_OPA_SURF2);

    if (fp->colanim.is_use_color2)
    {
        gDPSetEnvColor(gSYTaskmanDLHeads[0]++, fp->colanim.color2.r, fp->colanim.color2.g, fp->colanim.color2.b, fp->colanim.color2.a);

        sFTDisplayMainSkyFogAlpha = fp->colanim.color2.a;
    }
    else if (fp->is_use_fogcolor)
    {
        gDPSetEnvColor(gSYTaskmanDLHeads[0]++, fp->fog_color.r, fp->fog_color.g, fp->fog_color.b, fp->fog_color.a);

        sFTDisplayMainSkyFogAlpha = fp->fog_color.a;
    }
    else if (fp->pkind != nFTPlayerKindDemo)
    {
        // CharEnvColor.override_env_color_ inside reads s8 = fp (see rmxHPDisplayCallWithS8Code)
        sFTDisplayMainSkyFogAlpha = rmxHPDisplayCallWithS8(gSYTaskmanDLHeads, fp, mpCollisionSetLightColorGetAlpha);
    }
    else sFTDisplayMainSkyFogAlpha = rmxHPDisplayCallWithS8(gSYTaskmanDLHeads, fp, scSubsysFighterDrawLightColorGetAlpha);

    if (fp->colanim.is_use_color1)
    {
        ftDisplayMainCalcFogColor(fp);
        ftDisplayMainSetFogColor(fp);
    }
    else ftDisplayMainDecideFogColor(fp);

    if (fp->shuffle_tics != 0)
    {
        syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

        // ChargeSmashAttacks.custom_shuffle (0x800F2E74): shuffle kinds 2 and up come from Remix's table
        if (fp->is_shuffle_electric >= 2)
        {
            shuffle = (Vec2f*)((u8*)rmxCustomShuffleTable + (((fp->is_shuffle_electric - 2) << 5) + (fp->shuffle_frame_index << 3)));
        }
        else shuffle = &dFTDisplayMainShufflePositions[fp->is_shuffle_electric][fp->shuffle_frame_index];

        syMatrixTra(m, shuffle->x, shuffle->y, 0.0F);

        gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    }
    if ((fp->pkind == nFTPlayerKindDemo) || (fp->pkind == nFTPlayerKindKey) || (gGCCurrentCamera->id == nGCCommonKindMainCamera))
    {
        ftDisplayMainDrawAll(fighter_gobj);
    }
    else
    {
        fp->joints[nFTPartsJointTopN]->xobjs[0]->kind = nGCMatrixKindRotRpyR;

        ftDisplayMainDrawAll(fighter_gobj);

        fp->joints[nFTPartsJointTopN]->xobjs[0]->kind = 0x4B;
    }
    if (fp->shuffle_tics != 0)
    {
        gSPPopMatrix(gSYTaskmanDLHeads[0]++, G_MTX_MODELVIEW);
    }
    gDPPipeSync(gSYTaskmanDLHeads[0]++);
    gDPSetCycleType(gSYTaskmanDLHeads[0]++, G_CYC_1CYCLE);
    gDPSetRenderMode(gSYTaskmanDLHeads[0]++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);

    if (fp->pkind != nFTPlayerKindDemo)
    {
        ftDisplayLightsDrawReflect(gSYTaskmanDLHeads, gMPCollisionLightAngleX, gMPCollisionLightAngleY);
    }
    else ftDisplayLightsDrawReflect(gSYTaskmanDLHeads, scSubsysFighterGetLightAngleX(), scSubsysFighterGetLightAngleY());

    // Hitbox.render_hitbox_plus_model_ (0x800F2FD0): in hitbox+model mode the hurtboxes and hitboxes follow the model
    if (fp->display_mode != nDBDisplayModeMapCollision)
    {
        if (RMX_SPECIAL_MODEL == 2)
        {
            goto draw_parts;                        // asm: `j 0x800F330C`
        }
        goto magnify;                               // vanilla branch to 0x800F364C (past the 0x800F3648 hook)
    }
draw_ecb:
    gDPPipeSync(gSYTaskmanDLHeads[0]++);

    syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

    syMatrixTra                                     // Size.adjust_ecb_display_._lower_y
    (
        m,
        DObjGetStruct(fighter_gobj)->translate.vec.f.x,
        DObjGetStruct(fighter_gobj)->translate.vec.f.y + (attr->map_coll.bottom * RMX_SIZE(fp)),
        DObjGetStruct(fighter_gobj)->translate.vec.f.z
    );
    gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

    syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

    // Size.adjust_ecb_display_._center_y_and_width
    syMatrixSca(m, (attr->map_coll.width * RMX_SIZE(fp)) / 30.0F, (attr->map_coll.center * RMX_SIZE(fp)) / 30.0F, 1.0F);

    gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    gSPDisplayList(gSYTaskmanDLHeads[0]++, dFTDisplayMainMapCollisionBottomDL);
    gSPPopMatrix(gSYTaskmanDLHeads[0]++, G_MTX_MODELVIEW);

    syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

    syMatrixTra                                     // Size.adjust_ecb_display_._center_y
    (
        m,
        DObjGetStruct(fighter_gobj)->translate.vec.f.x,
        DObjGetStruct(fighter_gobj)->translate.vec.f.y + (attr->map_coll.center * RMX_SIZE(fp)),
        DObjGetStruct(fighter_gobj)->translate.vec.f.z
    );
    gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

    syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

    // Size.adjust_ecb_display_._center_y_upper_y_and_width: top and center are scaled before the subtraction
    syMatrixSca
    (
        m,
        (attr->map_coll.width * RMX_SIZE(fp)) / 30.0F,
        ((attr->map_coll.top * RMX_SIZE(fp)) - (attr->map_coll.center * RMX_SIZE(fp))) / 30.0F,
        1.0F
    );
    gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    gSPDisplayList(gSYTaskmanDLHeads[0]++, dFTDisplayMainMapCollisionTopDL);
    gSPPopMatrix(gSYTaskmanDLHeads[0]++, G_MTX_MODELVIEW);

    syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

    gDPPipeSync(gSYTaskmanDLHeads[0]++);

    syMatrixTra
    (
        m,
        DObjGetStruct(fighter_gobj)->translate.vec.f.x + (fp->coll_data.cliffcatch_coll.x * fp->lr),
        DObjGetStruct(fighter_gobj)->translate.vec.f.y + fp->coll_data.cliffcatch_coll.y,
        DObjGetStruct(fighter_gobj)->translate.vec.f.z
    );
    gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

    syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

    syMatrixSca(m, 3.0F, 3.0F, 3.0F);

    gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    gDPSetPrimColor(gSYTaskmanDLHeads[0]++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPSetEnvColor(gSYTaskmanDLHeads[0]++, 0xD0, 0x00, 0xD0, 0xFF);
    gSPDisplayList(gSYTaskmanDLHeads[0]++, dFTDisplayMainHurtCollisionCuboidDL);
    gSPPopMatrix(gSYTaskmanDLHeads[0]++, G_MTX_MODELVIEW);

    goto ecb_over_hurtboxes;

draw_parts:
    // Hitbox.fix_hitbox_position_ (0x800F3310)
    if (rmxHPDisplayFixHitboxPosition() || (gGCCurrentCamera->id == nGCCommonKindMainCamera))
    {
        ftDisplayMainDrawParts(DObjGetStruct(fighter_gobj));
    }
    else
    {
        fp->joints[nFTPartsJointTopN]->xobjs[0]->kind = nGCMatrixKindRotRpyR;

        ftDisplayMainDrawParts(DObjGetStruct(fighter_gobj));

        fp->joints[nFTPartsJointTopN]->xobjs[0]->kind = 0x4B;
    }
    rmxHPDisplayReflectAbsorb(fighter_gobj);        // Hitbox.add_reflect_absorb_hitboxes

    for (i = 0; i < ARRAY_COUNT(fp->attack_colls); i++)
    {
        attack_coll = &fp->attack_colls[i];

        // Hitbox.skip_rendering_hitboxes_ (0x800F336C): no hitboxes in ECB or Kirby cube mode, except hitbox+model
        if ((((fp->display_mode - 3) < 0) || (RMX_SPECIAL_MODEL == 2)) &&
            (attack_coll->attack_state != nGMAttackStateOff) && (attack_coll->attack_state != nGMAttackStateNew))
        {
            gDPPipeSync(gSYTaskmanDLHeads[0]++);

            // Hitbox.make_hitboxes_transparent_ (0x800F33B0): `lw t4, 0xB4C(s8)` reads the toggle instead
            if (RMX_SPECIAL_MODEL == nDBDisplayModeHitAttackOutline)
            {
                gDPSetPrimColor(gSYTaskmanDLHeads[0]++, 0, 0, 0xB0, 0x00, 0x00, 0xFF);
                gDPSetEnvColor(gSYTaskmanDLHeads[0]++, 0xB0, 0x00, 0x00, 0xFF);
                gDPSetBlendColor(gSYTaskmanDLHeads[0]++, 0x00, 0x00, 0x00, 0xE0);
            }
            else
            {
                gDPSetPrimColor(gSYTaskmanDLHeads[0]++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
                gDPSetEnvColor(gSYTaskmanDLHeads[0]++, 0xB0, 0x00, 0x00, 0xFF);
                gDPSetBlendColor(gSYTaskmanDLHeads[0]++, 0x00, 0x00, 0x00, 0x00);
            }
            if (attack_coll->attack_state == nGMAttackStateInterpolate)
            {
                syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

                syMatrixTra(m, attack_coll->pos_prev.x, attack_coll->pos_prev.y, attack_coll->pos_prev.z);

                gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

                syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

                syMatrixSca(m, attack_coll->size / 15.0F, attack_coll->size / 15.0F, attack_coll->size / 15.0F);

                gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
                gSPDisplayList(gSYTaskmanDLHeads[0]++, dFTDisplayMainHitCollisionEdgeDL);
                gSPPopMatrix(gSYTaskmanDLHeads[0]++, G_MTX_MODELVIEW);
            }
            syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

            syMatrixTra(m, attack_coll->pos_curr.x, attack_coll->pos_curr.y, attack_coll->pos_curr.z);

            gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

            syMatrixAdvanceW(m, gSYTaskmanGraphicsHeap);

            syMatrixSca(m, attack_coll->size / 15.0F, attack_coll->size / 15.0F, attack_coll->size / 15.0F);

            gSPMatrix(gSYTaskmanDLHeads[0]++, m, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

            if (attack_coll->attack_state == nGMAttackStateInterpolate)
            {
                gSPDisplayList(gSYTaskmanDLHeads[0]++, dFTDisplayMainHitCollisionBlendDL);
            }
            gSPDisplayList(gSYTaskmanDLHeads[0]++, dFTDisplayMainHitCollisionCubeDL);
            gSPPopMatrix(gSYTaskmanDLHeads[0]++, G_MTX_MODELVIEW);
        }
    }
ecb_over_hurtboxes:
    // Hitbox.render_ecb_over_hurtboxes_ (0x800F3648): Kirby cube in ECB mode draws the ECB after the cube. The asm
    // tests Kirby twice (its second `beql` reuses t1 = Kirby), so J Kirby is not matched here.
    if (((fp->display_mode - 3) == 0) && (rmxHitboxKirbyCubeEnabled != 0) && (fp->fkind == nFTKindKirby))
    {
        fp->display_mode = nDBDisplayModeMaster;

        goto draw_ecb;
    }
magnify:
    if ((fp->pkind == nFTPlayerKindMan) || (fp->pkind == nFTPlayerKindCom) || (fp->pkind == nFTPlayerKindGameKey))
    {
        if (gGCCurrentCamera->id != nGCCommonKindMainCamera)
        {
            if (!(fp->is_magnify_ignore) && !(fp->is_rebirth) && (fp->is_magnify_show))
            {
                ifCommonPlayerMagnifyProcDisplay(fp);
            }
        }
    }
}
#endif
