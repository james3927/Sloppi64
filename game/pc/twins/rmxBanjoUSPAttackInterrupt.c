/* SRD twin of src/remix/callee/rmxBanjoUSPAttackInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 4e4ce98a1d66c322a66156a453a291c2c2f8edf751fdc2f4bd0757d8a96c2cd2
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): BanjoUSP.attack_interupt_ (0x80578950), rmxBanjoUSPAttackInterrupt from src/remix/verified/banjo_usp_attack_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH41_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftcaptain/ftcaptainfunctions.h>
#include <mp/mpcommon.h>
#include <it/itmain.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH41_H_ */
void rmxBanjoUSPAttackInterrupt(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->motion_vars.flags.flag1 == 2)
    {
        ftCaptainSpecialHiProcInterrupt(fighter_gobj);
    }
    ((void (*)(GObj *))RMX_VS(0x805789A0, ftRemixBanjoUSPCheckRecoil))(fighter_gobj);
}
