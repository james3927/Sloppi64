/* SRD twin of src/remix/callee/rmxItemWaddleDeeMinionNullMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 426d8ccca05957fb6d78f7e657fa2a623aea7e9db767948ae86c38a8387d9a60
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.WaddleDee.minion_null_main_ (0x8044B9D8), rmxItemWaddleDeeMinionNullMain from src/remix/verified/mvp_waddledee_minion_null_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
#include <it/itremix/itremixwaddledee.h>
#include <it/itmap.h>
#include <mp/mpprocess.h>
#include <gm/gmcollision.h>
#include <stddef.h>
#endif
#include "rmx.h"
#ifdef PORT
extern void itRemixWaddleDeeThrowInitial(GObj *, GObj *);
#endif
sb32 rmxItemWaddleDeeMinionNullMain(GObj *item_gobj)
{
    ITStruct *ip = item_gobj->user_data.p;
    s16 state = *(s16 *)RMX_AT(ip, 0x33E, multi);

    if (state == 0)
    {
        DObj *dobj = *(DObj **)(RMX_AT(item_gobj, 0x74, obj));
        Vec3f *pos = (Vec3f *)RMX_AT(dobj, 0x1C, translate.vec.f);
        GObj *owner;
        FTStruct *fp;
        DObj *joint;

        if ((*(u32 *)RMX_AT(ip, 0x2C0, lifetime) & 3U) == 0)
        {
            MObj *mobj = *(MObj **)RMX_AT(dobj, 0x80, mobj);
#ifdef PORT
            if (mobj->texture_id_curr == 0)
#else
            if (*(u32 *)RMX_AT(mobj, 0x80, texture_id_curr) == 0)
#endif
            {
                *(u16 *)RMX_AT(mobj, 0x80, texture_id_curr) = 1;
            }
            else
            {
                *(u16 *)RMX_AT(mobj, 0x80, texture_id_curr) = 0;
            }
        }

        owner = *(GObj **)RMX_AT(ip, 8, owner_gobj);
        fp = owner->user_data.p;
        joint = *(DObj **)RMX_AT(fp, 0x910, joints[10]);

        pos->x = 144.0F;
        pos->y = 0.0F;
        pos->z = 0.0F;
        gmCollisionGetFighterPartsWorldPosition(joint, pos);

        dobj = *(DObj **)(RMX_AT(item_gobj, 0x74, obj));
        *(u32 *)RMX_AT(dobj, 0x38, rotate.vec.f.z) = 0;
        *(u32 *)RMX_SX(ip, 0x1CC, item_vars, offsetof(ITRemixWaddleDeeVars, rotation_direction)) = 0;
    }
    else if (state == -1)
    {
        *(u32 *)RMX_AT(ip, 0xC, kind) = 0x1C;
        return TRUE;
    }
    else
    {
        ((void (*)(GObj *, GObj *))RMX_VS(0x8044BAC8, itRemixWaddleDeeThrowInitial))(item_gobj, *(GObj **)RMX_AT(ip, 8, owner_gobj));
        ((void (*)(GObj *))RMX_VS(0x8044CB04, itRemixWaddleDeeRemoveMinionCheck))(item_gobj);
    }

    *(s32 *)RMX_AT(ip, 0x2C0, lifetime) += 1;
    return FALSE;
}
