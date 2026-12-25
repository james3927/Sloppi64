/* SRD twin of src/remix/hook-parents/ftCommonItemShootAirSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 2b0628e9092710dd77981e1d48171638f5559672de756b606b71923c46ecad5d
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonItemShootAirSetStatus -> BSR's ftCommonItemShootAirSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ssb_types.h>
#include <ft/fighter.h>
#include <it/item.h>
#include "rmx.h"

#define RMX_ITEM_GOLDEN_GUN 0x35

void rmxHP_ftCommonItemShootAirSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    ITStruct *ip = itGetStruct(fp->item_gobj);
    s32 status_id;
    f32 speed = 1.0F;
    void (*proc_accessory)(GObj *);

    switch (ip->kind)
    {
    case RMX_ITEM_GOLDEN_GUN:
        speed = 0.5F;
        /* Fall through to the Ray Gun's aerial action. */
    case nITKindLGun:
        status_id = nFTCommonStatusLGunShootAir;
        proc_accessory = ftCommonLGunShootProcAccessory;
        break;

    case nITKindFFlower:
        status_id = nFTCommonStatusFireFlowerShootAir;
        proc_accessory = ftCommonFireFlowerShootProcAccessory;
        break;

    default:
        return;
    }

    fp->motion_vars.flags.flag0 = 0;
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, speed, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
    fp->proc_accessory = proc_accessory;
    ftPhysicsClampAirVelXMax(fp);
    ftCommonFireFlowerShootInitStatusVars(fp);
}
