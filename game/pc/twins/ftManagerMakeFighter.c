/* SRD twin of src/remix/hook-parents/ftManagerMakeFighter.c (written by make_twin.py).
 * source-sha256-lf: 10bb92d92a47ce897c6d9b619ddb07a3e985cde9381d8d751c328aa6be462f71
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftManagerMakeFighter -> BSR's ftManagerMakeFighter through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftManagerMakeFighter (ft/ftmanager.c, ovl2 vram 0x800D7F3C, rom 0x05373C, 2196 bytes).
// Folds all 10 Remix 2.0.1 hooks + 1 inline NOP (19/19 ROM word-diffs, 1576 B Remix):
//   0x800D7FDC j   0x80563ADC Sonic.load_classic_model_ (76 B) + delay nop @ 0x800D7FE0
//   0x800D7FE4 jal 0x8051F7D0 CharacterSelect.dynamically_load_character_ (452 B) + delay lw t5, 0(t4) @ 0x800D7FE8
//   0x800D8008 jal 0x8050A944 Knockback.randomize_angles_ (460 B) + delay nop @ 0x800D800C
//   0x800D8014 j   0x8050D6DC Stamina.stamina_stock_2 (76 B) + delay nop @ 0x800D8018
//   0x800D8034 j   0x8050D6A0 Stamina.stamina_stock (60 B) + delay nop @ 0x800D8038
//   0x800D8050 jal 0x80528344 Costumes.force_hi_lo_poly_ (112 B) + delay nop @ 0x800D8054
//   0x800D816C jal 0x8048B188 Handicap.use_handicap_ (52 B)
//   0x800D84B8 nop            CharacterSelectDebugMenu.DpadControl.dont_set_shield_mask_
//   0x800D84D8 jal 0x80443434 Joypad.set_taunt_mask_ (80 B)
//   0x800D84F0 jal 0x80526D7C CharacterSelectDebugMenu.DpadControl.set_shield_mask_ (108 B) + delay nop @ 0x800D84F4
//   0x800D8734 j   0x804E16AC Training.set_action_ (100 B) + delay li t1, 0x36 @ 0x800D8738
#include <ft/fighter.h>
#include <sc/scene.h>
#include <sys/malloc.h>
#include <sys/develop.h>
#include "rmx.h"

extern FTStruct* ftManagerGetNextStructAlloc(void);
extern FTParts* ftManagerGetNextPartsAlloc(void);
extern FTData* dFTManagerDataFiles[];
extern SYMallocRegion gSYTaskmanGeneralHeap;
extern u32 RMX_XN(sLBRelocInternBuffer)[];
extern void ftMainProcUpdateInterrupt(GObj *fighter_gobj);
extern void ftMainProcPhysicsMapDefault(GObj *fighter_gobj);
extern void ftMainProcPhysicsMapCapture(GObj *fighter_gobj);
extern void ftMainProcSearchCatch(GObj *fighter_gobj);
extern void ftMainProcSearchHitAll(GObj *fighter_gobj);
extern void ftMainProcParams(GObj *fighter_gobj);
extern void scSubsysFighterProcUpdate(GObj *fighter_gobj);
extern void ftManagerInitFighter(GObj *fighter_gobj, FTDesc *desc);
extern void ftComputerSetupAll(GObj *fighter_gobj);
extern void scSubsysFighterSetStatus(GObj *fighter_gobj, s32 status_id);
extern void mpCommonSetFighterWaitOrFall(GObj *fighter_gobj);
extern void ftParamLockPlayerControl(GObj *fighter_gobj);
extern void ftCommonEntrySetStatus(GObj *fighter_gobj);
extern void ftComputerSetFighterDamageDetectSize(GObj *fighter_gobj);
extern void ftCommonCliffCatchSetStatus(GObj *fighter_gobj);
extern s32 RMX_XN(syUtilsRandIntRange)(s32 range);

// Remix 2.0.1 symbols
extern u32 RMX_XN(rmxSonicSelectAnimFrame)[];
extern u8 rmxSonicClassicTable[];
extern u32* RMX_XN(rmxCharSelectGetFreeHeapSlot)(void);
extern u32* RMX_XN(rmxCharSelectClearFirstObsoleteHeapSlot)(u32 player);
extern u32 RMX_XN(rmxDynamicCssAltHeapPointer);
extern void RMX_XN(rmxCharSelectLoadCharacterModel)(s32 fkind);
extern u8 RMX_XN(rmxDynamicCssSlotUsedByPort)[];
extern s32 RMX_XN(rmxCharSelectGetHeapSlotForCharId)(s32 fkind);
extern u8 rmxKnockbackScreenTable[];
extern u16* rmxKnockbackRandomTable[];
extern u32 rmxEntryModelDisplay[2];
extern u32 rmxCostumesModelDisplayForPort[];
extern u32 RMX_XN(rmxHandicapOverrideTable)[];
extern u32 rmxEntrySingleButtonMode[2];
extern u32 rmxJoypadTauntMaskPerPort[];
extern u16 rmxJoypadTauntMaskTable[];
extern u32 RMX_XN(rmxDpadControlsTable)[];
extern u32* rmxTrainingStructTable[];

static void rmxDpadSetShieldMask(FTStruct *fp)
{
    u16 shield;
    if (RMX_MAKE_DPAD() == 0)
    {
        shield = 0x2000;
    }
    else
    {
        u32 tm = RMX_MAKE_BUTTON();
        if (tm == 9)
        {
            tm = 0;
        }
        if (tm != 0)
        {
            shield = 0x2020;
        }
        else
        {
            shield = 0x0020;
            fp->input.button_mask_l = 0x2000;
        }
    }
    fp->input.button_mask_z = shield;
}

GObj* rmxHP_ftManagerMakeFighter(FTDesc *desc)
{
    FTStruct *fp;
    GObj *fighter_gobj;
    s32 i;
    FTParts *parts;
    FTAttributes *attr;
    DObj *topn_joint;
    FTAccessPart *accesspart;
    void **p_file;
    void *file_ptr;

    fighter_gobj = gcMakeGObjSPAfter(nGCCommonKindFighter, NULL, nGCCommonLinkIDFighter, GOBJ_PRIORITY_DEFAULT);

    gcAddGObjDisplay(fighter_gobj, desc->proc_display, FTDISPLAY_DLLINK_DEFAULT, GOBJ_PRIORITY_DEFAULT, ~0);

    fp = ftManagerGetNextStructAlloc();

    fighter_gobj->user_data.p = fp;

    fp->pkind = desc->pkind;
    fp->fighter_gobj = fighter_gobj;
    fp->fkind = desc->fkind;
    fp->data = RMX_MAKE_DATA();

    // Sonic.load_classic_model_
    {
        u8 desc_player = desc->player;
        RMX_MAKE_FRAME();
        p_file = fp->data->p_file_main;
        if (desc->fkind != 0x3B)
        {
            RMX_MAKE_MODERN();
        }
        else if (RMX_MAKE_CLASSIC())
        {
            p_file = fp->data->p_file_special2;
        }
    }

    // CharacterSelect.dynamically_load_character_
    file_ptr = *p_file;
    if (file_ptr == NULL)
    {
        RMX_MAKE_LOAD()
        file_ptr = *p_file;
    }
    RMX_MAKE_SLOT();

    attr = fp->attr = lbRelocGetFileData(FTAttributes*, file_ptr, fp->data->o_attributes);
    RMX_MAKE_FIX_ATTR();
    fp->team = desc->team;
    RMX_MAKE_PLAYER();

    // Knockback.randomize_angles_
    {
        u8 sc = gSCManagerSceneData.scene_curr;
        RMX_MAKE_PREV();
        RMX_MAKE_SCREEN();
        if (sc != prev)
        {
            u16 *tbl = rmxKnockbackRandomTable[fp->player];
            s32 k;
            volatile s32 k_lim = 0x200;
            for (k = 0; k != k_lim; k++)
            {
                volatile u32 r_tmp = (u32)syUtilsRandIntRange(0x64); u32 r = r_tmp;
                if (r < 60)
                {
                    tbl[k] = (u16)(syUtilsRandIntRange(0x5B) + 45);
                }
                else if (r < 75)
                {
                    tbl[k] = (u16)(syUtilsRandIntRange(0xB5) + 180);
                }
                else if (r < 90)
                {
                    tbl[k] = (u16)syUtilsRandIntRange(0x169);
                }
                else
                {
                    tbl[k] = 0x169;
                }
            }
        }
    }

    // Stamina.stamina_stock_2
    {
        s8 stock = desc->stock_count;
        if (gSCManagerSceneData.scene_curr == 22 && gSCManagerTransferBattleState.game_rules == 5)
        {
            stock = 0;
        }
        fp->stock_count = stock;
    }

    if (fp->pkind != nFTPlayerKindDemo)
    {
        // Stamina.stamina_stock
        s8 stock = desc->stock_count;
        if (gSCManagerSceneData.scene_curr == 22 && gSCManagerTransferBattleState.game_rules == 5)
        {
            stock = 0;
        }
        gSCManagerBattleState->players[fp->player].stock_count = stock;
    }

    // Costumes.force_hi_lo_poly_
    {
        u8 detail = desc->detail;
        u8 sc = gSCManagerSceneData.scene_curr;
        if (sc != 0x3C && sc != 0x3D && (sc < 27 || sc >= 47))
        {
            u32 md = rmxEntryModelDisplay[1];
            if (md != 0)
            {
                detail = (u8)md;
            }
            md = RMX_MAKE_MODEL();
            if (md != 0)
            {
                detail = (u8)md;
            }
        }
        fp->detail_curr = fp->detail_base = detail;
    }

    RMX_MAKE_COSTUME();
    fp->shade = desc->shade;

    fp->shade_color.r = (RMX_MAKE_SHADE().r * RMX_MAKE_SHADE().a) / 0xFF;
    fp->shade_color.g = (RMX_MAKE_SHADE().g * RMX_MAKE_SHADE().a) / 0xFF;
    fp->shade_color.b = (RMX_MAKE_SHADE().b * RMX_MAKE_SHADE().a) / 0xFF;

    // Handicap.use_handicap_
    {
        u8 hc = desc->handicap;
        if ((u8)fp->pkind == 1)
        {
            u32 ov = RMX_MAKE_HANDICAP();
            if (ov != 0)
            {
                hc = (u8)ov;
            }
        }
        fp->handicap = hc;
    }
    fp->level = desc->level;

    fp->card_anim_frame_id = 0;
    fp->unk_ft_0x3C = 0;
    fp->anim_desc.word = 0;

    fp->p_sfx = NULL;
    fp->sfx_id = 0;
    fp->p_voice = NULL;
    fp->voice_id = 0;
    fp->p_loop_sfx = NULL;
    fp->loop_sfx_id = 0;

    fp->effect_joint_array_id = 0;

    fp->is_invisible = FALSE;
    fp->is_shadow_hide = FALSE;

    fp->display_mode = nDBDisplayModeMaster;

    fp->is_muted = FALSE;
    fp->is_events_forward = FALSE;

    fp->proc_status = NULL;

    fp->unk_ft_0x149 = desc->unk_rebirth_0x1C;
    fp->team_order = desc->team_order;
    fp->dl_link = FTDISPLAY_DLLINK_DEFAULT;

    fp->is_magnify_ignore = desc->is_magnify_ignore;

    fp->status_total_tics = 0;

    fp->camera_zoom_frame = attr->camera_zoom;
    fp->camera_zoom_range = 1.0F;

    ((volatile FTStruct *)fp)->is_playertag_bossend = FALSE;
    fp->is_limit_map_bounds = FALSE;

    fp->is_have_translate_scale = (RMX_RT(Vec3f *, attr->translate_scales) != NULL) ? TRUE : FALSE;

    for (i = 0; i < ARRAY_COUNT(fp->joints); i++)
    {
        fp->joints[i] = NULL;
    }
    topn_joint = gcAddDObjForGObj(fighter_gobj, NULL);
    fp->joints[nFTPartsJointTopN] = topn_joint;

    lbCommonInitDObj3Transforms(topn_joint, 0x4B, nGCMatrixKindNull, nGCMatrixKindNull);

    fp->joints[nFTPartsJointTopN]->xobjs[0]->unk05 = desc->unk_rebirth_0x1D;

    lbCommonSetupFighterPartsDObjs
    (
        DObjGetStruct(fighter_gobj),
        RMX_RT(FTCommonPartContainer *, attr->commonparts_container),
        fp->detail_curr,
        &fp->joints[nFTPartsJointCommonStart],
        RMX_RT(u32 *, attr->setup_parts),
        0x4B,
        nGCMatrixKindNull,
        nGCMatrixKindNull,
        fp->costume,
        fp->unk_ft_0x149
    );
    for (i = 0; i < ARRAY_COUNT(fp->joints); i++)
    {
        if (fp->joints[i] != NULL)
        {
            fp->joints[i]->user_data.p = ftManagerGetNextPartsAlloc();

            parts = fp->joints[i]->user_data.p;
            parts->flags = RMX_RT(FTCommonPartContainer *, attr->commonparts_container)->commonparts[fp->detail_curr - nFTPartsDetailStart].flags;
            parts->joint_id = i;

            if (fp->costume != 0)
            {
                if ((RMX_RT(FTAccessPart *, attr->accesspart) != NULL) && (i == RMX_RT(FTAccessPart *, attr->accesspart)->joint_id))
                {
                    accesspart = RMX_RT(FTAccessPart *, attr->accesspart);

                    parts->gobj = gcMakeGObjSPAfter(nGCCommonKindFighterParts, NULL, nGCCommonLinkIDFighterParts, GOBJ_PRIORITY_DEFAULT);

                    gcAddDObjForGObj(parts->gobj, RMX_MAKE_DL());
                    lbCommonAddMObjForFighterPartsDObj(DObjGetStruct(parts->gobj), RMX_MAKE_SUBS(), RMX_MAKE_JOINTS(), NULL, fp->costume);
                }
            }
        }
    }
    for (i = nFTPartsJointCommonStart; i < ARRAY_COUNT(fp->joints); i++)
    {
        if (fp->joints[i] != NULL)
        {
            fp->modelpart_status[i - nFTPartsJointCommonStart].modelpart_id_base =
            fp->modelpart_status[i - nFTPartsJointCommonStart].modelpart_id_curr = (fp->joints[i]->dl != NULL) ? 0 : -1;
        }
    }
    for (i = 0; i < ARRAY_COUNT(fp->texturepart_status); i++)
    {
        fp->texturepart_status[i].texture_id_base = fp->texturepart_status[i].texture_id_curr = 0;
    }
    ftParamSetAnimLocks(fp);

    fp->input.pl.stick_range.x = fp->input.pl.stick_range.y = fp->input.pl.stick_prev.x = fp->input.pl.stick_prev.y = fp->input.cp.stick_range.x = fp->input.cp.stick_range.y = 0;
    fp->input.pl.button_hold = fp->input.pl.button_tap = fp->input.cp.button_inputs = 0;

    fp->input.controller = desc->controller;

    fp->input.button_mask_a = desc->button_mask_a;
    fp->input.button_mask_b = desc->button_mask_b;
    { volatile u16 unused_z = desc->button_mask_z; RMX_MAKE_DEFAULT_Z(); } // DpadControl.dont_set_shield_mask_

    // Joypad.set_taunt_mask_
    {
        u16 taunt = desc->button_mask_l;
        if (RMX_MAKE_TAUNT())
        {
            u32 tm = RMX_MAKE_BUTTON();
            if (RMX_MAKE_HAS_TAUNT())
            {
                taunt = rmxJoypadTauntMaskTable[tm - 1];
            }
        }
        fp->input.button_mask_l = taunt;
    }

    fp->tap_stick_x = fp->tap_stick_y = fp->hold_stick_x = fp->hold_stick_y = FTINPUT_STICKBUFFER_TICS_MAX;

    for (i = 0; i < ARRAY_COUNT(fp->damage_colls); i++)
    {
        if (attr->damage_coll_descs[i].joint_id != -1)
        {
            RMX_MAKE_SHIELD();
            fp->damage_colls[i].hitstatus = nGMHitStatusNormal;
            fp->damage_colls[i].joint_id = attr->damage_coll_descs[i].joint_id;
            fp->damage_colls[i].joint = fp->joints[fp->damage_colls[i].joint_id];
            fp->damage_colls[i].placement = attr->damage_coll_descs[i].placement;
            fp->damage_colls[i].is_grabbable = attr->damage_coll_descs[i].is_grabbable;
            fp->damage_colls[i].offset = attr->damage_coll_descs[i].offset;
            fp->damage_colls[i].size = attr->damage_coll_descs[i].size;

            fp->damage_colls[i].size.x *= 0.5F;
            fp->damage_colls[i].size.y *= 0.5F;
            fp->damage_colls[i].size.z *= 0.5F;
        }
        else fp->damage_colls[i].hitstatus = nGMHitStatusNone;
    }
    fp->coll_data.p_translate = &DObjGetStruct(fighter_gobj)->translate.vec.f;
    fp->coll_data.p_lr = &fp->lr;
    fp->coll_data.map_coll = attr->map_coll;
    fp->coll_data.p_map_coll = &fp->coll_data.map_coll;
    fp->coll_data.cliffcatch_coll = attr->cliffcatch_coll;
    fp->coll_data.ignore_line_id = -1;
    fp->coll_data.update_tic = gMPCollisionUpdateTic;
    fp->coll_data.mask_curr = 0;

    if (fp->pkind != nFTPlayerKindDemo)
    {
        gcAddGObjProcess(fighter_gobj, ftMainProcUpdateInterrupt, nGCProcessKindFunc, 5);
        gcAddGObjProcess(fighter_gobj, ftMainProcPhysicsMapDefault, nGCProcessKindFunc, 4);
        gcAddGObjProcess(fighter_gobj, ftMainProcPhysicsMapCapture, nGCProcessKindFunc, 3);
        gcAddGObjProcess(fighter_gobj, ftMainProcSearchCatch, nGCProcessKindFunc, 2);
        gcAddGObjProcess(fighter_gobj, ftMainProcSearchHitAll, nGCProcessKindFunc, 1);
        gcAddGObjProcess(fighter_gobj, ftMainProcParams, nGCProcessKindFunc, 0);
    }
    else gcAddGObjProcess(fighter_gobj, scSubsysFighterProcUpdate, nGCProcessKindFunc, 5);

    RMX_MAKE_INIT();

    if (fp->pkind == nFTPlayerKindCom)
    {
        ftComputerSetupAll(fighter_gobj);
    }
    if ((fp->pkind == nFTPlayerKindKey) || (fp->pkind == nFTPlayerKindGameKey))
    {
        fp->key.script = NULL;
        fp->key.input_wait = 0;
    }
    switch (fp->pkind)
    {
    case nFTPlayerKindDemo:
        scSubsysFighterSetStatus(fighter_gobj, nFTDemoStatusNull);
        break;

    case nFTPlayerKindKey:
        mpCommonSetFighterWaitOrFall(fighter_gobj);
        break;

    default:
        if (desc->is_skip_entry)
        {
            // Training.set_action_
            if ((s8)gSCManagerSceneData.scene_curr == 0x36)
            {
                u32 *tr = rmxTrainingStructTable[fp->player];
                if ((s32)tr[4] >= 4 && (s32)tr[8] >= 0)
                {
                    ftCommonCliffCatchSetStatus(fighter_gobj);
                }
                else
                {
                    mpCommonSetFighterWaitOrFall(fighter_gobj);
                }
            }
            else
            {
                mpCommonSetFighterWaitOrFall(fighter_gobj);
            }
            ftParamLockPlayerControl(fighter_gobj);
        }
        else
        {
            ftCommonEntrySetStatus(fighter_gobj);
            ftParamLockPlayerControl(fighter_gobj);
        }
        break;
    }
    if ((fp->pkind == nFTPlayerKindMan) || (fp->pkind == nFTPlayerKindCom))
    {
        ftComputerSetFighterDamageDetectSize(fighter_gobj);
    }
    if ((fp->pkind != nFTPlayerKindDemo) && !(desc->is_skip_shadow_setup))
    {
        ftShadowMakeShadow(fighter_gobj);
    }
    return fighter_gobj;
}
