/* SRD twin of pc/units/rmxSizeArwingUpdateRoutineUpdate.c (T9-4, Size.arwing.update_routine_._update).
 * source-sha256-lf: 2c392d861584dc5fc5b36405c1fbf81152fdf85312cd8247cb37ea58a7ef831a
 * PC seam: efmanager.c:efManagerFoxEntryArwingProcUpdate. */
// SRD callee unit (make_callee.py): Size.arwing.update_routine_._update (0x80506478), rmxSizeArwingUpdateRoutineUpdate from src/remix/verified/bulk321_size.c.
// C entry only. The PC caller supplies the register arguments directly.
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
extern void efManagerFoxEntryArwingProcUpdate(GObj* gobj);
RMX_HOME_DECL(f32, multiplier_table);
void rmxSizeArwingUpdateRoutineUpdate(GObj* arg0)
{
    GObj* temp_a0 = arg0;
    void* t4;
    void* t3;
    f32* t8;
    FTStruct* t7;
    f32 f0;
    f32 f2;
    f32 f4;
    f32 f6;

    RMX_ARWING_ANIM(temp_a0);
    t4 = *(void**)(RMX_AT(temp_a0, 0x74, obj));
    t3 = *(void**)(RMX_AT(RMX_CAST(DObj, t4), 0x10, child));
    t8 = RMX_HOME_PTR(f32, multiplier_table);
    t7 = RMX_ARWING_OWNER(temp_a0);
    t8 = (f32*)((u8*)t8 + ((u32)*(u8*)(RMX_AT(t7, 0xD, player)) << 2));
    f6 = *t8;
    f0 = *(f32*)(RMX_AT(RMX_CAST(DObj, t3), 0x40, scale.vec.f.x));
    f0 *= f6;
    f2 = *(f32*)(RMX_AT(RMX_CAST(DObj, t3), 0x44, scale.vec.f.y));
    f2 *= f6;
    f4 = *(f32*)(RMX_AT(RMX_CAST(DObj, t3), 0x48, scale.vec.f.z));
    f4 *= f6;
    *(f32*)(RMX_AT(RMX_CAST(DObj, t3), 0x40, scale.vec.f.x)) = f0;
    *(f32*)(RMX_AT(RMX_CAST(DObj, t3), 0x44, scale.vec.f.y)) = f2;
    *(f32*)(RMX_AT(RMX_CAST(DObj, t3), 0x48, scale.vec.f.z)) = f4;
}
