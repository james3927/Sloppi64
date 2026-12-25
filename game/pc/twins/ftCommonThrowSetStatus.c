/* SRD twin of src/remix/hook-parents/ftCommonThrowSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 236bcc4ecca26b5289af25c02d4212dff124392e27bd4b94e86da757aa85cb88
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonThrowSetStatus -> BSR's ftCommonThrowSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonThrowSetStatus (0x8014a1e8). Folds JigglypuffKirbyShared.kirby_fthrow_1/2_fix, Character.setup.f/b_thrown_action_fix_, SamusShared.throw_ball_graphic_2.
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"


extern s32 rmxFThrownActionTable[];             // Character.f_thrown_action.table
extern s32 rmxBThrownActionTable[];             // Character.b_thrown_action.table
extern void rmxSeismicTossAnnouncement(void);  // PokemonAnnouncer.seismic_toss_announcement_

// 0x8014A1E8
void rmxHP_ftCommonThrowSetStatus(GObj *fighter_gobj, sb32 is_throwf)
{
    FTStruct *this_fp = ftGetStruct(fighter_gobj);
    s32 status_id;
    GObj *catch_gobj;
    FTStruct *catch_fp;
    FTThrownStatus *thrown_status;

    catch_gobj = this_fp->catch_gobj;
    catch_fp = ftGetStruct(catch_gobj);

    if ((is_throwf != FALSE) || ((this_fp->input.pl.stick_range.x * this_fp->lr) >= 0))
    {
        // JigglypuffKirbyShared.kirby_fthrow_1_fix: Kirby and J Kirby (0x30) keep status 0xE4; Bowser (0x34, 0x35)
        // takes 0xE5; both call the throw announcement. The fragment leaves 0xE5 in the status register for NKirby
        if ((this_fp->fkind == 8) || (this_fp->fkind == 0x30))
        {
            rmxSeismicTossAnnouncement();
            status_id = 0xE4;

            mpCommonSetFighterAir(this_fp);
        }
        else if ((this_fp->fkind == 0x34) || (this_fp->fkind == 0x35))
        {
            rmxSeismicTossAnnouncement();
            status_id = 0xE5;

            mpCommonSetFighterAir(this_fp);
        }
        else if (this_fp->fkind == 0x16)
        {
            status_id = 0xE5;

            mpCommonSetFighterAir(this_fp);
        }
        else status_id = nFTCommonStatusThrowF;
        thrown_status = &RMX_RT(FTThrownStatusArray *, this_fp->attr->thrown_status)[rmxFThrownActionTable[catch_fp->fkind]].ft_thrown[0];   // f_thrown_action_fix_
    }
    else
    {
        status_id = nFTCommonStatusThrowB;
        thrown_status = &RMX_RT(FTThrownStatusArray *, this_fp->attr->thrown_status)[rmxBThrownActionTable[catch_fp->fkind]].ft_thrown[1];   // b_thrown_action_fix_
    }
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftMainPlayAnimEventsAll(fighter_gobj);
    ftParamSetCaptureImmuneMask(this_fp, FTCATCHKIND_MASK_ALL);

    this_fp->motion_vars.flags.flag2 = 0;
    this_fp->motion_vars.flags.flag1 = 0;

    // SamusShared.throw_ball_graphic_2: the Remix Samus clones draw the grapple glow too
    if ((this_fp->fkind == 3) || (this_fp->fkind == 0x22) || (this_fp->fkind == 0x24) || (this_fp->fkind == 0x33) || (this_fp->fkind == 0x11))
    {
        if (efManagerSamusGrappleBeamGlowMakeEffect(fighter_gobj) != NULL)
        {
            this_fp->is_effect_attach = TRUE;
        }
    }
    if (thrown_status->status1 != -1)
    {
        ftCommonThrownSetStatusQueue(catch_gobj, thrown_status->status1, thrown_status->status2);
    }
    else ftCommonThrownSetStatusImmediate(catch_gobj, thrown_status->status2);

    // JigglypuffKirbyShared.kirby_fthrow_2_fix
    if ((this_fp->fkind == 8) || (this_fp->fkind == 0x30) || (this_fp->fkind == 0x16))
    {
        if (status_id == 0xE4)
        {
            this_fp->is_ignore_dead = TRUE;
            catch_fp->is_ignore_dead = TRUE;
        }
    }
}
