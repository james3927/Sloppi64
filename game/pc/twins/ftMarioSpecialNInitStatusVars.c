/* SRD twin of src/remix/hook-parents/ftMarioSpecialNInitStatusVars.c (written by make_twin.py).
 * source-sha256-lf: 89e6ed2f3b5595130a331b19d3579b21f679cc89385967292853a11fc8dd9638
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftMarioSpecialNInitStatusVars -> BSR's ftMarioSpecialNInitStatusVars through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftMarioSpecialNInitStatusVars (0x80155FFC). Folds Fireball.Capsule.load_capsule_subroutine_ (site 0x80156000, fragment 0x80536C78).
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <sc/scene.h>
#include "rmx.h"

extern void ftMarioSpecialNProcAccessory(GObj *fighter_gobj);

extern void ftKirbyCopyMarioSpecialNProcAccessory(GObj *fighter_gobj);
RMX_CAPSULE_DECL();  // Fireball.Capsule.capsule_subroutine_

// 0x80155FFC
void rmxHP_ftMarioSpecialNInitStatusVars(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    void (*proc)(GObj*);
    s32 id;

    fp->motion_vars.flags.flag0 = FALSE;

    // Fireball.Capsule.load_capsule_subroutine_: Kirby and J Kirby use the copy routine; Dr. Mario (0x20) and id 0x4B
    // throw capsules
    proc = ftMarioSpecialNProcAccessory;
    id = RMX_IF(fp, fkind, 3, fkind, 0);

    if ((id == 8) || (id == 0x30))
    {
        proc = ftKirbyCopyMarioSpecialNProcAccessory;
        id = fp->passive_vars.kirby.copy_id;
    }
    if ((id == 0x4B) || (id == 0x20))
    {
        RMX_CAPSULE_ARM(proc);
    }
    fp->proc_accessory = proc;
}
