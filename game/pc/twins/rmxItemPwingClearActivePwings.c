/* SRD twin of src/remix/callee/rmxItemPwingClearActivePwings.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 19219b776d4620140ad52da7565fdecdc698ddfb1950ce2971ae5ebc2018064c
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.Pwing.clear_active_pwings_ (0x80450A60), rmxItemPwingClearActivePwings from src/remix/verified/b2_128_item_clear_active_pwings.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
extern void *srd_home_Item_Pwing_players_with_pwing(void);
extern void srdBsrClearPwingOwner(void *, s32);
#else
extern s32 Item_Pwing_players_with_pwing[];
#endif
#ifdef PORT
extern void *srd_home_Item_Pwing_pwing_jump_flag(void);
RMX_PWING_CLEAR_DECL();
#else
extern s32 Item_Pwing_pwing_jump_flag[];
#endif
void rmxItemPwingClearActivePwings(void)
{
#ifdef PORT
    srdBsrClearPwingOwner(srd_home_Item_Pwing_players_with_pwing(), 0);
#else
    Item_Pwing_players_with_pwing[0] = 0;
#endif
#ifdef PORT
    srdBsrClearPwingOwner(srd_home_Item_Pwing_players_with_pwing(), 1);
#else
    Item_Pwing_players_with_pwing[1] = 0;
#endif
#ifdef PORT
    srdBsrClearPwingOwner(srd_home_Item_Pwing_players_with_pwing(), 2);
#else
    Item_Pwing_players_with_pwing[2] = 0;
#endif
#ifdef PORT
    srdBsrClearPwingOwner(srd_home_Item_Pwing_players_with_pwing(), 3);
#else
    Item_Pwing_players_with_pwing[3] = 0;
#endif
    RMX_PWING_CLEAR_WORD(srd_home_Item_Pwing_pwing_jump_flag()) = 0;
    RMX_PWING_CLEAR_COMMIT()
}
