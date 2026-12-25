/* SRD twin of pc/callee/rmxWolfUSPMain2SlashGraphics.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 009dfb4683619e165efcca6ee021e80b90bd0b53f6701ae540d3e1348e5ad5fe
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WolfUSP.main_2._wolf_slash_graphics (0x80554870), rmxWolfUSPMain2SlashGraphics from src/remix/verified/turbo_wolf_usp_main_2.c.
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
#ifdef PORT
#include <ef/efmanager.h>
#include <if/ifremixannouncer.h>
#ifdef SRD_OVERRIDE_srdAnnounceSlash
extern void srdAnnounceSlash(void);
#endif

/* Keep the incoming state for the caller's special-fall interrupt decision.
 * The shared effect constructor owns the character descriptor and joint. */
u32 rmxWolfUSPMain2SlashGraphics(FTStruct *fp)
{
    GObj *fighter_gobj = fp->fighter_gobj;
    u32 flag0 = fp->motion_vars.flags.flag0;

    if (flag0 == 0)
    {
#ifdef SRD_OVERRIDE_srdAnnounceSlash
        srdAnnounceSlash();
#else
        if (ifRemixAnnouncerIsActive())
        {
            ifRemixAnnouncerPlayCall(nIFRemixAnnouncerCallSlash);
        }
#endif
        efManagerCaptainFalconPunchMakeEffect(fighter_gobj);
        fp->is_effect_attach = TRUE;
        fp->motion_vars.flags.flag0 = 1;
    }
    if (flag0 == 2)
    {
        ftParamProcStopEffect(fighter_gobj);
    }
    return flag0;
}
#else
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))

static GObj *rmxWolfMakeSlashEffect(GObj *fighter_gobj, FTStruct *fp)
{
    GObj *effect_gobj;
    u8 *ep;
    u8 *dobj;
    s32 fkind = RMX_AM(RMX_FP_S32, fp, 0x08, fkind);
    void *anim_struct;

    if (fkind == 0x37)
    {
        anim_struct = (void *)0x8053B430;
    }
    else
    {
        ((void (*)(void))0x80510934)();
        anim_struct = (void *)RMX_VS(0x8012E2EC, dEFManagerCaptainFalconPunchEffectDesc);
    }

    effect_gobj = efManagerMakeEffectForce(anim_struct);
    if (effect_gobj == NULL)
    {
        return NULL;
    }

    ep = (u8 *)effect_gobj->user_data.p;
    *(GObj **)(ep + 0x04) = fighter_gobj;

    dobj = (u8 *)effect_gobj->obj;
    *(void **)(dobj + 0x84) = (fkind == 0x37) ? RMX_AM(RMX_FP_PTR, fp, 0x928, joints[16]) : RMX_AM(RMX_FP_PTR, fp, 0x960, joints[30]);
    *(f32 *)(dobj + 0x34) = (f32)RMX_AM(RMX_FP_S32, fp, 0x44, lr) * (*(f32 *)0x801309F0);

    return effect_gobj;
}

s32 rmxWolfUSPMain2SlashGraphics(FTStruct *fp)
{
    GObj *fighter_gobj = (GObj *)RMX_AM(RMX_FP_PTR, fp, 0x04, fighter_gobj);
    s32 flag0 = RMX_AM(RMX_FP_S32, fp, 0x17C, motion_vars.flags.flag0);

    if (flag0 == 0)
    {
        ((void (*)(GObj *))0x8051080C)(fighter_gobj);
        rmxWolfMakeSlashEffect(fighter_gobj, fp);
        *((u8 *)fp + 0x18F) |= 0x10;
        *((u8 *)fp + 0x17C) = 1;
    }

    if (flag0 == 2)
    {
        ftParamProcStopEffect(fighter_gobj);
    }

    return flag0;
}
#endif
