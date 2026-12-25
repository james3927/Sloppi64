/* SRD twin of src/remix/callee/rmxSheikNSPGroundChargeTransition.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 064c148acb95337234ceb6f6fb59181edff92c19db5fda97053e38ae69ce74d0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SheikNSP.ground_charge_transition_ (0x80565F68), rmxSheikNSPGroundChargeTransition from src/remix/verified/bulk123_sheiknsp_p1.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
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
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
void rmxSheikNSPGroundChargeTransition(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
    s32 id;
    s32 action_id;
#ifdef PORT
    uintptr_t proc;
#else
    u32 proc;
#endif

    RMX_CF(0x800DEE98, void (*)(FTStruct *), mpCommonSetFighterGround)(fp);
    id = RMX_AM(RMX_FP_S32, fp, 8, fkind);
    action_id = 0xEB;
    if ((id == 8) || (id == 0x30))
    {
        action_id = 0x167;
    }
    ftMainSetStatus(gobj, action_id, *(f32 *)(RMX_AT(gobj, 0x78, anim_frame)), 1.0F, 0x802);
    id = RMX_AM(RMX_FP_S32, fp, 8, fkind);
    if ((id == 8) || (id == 0x30))
    {
        proc = RMX_VS(0x80156E98, ftKirbyCopySamusSpecialNProcDamage);
    }
    else
    {
        proc = RMX_VS(0x8015D338, ftSamusSpecialNProcDamage);
    }
#ifdef PORT
    fp->proc_damage = (void (*)(GObj *))proc;
#else
    RMX_AM(RMX_FP_S32, fp, 0x9EC, proc_damage) = proc;
#endif
}
