/* SRD twin of src/remix/hook-parents/ftCommonItemShootSetStatus.c (written by make_twin.py).
 * source-sha256-lf: db1481264a8d46cce72777c33cdd9e0d5d971b1298e57628f473e92558bc325f
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonItemShootSetStatus -> BSR's ftCommonItemShootSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonItemShootSetStatus
#include <ft/fighter.h>
#include <it/item.h>
#include "rmx.h"

void rmxHP_ftCommonItemShootSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    ITStruct *ip = itGetStruct(fp->item_gobj);
    s32 status_id;
    void (*proc_accessory)(GObj*);

    switch (ip->kind)
    {
    case nITKindLGun:
        status_id = nFTCommonStatusLGunShoot;
        proc_accessory = ftCommonLGunShootProcAccessory;
        break;

    case nITKindFFlower:
        status_id = nFTCommonStatusFireFlowerShoot;
        proc_accessory = ftCommonFireFlowerShootProcAccessory;
        break;

    case 0x35:
        status_id = nFTCommonStatusLGunShoot;
        proc_accessory = ftCommonLGunShootProcAccessory;
        break;
    }
    fp->motion_vars.flags.flag0 = 0;

    if (ip->kind == 0x35)
    {
        ftMainSetStatus(fighter_gobj, status_id, 0.0F, 0.5F, FTSTATUS_PRESERVE_NONE);
    }
    else
    {
        ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    }
    ftMainPlayAnimEventsAll(fighter_gobj);

    fp->proc_accessory = proc_accessory;

    ftCommonFireFlowerShootInitStatusVars(fp);
}
