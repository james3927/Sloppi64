/* SRD twin of src/remix/callee/rmxMarthNSPGroundMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: eca83cbd269427f870fa748114f28b883e23781da58346cedc03abf44be8b7bf
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarthNSP.ground_main_ (0x8055CEA0), rmxMarthNSPGroundMain from src/remix/verified/marth_nsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILIES_H_
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32*)((u8*)(fp) + (off)))
#endif /* _REMIX_FAMILIES_H_ */
void rmxMarthNSPGroundMain(GObj *fighter_gobj)
{
	FTStruct *fp = ftGetStruct(fighter_gobj);

	if ((fp->motion_vars.flags.flag1 != 0) && (fp->input.pl.button_tap & B_BUTTON))
	{
		s32 stage = RMX_FWM(RMX_FP_S32, s32, fp, 0xB20);

		if (stage == 0)
		{
			/* 0x8055cbd8: MarthNSP.ground_2_initial_ */
			((void (*)(GObj *))RMX_VS(0x8055CBD8, ftRemixMarthNSPGround2Initial))(fighter_gobj);
			return;
		}
		else if (stage == 1)
		{
			/* 0x8055cc38: MarthNSP.ground_3_initial_ */
			((void (*)(GObj *))RMX_VS(0x8055CC38, ftRemixMarthNSPGround3Initial))(fighter_gobj);
			return;
		}
	}
	if (fighter_gobj->anim_frame <= 0.0F)
	{
		mpCommonSetFighterWaitOrFall(fighter_gobj);
	}
}
