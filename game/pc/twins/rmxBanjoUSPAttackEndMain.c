/* SRD twin of src/remix/callee/rmxBanjoUSPAttackEndMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 89c10390b661fab7de36d05afb0a0a70b457384c44db3fcb8c952be7d990938f
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoUSP.attack_end_main_ (0x8057887C), rmxBanjoUSPAttackEndMain from src/remix/verified/banjo_usp_attack_end_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH39_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftdef.h>
#include <ft/ftmain.h>
#include <ft/ftanimend.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <gm/gmcollision.h>
#include <wp/weapon.h>
#include <wp/wpyoshi/wpyoshistar.h>
#include <PR/os.h>
#include "rmx.h"
#define BANJO_USP_LANDING_FSM                   1.0F /* 0x3F800000: float 1.0 landing lag factor */
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH39_H_ */
void rmxBanjoUSPAttackEndMain(GObj *fighter_gobj)
{
    /* Check if animation playback has concluded */
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        /* Transition into Special Fall with full air drift and 1.0F landing lag */
        ftCommonFallSpecialSetStatus(
            fighter_gobj,
            1.0F,
            FALSE,
            TRUE,
            FALSE,
            BANJO_USP_LANDING_FSM,
            FALSE
        );
    }
}
