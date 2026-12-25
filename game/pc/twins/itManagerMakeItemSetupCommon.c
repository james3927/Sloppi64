/* SRD twin of src/remix/hook-parents/itManagerMakeItemSetupCommon.c (written by make_twin.py).
 * source-sha256-lf: f358ccce3447e0042ab1517a4223264ba91fa9e5451b6f0f5fe7084cb3fade88
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_itManagerMakeItemSetupCommon -> BSR's itManagerMakeItemSetupCommon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: itManagerMakeItemSetupCommon (vanilla 0x8016EA78, ovl3, ROM 0x0E94B8, 136 bytes).
// Folded Remix 2.0.1 patches:
//   0x8016EA84  Item.extend_item_spawn_ (0x80444EB0, 36 B): dispatches index >= 0x2D via Item.extended_item_spawn_table.
//   0x8016EAC8  Item.extend_item_spawn_gfx_ (0x80444ED4, 48 B): checks Item.spawn_gfx_table[kind - 0x2D] for custom items.
//   0x8016EAD8  Item.skip_item_spawn_gfx_ (0x80453960, 48 B): skips efManagerItemSpawnSwirlMakeEffect when flag != 0.
// Note: custom item spawn routines (e.g. 0x80446B50) read caller's index from 0x24(sp) of vanilla's 0x20 frame,
// so rmxHP_itManagerMakeItemSetupCommon keeps exact 0x20 frame with index (a1) spilled at 0x24(sp).
#include <it/item.h>
#include <wp/weapon.h>
#include <ft/fighter.h>
#include <gr/ground.h>
#include <sc/scene.h>
#include <lb/library.h>
#include <reloc_data.h>
#include "rmx.h"

typedef GObj* (*ITProcMake)(GObj*, Vec3f*, Vec3f*, u32);
extern ITProcMake dITManagerProcMakeList[];
extern ITProcMake RMX_XN(rmxExtendedItemSpawnTable)[];
extern u8 rmxItemSpawnGfxTable[];

static ITProcMake rmxHP_itGetMakeFn(s32 index)
{
    if ((u32)index < 0x2DU)
    {
        return dITManagerProcMakeList[index];
    }
    else
    {
        volatile s32 ext_i = index - 0x2D;
        return RMX_CUSTOM_MAKER(ext_i);
    }
}

static void rmxHP_itPostSpawn(GObj *item_gobj, s32 index, Vec3f *pos)
{
    ITStruct *ip = itGetStruct(item_gobj);
    sb32 show_gfx;

    if ((u32)ip->kind < 0x2DU)
    {
        ITProcMake *slot;
        if ((u32)index < 0x2DU)
        {
            slot = &dITManagerProcMakeList[index];
        }
        else
        {
            volatile s32 ext_i2 = index - 0x2D;
            slot = RMX_CUSTOM_SLOT(ext_i2);
        }
        show_gfx = (slot < &dITManagerProcMakeList[nITKindCommonEnd + 1]);
    }
    else
    {
        volatile s32 gfx_i = ip->kind - 0x2D;
        show_gfx = rmxItemSpawnGfxTable[gfx_i];
    }
    if (show_gfx != FALSE)
    {
        if (RMX_SKIP_SPAWN_GFX() == 0)
        {
            efManagerItemSpawnSwirlMakeEffect(pos);
        }
        itMainSetAppearSpin(item_gobj, FALSE);
    }
}

GObj* rmxHP_itManagerMakeItemSetupCommon(GObj *parent_gobj, s32 index, Vec3f *pos, Vec3f *vel, u32 spawn_flags)
{
    GObj *item_gobj;

    item_gobj = rmxHP_itGetMakeFn(index)(parent_gobj, pos, vel, spawn_flags);

    if (item_gobj != NULL)
    {
        rmxHP_itPostSpawn(item_gobj, index, pos);
    }
    return item_gobj;
}

