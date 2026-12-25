/* SRD twin of src/remix/callee/rmxDededeDSPShootMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5d11148d24e26d691ce2676ee2790124ab450e667ee962531f2fc6d407f94594
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): DededeDSP.shoot_main_ (0x8056E2B4), rmxDededeDSPShootMain from src/remix/verified/dedede_dsp_shoot_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH18_H_
#include <ft/fighter.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftdef.h>
#include <it/item.h>
#include <PR/os.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
typedef struct FTDededeSpecialLwStatusVars
{
    u8 pad[0x08];           /* 0x0B18 - 0x0B1F */
    GObj *minion_gobj;      /* 0x0B20: attached minion item GObj */
    u8 pad2[0x04];          /* 0x0B24 - 0x0B27 */
    s32 frame_count;        /* 0x0B28: frame counter in character free space */
} FTDededeSpecialLwStatusVars;
extern void mpCommonSetFighterWaitOrFall(GObj *fighter_gobj);
extern void gmCollisionGetFighterPartsWorldPosition(DObj *joint, Vec3f *pos);
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH18_H_ */
/* The attached minion is a per-port native GObj pointer on PC. The
 * shoot timer stays in the B28 fighter word, regardless of pointer width. */
#ifdef PORT
extern void *srdBsrDededeDSPMinion(void);
#define DEDEDE_DSP_MINION(fp) (((GObj **)srdBsrDededeDSPMinion())[(fp)->player])
#define DEDEDE_DSP_TIMER(fp) (*ftRemixFighterWord((fp), 0x0B28))
#else
#define DEDEDE_DSP_MINION(fp) status_vars->minion_gobj
#define DEDEDE_DSP_TIMER(fp) status_vars->frame_count
#endif
void rmxDededeDSPShootMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
#ifndef PORT
    FTDededeSpecialLwStatusVars *status_vars = (FTDededeSpecialLwStatusVars *)&fp->status_vars;
#endif

    DEDEDE_DSP_TIMER(fp)++;

    if (fp->motion_vars.flags.flag0 != 0)
    {
        Vec3f pos;

        fp->motion_vars.flags.flag0 = 0;

        pos.x = 0.0F;
        pos.y = 0.0F;
        pos.z = 0.0F;

        gmCollisionGetFighterPartsWorldPosition(fp->joints[4], &pos);

        RMX_FWM(RMX_FP_S32, s32, fp, 0x0AE4) = 0;

        if (DEDEDE_DSP_MINION(fp) != NULL)
        {
            ITStruct *ip = itGetStruct(DEDEDE_DSP_MINION(fp));

            DEDEDE_DSP_MINION(fp) = NULL;
            ip->multi = 1;
        }
    }

    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
