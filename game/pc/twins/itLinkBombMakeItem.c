/* SRD twin of src/remix/hook-parents/itLinkBombMakeItem.c (written by make_twin.py).
 * source-sha256-lf: c06b7fbddd238cbca962389689c800cb4c0cf9b7f1a28a9c6862c46a80001f62
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_itLinkBombMakeItem -> BSR's itLinkBombMakeItem through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: itLinkBombMakeItem (vanilla 0x801865A0, ovl3, ROM 0x100FE0, 192 bytes).
// Folded Remix 2.0.1 patches (src/linkshared.asm:288):
//   0x801865BC  LinkShared.create_bomb_ (0x8053AD50, 112 B): selects bomb ITDesc by owner fkind (YLINK/ELINK/JLINK/default).
//   0x801865D4  LinkShared.create_bomb_.save_character_id_ (0x8053ADC0, 52 B): saves owner fkind at ip+0x100; YLINK clears ip+0x1D0 and sets proc_dead.
//   0x801865DC  LinkShared.create_bomb_.render_routine_ (0x8053ADF4, 24 B): uses XObj kind 0x48 instead of 0x2E for YLINK.
#include <ft/fighter.h>
#include <it/item.h>
#include <sys/obj.h>
#include "rmx.h"

extern ITDesc dItLinkBombItemDesc;
extern GObj *itManagerMakeItem(GObj *parent_gobj, ITDesc *item_desc, Vec3f *pos, Vec3f *vel, u32 flags);
extern void itMainSetFighterHold(GObj *item_gobj, GObj *fighter_gobj);

extern ITDesc rmxYLinkBombDesc;
extern ITDesc rmxELinkBombDesc;
extern ITDesc rmxJLinkBombDesc;
extern sb32 rmxYLinkBombchuBlastZone(GObj *item_gobj);

GObj *rmxHP_itLinkBombMakeItem(GObj *fighter_gobj, Vec3f *pos, Vec3f *vel)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 fkind = fp->fkind;
    ITDesc *desc;
    GObj *item_gobj;
    DObj *dobj;
    ITStruct *ip;

    if (fkind == 0x1F)
    {
        desc = &rmxYLinkBombDesc;
    }
    else if (fkind == 0x23)
    {
        desc = &rmxELinkBombDesc;
    }
    else if (fkind == 0x27)
    {
        desc = &rmxJLinkBombDesc;
    }
    else
    {
        desc = &dItLinkBombItemDesc;
    }

    item_gobj = itManagerMakeItem(fighter_gobj, desc, pos, vel, ITEM_FLAG_PARENT_FIGHTER);

    if (item_gobj != NULL)
    {
        ip = itGetStruct(item_gobj);
        *(s32 *)(RMX_AT(ip, 0x100, coll_data.cliff_id)) = fkind;

        if (fkind == 0x1F)
        {
            RMX_BOMBCHU_CLEAR(ip, 0x1D0);
            ip->proc_dead = rmxYLinkBombchuBlastZone;
        }

        dobj = DObjGetStruct(item_gobj);

        if (fkind == 0x1F)
        {
            gcAddXObjForDObjFixed(dobj, 0x48, 0);
        }
        else
        {
            gcAddXObjForDObjFixed(dobj, 0x2E, 0);
        }
        gcAddXObjForDObjFixed(dobj->child, 0x2E, 0);

        ip->multi = 0;

        ip->lifetime = ITLINKBOMB_LIFETIME;

        ip->item_vars.linkbomb.scale_id = 0;
        ip->item_vars.linkbomb.scale_int = ITLINKBOMB_SCALE_INT;

        ip->attack_coll.can_rehit_shield = TRUE;

        ip->physics.vel_air.x = ip->physics.vel_air.y = ip->physics.vel_air.z = 0.0F;

        itMainSetFighterHold(item_gobj, fighter_gobj);
    }
    return item_gobj;
}
