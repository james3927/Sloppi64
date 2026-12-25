/* Host representations used by the verified ftMainSetStatus control flow. */
#ifndef SRD_RMX_STATUS_H
#define SRD_RMX_STATUS_H
#include <wp/weapon.h>
#include <it/item.h>
#include <gr/ground.h>
#include <ft/ftremix/ftremixhooks.h>
#include <ft/ftremix/ftremixcommand.h>
#include <ft/ftremix/ftremixstaminaaction.h>
#include <ft/ftremix/ftremixmagichat.h>
#include <ft/ftremix/ftremixtwelvecbdefeated.h>
#include <ft/ftremix/ftremixtestlog.h>
#include <ft/ftremix/sonic/ftremixsonicclassic.h>
#include <it/itremix/itremixfranklinbadge.h>
#include "fighter_registry.h"

extern FTStatusDesc dFTCommonNullStatusDescs[];
extern FTStatusDesc dFTCommonActionStatusDescs[];
extern void ftMainAddHiddenPartID(FTStruct *fp, s32 hiddenpart_id);
extern void ftMainEjectHiddenPartID(FTStruct *fp, s32 hiddenpart_id);

static void srdStatusRegisteredBounds(FTStruct *fp, FTAttributes *attr, s32 next)
{
    float top = 0, center = 0;
    if (port_fighter_ecb_override(fp->fkind, fp, next, &top, &center))
    {
        attr->map_coll.top = top;
        attr->map_coll.center = center;
    }
}

/* The engine keeps Kirby's own action slots in the Kirby table. Only
 * extensions to that table use the copied fighter's status descriptors. */
static FTStatusDesc *srdStatusSpecialTable(FTStruct *fp, s32 status_id)
{
    s32 kind = port_kirby_get_copy_special_fkind();
    if (fp->fkind == nFTKindKirby)
    {
        if (status_id - nFTCommonStatusSpecialStart < port_fighter_special_descs_count(nFTKindKirby))
            kind = fp->fkind;
        else if (kind < 0 && fp->passive_vars.kirby.copy_id >= nFTKindEnumCount)
            kind = fp->passive_vars.kirby.copy_id;
    }
    return port_fighter_special_descs(kind < 0 ? fp->fkind : kind);
}

/* A synthetic fighter may inherit hidden joint flags when its parent's
 * animations are loaded. Entry placeholders do not have those joints. */
static void srdStatusHiddenJoints(FTStruct *fp, FTStatusDesc *desc, FTMotionDescArray *array, s32 motion)
{
    if (desc && desc->proc_update == ftCommonEntryNullProcUpdate && !desc->proc_physics)
    {
        fp->anim_desc.flags.is_use_xrotn_joint = FALSE;
        fp->anim_desc.flags.is_use_transn_joint = FALSE;
        fp->anim_desc.flags.is_use_yrotn_joint = FALSE;
    }
    if (array == fp->data->mainmotion)
        fp->anim_desc.word &= ~ftPortSynthParentHiddenJointFlags(fp, motion);
}

static void srdStatusCharge(FTStruct *fp)
{
#ifdef SRD_OVERRIDE_rmxChargeSmashStart
    extern void rmxChargeSmashStart(FTStruct *);
    rmxChargeSmashStart(fp);
#else
    ftRemixChargeSmashLogic(fp->fighter_gobj);
#endif
}

/* Marina's ThrownDK files (0x10B4/0x10B5) are not under reloc_animations/FT, so the host gives them the fighter
 * figatree u16 fixup only once they are marked, as BSR's ftRemixMainGetAnimFileID does. Unmarked, the thrown victim's
 * pose and position diverged (ship gate cluster B: Marina throws of Falcon and Sheik). */
static u32 srdStatusMarinaThrownFile(u32 anim_file_id)
{
    extern void portRelocMarkFighterFigatreeFile(unsigned int file_id);

    if ((anim_file_id == 0x10B4) || (anim_file_id == 0x10B5))
    {
        portRelocMarkFighterFigatreeFile(anim_file_id);
    }
    return anim_file_id;
}
#endif
