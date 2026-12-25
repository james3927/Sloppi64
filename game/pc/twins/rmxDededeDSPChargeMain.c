/* SRD twin of src/remix/callee/rmxDededeDSPChargeMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 7740dc4344553e225427eac9148f79eb84f34d44941d13819de6b9a35425e7ed
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeDSP.charge_main_ (0x8056DF00), rmxDededeDSPChargeMain from src/remix/verified/dedede_dsp_charge_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH24_H_
#include <ft/fighter.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftparam.h>
#include <ft/ftdef.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <gm/gmcollision.h>
#include <ft/ftchar/ftyoshi/ftyoshifunctions.h>
#include <it/item.h>
#include <PR/os.h>
#include "rmx.h"
#define DEDEDE_DSP_FIRST_PULL                   6   /* Frame timer to attach minion 1 */
#define DEDEDE_DSP_FIRST_STOW                   32  /* Frame timer to destroy minion 1 */
#define DEDEDE_DSP_FIRST_CHARGE                 54  /* Frame timer to increment charge level to 1 */
#define DEDEDE_DSP_SECOND_PULL                  60  /* Frame timer to attach minion 2 */
#define DEDEDE_DSP_SECOND_STOW                  87  /* Frame timer to destroy minion 2 */
#define DEDEDE_DSP_SECOND_CHARGE                109 /* Frame timer to increment charge level to 2 (max) */
#define DEDEDE_DSP_FINAL_PULL                   115 /* Frame timer to attach minion 3 */
#define DEDEDE_DSP_MAX_CHARGE                   2   /* Maximum stored charge level */
#define DEDEDE_GFX_CHARGE_ID                    0x74 /* 116: GFXRoutine.id.DEDEDE_CHARGE (white hand spark) */
typedef struct FTDededeSpecialLwStatusVars
{
    u8 pad[0x04];           /* 0x0B18 - 0x0B1B */
    s32 timer;              /* 0x0B1C: charge rummage timer */
    GObj *minion_gobj;      /* 0x0B20: attached minion item GObj */
    u8 pad2[0x04];          /* 0x0B24 - 0x0B27 */
    s32 frame_count;        /* 0x0B28: frame counter in character free space */
} FTDededeSpecialLwStatusVars;
extern void rmxDededeDSPAttachMinion(GObj *fighter_gobj);
#ifdef PORT
extern void ftRemixDededeDSPDestroyMinion(FTStruct *);
static void rmxDededeDSPDestroyAttachedMinion(FTStruct *fp)
{
    ftRemixDededeDSPDestroyMinion(fp);
}
#else
extern void rmxDededeDSPDestroyAttachedMinion(FTStruct *fp);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH24_H_ */
void rmxDededeDSPChargeMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 *timer_word = (s32 *)RMX_FW(s32, fp, 0x0B1C);
    s32 timer = *timer_word + 1;

    *timer_word = timer;

    if ((timer == DEDEDE_DSP_FIRST_PULL) ||
        (timer == DEDEDE_DSP_SECOND_PULL) ||
        (timer == DEDEDE_DSP_FINAL_PULL))
    {
        rmxDededeDSPAttachMinion(fighter_gobj);
        return;
    }

    if ((timer == DEDEDE_DSP_FIRST_STOW) ||
        (timer == DEDEDE_DSP_SECOND_STOW))
    {
        rmxDededeDSPDestroyAttachedMinion(fp);
        return;
    }

    if ((timer == DEDEDE_DSP_FIRST_CHARGE) ||
        (timer == DEDEDE_DSP_SECOND_CHARGE))
    {
        s32 charge = *(s32 *)(RMX_FW(s32, fp, 0x0AE4)) + 1;

        *(s32 *)(RMX_FW(s32, fp, 0x0AE4)) = charge;
        if (charge == DEDEDE_DSP_MAX_CHARGE)
        {
            ftParamCheckSetFighterColAnimID(fighter_gobj, DEDEDE_GFX_CHARGE_ID, 0);
        }
        return;
    }

    if (*(s32 *)(RMX_FW(s32, fp, 0x0AE4)) == DEDEDE_DSP_MAX_CHARGE)
    {
        if (fighter_gobj->anim_frame >= 20.0F)
        {
            mpCommonSetFighterWaitOrFall(fighter_gobj);
            rmxDededeDSPDestroyAttachedMinion(fp);
        }
    }
}
