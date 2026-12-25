/* SRD twin of pc/callee/rmxWolfUSPMain2.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a3f3c1ece67ed0374b9a52bf95a97a55635d74ce39d5669b816ea1ddfb5bf289
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): WolfUSP.main_2 (0x80554804), rmxWolfUSPMain2 from src/remix/verified/wolf_usp_main_2.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH21_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ef/efmanager.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#define WOLF_USP_LANDING_FSM               0.25F/* 0x3E800000 (WolfSpecial.asm:851, 884) */
#ifdef PORT
#include <if/ifremixannouncer.h>
static void rmxPokemonAnnouncerSlashAnnouncement(void)
{
    if (ifRemixAnnouncerIsActive())
    {
        ifRemixAnnouncerPlayCall(nIFRemixAnnouncerCallSlash);
    }
}
#else
extern void rmxPokemonAnnouncerSlashAnnouncement(void);
#endif
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH21_H_ */
#if defined(PORT) && defined(SRD_OVERRIDE_ftRemixWolfSpecialUSlashGraphics)
extern u32 rmxWolfUSPMain2SlashGraphics(FTStruct *fp);
#else
static void rmxWolfUSPSlashGraphics(GObj *fighter_gobj, FTStruct *fp)
{
    s32 flag0 = fp->motion_vars.flags.flag0;

    if (flag0 == 0)
    {
        rmxPokemonAnnouncerSlashAnnouncement();
        efManagerCaptainFalconPunchMakeEffect(fighter_gobj);
        fp->is_effect_attach = TRUE;
        RMX_IX(fp, 0x17C, motion_vars.flags.flag0, 0) = 1;
    }
    if (flag0 == 2)
    {
        ftParamProcStopEffect(fighter_gobj);
    }
}
#endif
void rmxWolfUSPMain2(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
#if defined(PORT) && defined(SRD_OVERRIDE_ftRemixWolfSpecialUSlashGraphics)
    s32 flag0 = rmxWolfUSPMain2SlashGraphics(fp);
#else
    s32 flag0 = fp->motion_vars.flags.flag0;

    /* 1. Slash visual effect and audio trigger */
    rmxWolfUSPSlashGraphics(fighter_gobj, fp);
#endif

    /* 2. Transition to Special Fall upon animation completion
     * (asm passes t6 as the last argument, is_allow_interrupt: t6 still holds the flag0 value loaded by the
     * graphics routine when no call in it clobbered it, e.g. 3 in the gate scenario) */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        ftCommonFallSpecialSetStatus(fighter_gobj, 1.0F, FALSE, TRUE, FALSE, WOLF_USP_LANDING_FSM, flag0);
    }
}
