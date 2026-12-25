/* SRD twin of src/remix/callee/rmxGoemonUSPGroundInitial.c (callee twin, written by make_callee.py).
 * source-sha256-lf: bb183046d386d7612a6db938252cea7cd30f1065388c5c83e6bf248dd6fcc79d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#undef rmxGoemonUSPAirInitial  /* this copy belongs to the ground entry */
#define rmxGoemonUSPAirInitial srd_pull_rmxGoemonUSPGroundInitial_rmxGoemonUSPAirInitial
#define rmxGoemonUSPGoemonOnHitSubroutineEstablishment srd_pull_rmxGoemonUSPGroundInitial_rmxGoemonUSPGoemonOnHitSubroutineEstablishment
#define rmxGoemonUSPAttachCloud srd_pull_rmxGoemonUSPGroundInitial_rmxGoemonUSPAttachCloud
#endif
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): GoemonUSP.ground_initial_ (0x80571280), rmxGoemonUSPGroundInitial from src/remix/verified/bulk062_goemonusp.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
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
#ifdef PORT
#include <it/itremix/itremixcloud.h>
#endif
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
extern void rmxGoemonUSPAirInitial(GObj *volatile gobj);
/* o32 returns the cloud in v0 and leaves v1 live for GoemonUSP.air_initial_.
 * BSR's cloud spawner owns the item descriptor and returns a native GObj *.
 * Its USP status initializer preserves bits 2..0 of the packed 0x18D byte.
 * Do not construct a pointer out of half a u64 on the little-endian host. */
#ifdef PORT
typedef struct { GObj *item; u32 flags; } GoemonCloudResult;
#define GOEMON_CLOUD_ITEM(r) ((r).item)
#define GOEMON_CLOUD_FLAGS(r) ((r).flags)
#define GOEMON_CLOUD_STAGE(g, info, pos, vel) rmxItemCloudStageSetting(g, pos, vel)
static GoemonCloudResult rmxItemCloudStageSetting(GObj *gobj, Vec3f *pos, Vec3f *offset)
{
    GoemonCloudResult result;

    result.item = itRemixCloudMakeItem(gobj, pos, offset, 0);
    result.flags = RMX_BR(u8, ftGetStruct(gobj), 0x18D);
    return result;
}
#else
typedef u64 GoemonCloudResult;
#define GOEMON_CLOUD_ITEM(r) ((GObj *)*(volatile u32 *)&(r))
#define GOEMON_CLOUD_FLAGS(r) ((u32)(r))
#define GOEMON_CLOUD_STAGE(g, info, pos, vel) rmxItemCloudStageSetting(g, info, pos, vel)
extern u64 rmxItemCloudStageSetting(GObj *gobj, u8 *item_info, Vec3f *pos, Vec3f *offset);
extern u8 Item_Cloud_item_info_array[];
#endif
extern void rmxGoemonUSPGoemonOnHitSubroutineEstablishment(FTStruct *fp);
extern GoemonCloudResult rmxGoemonUSPAttachCloud(GObj *volatile gobj);
extern void goemon_on_hit_subroutine_(GObj *gobj); RMX_XL(goemon_on_hit_subroutine_, ftRemixGoemonUSPOnHit)
extern void ftSamusSpecialNGetChargeShotPosition(FTStruct *fp, Vec3f *pos);
#ifndef PORT  /* rmx_pc_decls.h declares it for the PC */
extern void RMX_XN(func_800269C0_275C0)(u32 sfx_id);
#endif
extern u8 Size_item_render_routine_[]; RMX_XL(Size_item_render_routine_, ftRemixGoemonUSPCloudProcDisplay)
#define RMX_GOEMON_F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_GOEMON_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
void rmxGoemonUSPGroundInitial(GObj *volatile gobj)
{
    FTStruct *fp;
    volatile s32 frame_pad[4];

    /* Keep the original 0x28-byte frame with a stack-resident argument. */
    (void)frame_pad[0];
    fp = *(void **)RMX_AT(gobj, 0x84, user_data.p);
    RMX_AM(RMX_FP_U32, fp, 0x4C, physics.vel_air.y) = 0x42A00000;
    mpCommonSetFighterAir(fp);
    rmxGoemonUSPAirInitial(gobj);
}
void rmxGoemonUSPAirInitial(GObj *volatile gobj)
{
    FTStruct *fp;
    f32 vel_y;
    volatile GoemonCloudResult cloud_result;

    /* The saved return pair supplies the local space for the 0x28 frame.
     * The explicit fifth argument to SetStatus occupies 0x10(sp). */
    ftMainSetStatus(gobj, 0xDF, 0.0F, 1.0F, 0);
    ftMainPlayAnimEventsAll(gobj);
    cloud_result = rmxGoemonUSPAttachCloud(gobj);
    rmxGoemonUSPGoemonOnHitSubroutineEstablishment(*(void **)RMX_AT(gobj, 0x84, user_data.p));

    fp = *(void **)RMX_AT(gobj, 0x84, user_data.p);
    vel_y = RMX_AM(RMX_GOEMON_F32, fp, 0x4C, physics.vel_air.y) * 0.375F; /* Exact 0x3EC00000. */
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
    RMX_AM(RMX_FP_S32, fp, 0x180, motion_vars.flags.flag1) = 1;
    RMX_AM(RMX_FP_S32, fp, 0x184, motion_vars.flags.flag2) = 0;
    *(s32 *)RMX_SX(fp, 0xB18, status_vars, 0) = 0;
    RMX_BW(u8, fp, 0x18D, GOEMON_CLOUD_FLAGS(cloud_result) & 7);
    RMX_AM(RMX_GOEMON_U8, fp, 0x148, jumps_used) = fp->attr->jumps_max;
    RMX_AM(RMX_GOEMON_F32, fp, 0x4C, physics.vel_air.y) = vel_y;
    func_800269C0_275C0(0x500);
}
void rmxGoemonUSPGoemonOnHitSubroutineEstablishment(FTStruct *fp)
{
    *(void **)RMX_AT(fp, 0x9EC, proc_damage) = (void *)goemon_on_hit_subroutine_;
    *(GObj **)RMX_SX(fp, 0xB20, status_vars, 8) = NULL;
    RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0) = 0;
}
GoemonCloudResult rmxGoemonUSPAttachCloud(GObj *volatile gobj)
{
    FTStruct *fp;
    Vec3f pos;
    Vec3f offset;
    GObj *item;
    volatile GoemonCloudResult cloud_result;
    volatile s32 frame_pad[6];

    /* Pad the two vectors and saved return pair to the original 0x50 frame.
     * fp is the sole pointer that must survive calls in a saved register. */
    (void)frame_pad[0];
    fp = *(void **)RMX_AT(gobj, 0x84, user_data.p);
    *(void **)RMX_AT(fp, 0x9EC, proc_damage) = (void *)goemon_on_hit_subroutine_;
    ftSamusSpecialNGetChargeShotPosition(fp, &pos);

    (void)gobj;
    (void)*(void *volatile *)RMX_AT(gobj, 0x84, user_data.p);
    offset.x = 0.0F;
    offset.y = 0.0F;
    offset.z = 0.0F;
    cloud_result = GOEMON_CLOUD_STAGE(gobj, Item_Cloud_item_info_array, &pos, &offset);
    item = GOEMON_CLOUD_ITEM(cloud_result);
    if (item != NULL)
    {
        *(void **)RMX_AT(item, 0x2C, proc_display) = Size_item_render_routine_;
    }
    *(GObj **)RMX_SX(fp, 0xB20, status_vars, 8) = item;
    return cloud_result;
}
