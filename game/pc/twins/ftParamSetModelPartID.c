/* SRD twin of src/remix/hook-parents/ftParamSetModelPartID.c (written by make_twin.py).
 * source-sha256-lf: 2f29ff70ab62ecffa53fe83623b6598ee6d47f77fcc3c1aa85a0cf065736ccba
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamSetModelPartID -> BSR's ftParamSetModelPartID through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamSetModelPartID (vanilla 0x800E8C70, ovl2, ROM 0x064470, 572 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftparam.c, with the one Remix 2.0.1 patch inside it folded in:
//
//   0x800E8D04  KirbyHats.use_extended_special_parts_pause_  (src/KirbyHats.asm:112, fragment 0x8058EB78)
//               `jal`, replaces `addu t5, t4, a3; lw v1, -0x10(t5)` (the modelparts_desc[joint_id - 4] load).
//               Its _swap arm calls KirbyHats.use_extended_special_parts_ (src/KirbyHats.asm:309, 0x8058EDC8; a
//               register-ABI helper: s2 = fp, v0 = desc, v1 = modelpart_id, t0 = continuation) which, when it applies,
//               `jr t0` to _custom (0x8058ED04) and that does `j 0x800E8D38` (back into this function, past the
//               modelpart computation, with t3 = display list and v0 = KirbyHats.temp_special_parts). The helper is
//               folded here too (manifest lists it as a second entry on the same site, as ftMainProcParams does).
//
// Rule 2 scan: the only j/jal in the Remix extension into [0x800E8C70, 0x800E8EAC) is that `j 0x800E8D38` at
// 0x8058ED2C (folded). Values read from the fragment bytes (Remix ROM):
//   a1 (joint_id) == 6: hat joint, _swap. Applies when desc != NULL, fkind KIRBY 0x08 or JKIRBY 0x30 and
//     (u32)modelpart_id >= 0x0F (an added hat). Entry = extended_special_parts + (id - 0x0F) * 0x20:
//     +0x00 base hat id (< 0: no base), +0x04/+0x08/+0x0C hi-poly dl/images/tracks1 offsets, +0x10/+0x14/+0x18
//     lo-poly ones (-1: not overridden), +0x1C custom hat file index (0 / nonzero). Base: copies 4 words from
//     desc + 0x28 * base (+0x14 when detail_curr - 1 != 0) into temp_special_parts. File base =
//     *(*dFTManagerDataFiles[fkind]->p_file_model + 0x1D810 (+4 if file index != 0)). The display list the parent
//     uses is file base + dl offset even when that offset is -1 (asm: the addu sits in the beq delay slot);
//     parts->flags comes from temp_special_parts + 0x10, which nothing writes (0x14 zero bytes in the ROM).
//   a1 == 0x11: gun joint. For KIRBY / JKIRBY with modelpart_status[6 - 4].modelpart_id_base (lb 0x980(fp), the hat joint) one of
//     0x1C 0x2C 0x1A 0x23 0x24 0x22 0x28 0x2E 0x19, desc = *ptr + offset, ptr = gFTDataKirbyModel (0x80131078),
//     or Character.JKIRBY_file_table + 8 (0x804B4CC8, Character.JKIRBY_file_4_ptr) for JKIRBY; offsets
//     0x1D890 0x1D980 0x1D830 0x1D8C0 0x1D8F0 0x1D920 0x1D950 0x1D9B0 0x1D860 in that order.
#include <ft/fighter.h>
#define RMX_MPID_HEADER
#include "rmx.h"

#define RMX_FTKIND_JKIRBY       0x30
#define RMX_HAT_JOINT           6
#define RMX_GUN_JOINT           0x11
#define RMX_HAT_FIRST_ADDED     0x0F
#define RMX_HAT_FILE_PTR_OFF    0x1D810

#ifndef PORT
extern FTData *dFTManagerDataFiles[];
extern void *gFTDataKirbyModel;
extern s32 rmxKirbyHatsExtendedSpecialParts[];      // KirbyHats.extended_special_parts (8 words per added hat)
extern FTModelPart rmxKirbyHatsTempSpecialParts;    // KirbyHats.temp_special_parts (0x14 bytes)
extern void *rmxJKirbyFileTable[];                  // Character.JKIRBY_file_table ([2] = JKIRBY_file_4_ptr)

// KirbyHats.use_extended_special_parts_pause_._check_hat_id: the gun override, 0 when none applies
static u32 rmxHP_ftParamSetModelPartIDGunOffset(s32 hat_id)
{
    if (hat_id == 0x1C) return 0x1D890;     // Marth sword
    if (hat_id == 0x2C) return 0x1D980;     // Roy sword
    if (hat_id == 0x1A) return 0x1D830;     // Wolf gun
    if (hat_id == 0x23) return 0x1D8C0;     // Slippy gun
    if (hat_id == 0x24) return 0x1D8F0;     // Peppy gun
    if (hat_id == 0x22) return 0x1D920;     // Goemon ryo
    if (hat_id == 0x28) return 0x1D950;     // Ebisumaru meat
    if (hat_id == 0x2E) return 0x1D9B0;     // Lanky gun
    if (hat_id == 0x19) return 0x1D860;     // Conker catapult

    return 0;
}

static FTModelPartDesc* rmxHP_ftParamSetModelPartIDGun(FTStruct *fp, FTModelPartDesc *desc)
{
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == RMX_FTKIND_JKIRBY))
    {
        u32 offset = rmxHP_ftParamSetModelPartIDGunOffset(fp->modelpart_status[RMX_HAT_JOINT - nFTPartsJointCommonStart].modelpart_id_base);

        if (offset != 0)
        {
            void *file = (fp->fkind == RMX_FTKIND_JKIRBY) ? rmxJKirbyFileTable[2] : gFTDataKirbyModel;

            return (FTModelPartDesc*)((u8*)file + offset);
        }
    }
    return desc;
}

// KirbyHats.use_extended_special_parts_: fills temp_special_parts, returns the display list (t6), or NULL
// when the vanilla path runs. base_stride (0x28) and ext_file_idx (extended_special_parts + 7) are passed in
// so IDO emits exact fragment offsets (+0x04/+0x08/+0x0C/+0x14) rather than folding into +0x18/+0x1C/+0x20.
static Gfx* rmxHP_ftParamSetModelPartIDExtended(
    FTStruct *fp,
    FTModelPartDesc *desc,
    s32 hat_id,
    FTModelPart *temp,
    u32 base_stride,
    s32 *ext_file_idx
)
{
    s32 *entry;
    s32 *ov;
    sb32 is_lo;
    s32 base;
    u8 *file;
    u32 off;
    u32 ov_off;
    s32 file_idx;
    s32 dl_off;
    s32 mobj_off;
    s32 mat_off;

    if (desc == NULL)
    {
        return NULL;
    }
    if ((fp->fkind != nFTKindKirby) && (fp->fkind != RMX_FTKIND_JKIRBY))
    {
        return NULL;
    }
    if ((u32)hat_id < RMX_HAT_FIRST_ADDED)
    {
        return NULL;
    }
    hat_id -= RMX_HAT_FIRST_ADDED;
    entry = (s32*)((u8*)rmxKirbyHatsExtendedSpecialParts + (hat_id << 5));
    is_lo = ((fp->detail_curr - 1) != 0) ? TRUE : FALSE;
    base = entry[0];

    if (base >= 0)
    {
        FTModelPart *src;

        off = base_stride * (u32)base;

        if (is_lo)
        {
            off += 0x14;
        }
        src = (FTModelPart*)((u8*)desc + off);

        temp->dl = src->dl;
        temp->mobjsubs = src->mobjsubs;
        temp->costume_matanim_joints = src->costume_matanim_joints;
        temp->main_matanim_joints = src->main_matanim_joints;
    }
    file_idx = *(s32*)((u8*)ext_file_idx + (hat_id << 5));
    ov_off = 0;

    if (is_lo)
    {
        ov_off = 12;
    }
    ov = (s32*)((u8*)(entry + 1) + ov_off);

    {
        u8 **file_ptr = (u8**)((u8*)*dFTManagerDataFiles[fp->fkind]->p_file_model + RMX_HAT_FILE_PTR_OFF);

        if (file_idx != 0)
        {
            file_ptr++;
        }
        file = *file_ptr;
    }

    dl_off = ov[0];

    if (dl_off != -1)
    {
        temp->dl = (Gfx*)(file + dl_off);
    }
    mobj_off = ov[1];

    if (mobj_off != -1)
    {
        temp->mobjsubs = (MObjSub**)(file + mobj_off);
    }
    mat_off = ov[2];

    if (mat_off != -1)
    {
        temp->costume_matanim_joints = (AObjEvent32**)(file + mat_off);
    }
    return (Gfx*)(file + dl_off);
}

static Gfx* rmxHP_ftParamSetModelPartIDExtWrap(FTStruct *fp, FTModelPartDesc *desc, s32 hat_id)
{
    return rmxHP_ftParamSetModelPartIDExtended(
        fp, desc, hat_id, &rmxKirbyHatsTempSpecialParts, 0x28, rmxKirbyHatsExtendedSpecialParts + 7
    );
}

// Reverse live-in. Costumes.check_for_custom_costume_._init_image_index (src/Costumes.asm:1552, hooked at 0x800C8CE0
// inside lbCommonAddMObjForFighterPartsDObj) reads the return address its callee saved (0x3C(sp)); when it is
// 0x800E8D7C, the return of vanilla's `jal` at 0x800E8D74 (this parent's modelpart path, also reached by
// KirbyHats _custom), it takes the caller's t2 (= modelpart_id, vanilla `lw t2, 0x68(sp)` at 0x800E8CD8) as
// Costumes.special_part_index, else -1.
// Args: a0 = joint, a1 = mobjsubs, a2 = costume_matanim_joints, a3 = main_matanim_joints,
//       0x10(sp) = modelpart, 0x14(sp) = fp, 0x18(sp) = modelpart_id.
typedef void (*RMXHPAddMObjTail)(
    DObj *joint,
    MObjSub **mobjsubs,
    AObjEvent32 **costume_matanim_joints,
    AObjEvent32 **main_matanim_joints,
    FTModelPart *modelpart
);

static const u32 rmxHPModelPartIDCallCode[] =
{
    0x8FA90010,     // lw      t1, 0x10(sp)        modelpart
    0x8FAA0068,     // lw      t2, 0x68(sp)        modelpart_id (a2 saved in caller arg slot)
    0x8C8B0084,     // lw      t3, 0x84(a0)        parts = ftGetParts(joint)
    0x92080010,     // lbu     t0, 0x10(s0)        fp->costume (s0 = fp)
    0x44880000,     // mtc1    t0, $f0
    0x00000000,     // nop
    0x46800020,     // cvt.s.w $f0, $f0            (f32)fp->costume
    0xE7A00010,     // swc1    $f0, 0x10(sp)       arg 5: costume
    0xAFA90050,     // sw      t1, 0x50(sp)        modelpart (for 0x800E8D7C tail)
    0xAFAB0048,     // sw      t3, 0x48(sp)        parts (for 0x800E8D7C tail)
    0xAFB0005C,     // sw      s0, 0x5C(sp)        fp (for 0x800E8D7C tail)
    0x3C1F800E,     // lui     ra, 0x800E
    0x37FF8D7C,     // ori     ra, ra, 0x8D7C
    0x3C19800C,     // lui     t9, 0x800C
    0x37398CB8,     // ori     t9, t9, 0x8CB8      lbCommonAddMObjForFighterPartsDObj
    0x03200008,     // jr      t9
    0x00000000      // nop
};

#endif
void rmxHP_ftParamSetModelPartID(GObj *fighter_gobj, s32 joint_id, s32 modelpart_id)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTCommonPartContainer *commonparts_container;
    FTModelPartDesc *desc;
    FTModelPart *modelpart;
    FTModelPartStatus *modelpart_status;
    FTParts *parts;
    DObj *joint;
    s32 detail_id;
    AObjEvent32 **costume_matanim_joints;
    MObjSub **mobjsubs;

    modelpart_status = RMX_MPID_STATUS();

    if (fp->joints[joint_id] != NULL)
    {
        if (modelpart_status->modelpart_id_curr != modelpart_id)
        {
            modelpart_status->modelpart_id_curr = modelpart_id;

            gcRemoveMObjAll(fp->joints[joint_id]);

            if (modelpart_id != -1)
            {
                desc = RMX_MPID_DESC();

#ifndef PORT
                if (joint_id == RMX_HAT_JOINT)
                {
                    Gfx *dl = rmxHP_ftParamSetModelPartIDExtWrap(fp, desc, modelpart_id);

                    if (dl != NULL)
                    {
                        modelpart = &rmxKirbyHatsTempSpecialParts;
                        joint = fp->joints[joint_id];

                        joint->dl = dl;
                        ((RMXHPAddMObjTail)rmxHPModelPartIDCallCode)(
                            joint, modelpart->mobjsubs, modelpart->costume_matanim_joints, modelpart->main_matanim_joints,
                            modelpart
                        );
                        return;
                    }
                }
                else
#endif
                if (joint_id == RMX_GUN_JOINT)
                {
                    desc = RMX_MPID_GUN();
                }
                joint = fp->joints[joint_id];
                if (desc != NULL)
                {
                    modelpart = RMX_MPID_PART();

                    joint->dl = RMX_MPID_DL();
                    RMX_MPID_TAIL();
                    return;
                }
                else
                {
                    commonparts_container = RMX_MPID_COMMON();

                    if ((fp->detail_curr == nFTPartsDetailHigh) || (RMX_MPID_LOW_MISSING()))
                    {
                        detail_id = 0;
                    }
                    else detail_id = 1;

                    joint->dl = RMX_MPID_COMMON_DL();

                    if (RMX_MPID_MOBJS() != NULL)
                    {
                        mobjsubs = RMX_MPID_MOBJS_AT();
                    }
                    else mobjsubs = NULL;

                    if (RMX_MPID_COSTUMES() != NULL)
                    {
                        costume_matanim_joints = RMX_MPID_COSTUMES_AT();
                    }
                    else costume_matanim_joints = NULL;

                    lbCommonAddMObjForFighterPartsDObj(joint, mobjsubs, costume_matanim_joints, NULL, fp->costume);

                    parts = ftGetParts(joint);
                    parts->flags = commonparts_container->commonparts[detail_id].flags;
                }
            }
            else fp->joints[joint_id]->dl = NULL;

            fp->is_modelpart_modify = TRUE;
        }
    }
}
