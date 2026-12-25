/* SRD twin of src/remix/callee/rmxMarthNSPAirMain.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c17ddac7f01ea02db59dc4c35326810a4a8d56a063ed614936175430f151a63a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): MarthNSP.air_main_ (0x8055CF34), rmxMarthNSPAirMain from src/remix/verified/marth_nsp_main.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILIES_H_
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32*)((u8*)(fp) + (off)))
#endif /* _REMIX_FAMILIES_H_ */
void rmxMarthNSPAirMain(GObj *fighter_gobj)
{
	FTStruct *fp = ftGetStruct(fighter_gobj);

	if ((fp->motion_vars.flags.flag1 != 0) && (fp->input.pl.button_tap & B_BUTTON))
	{
		s32 stage = RMX_FWM(RMX_FP_S32, s32, fp, 0xB20);

		if (stage == 0)
		{
			/* 0x8055cde0: MarthNSP.air_2_initial_ */
			((void (*)(GObj *))RMX_VS(0x8055CDE0, ftRemixMarthNSPAir2Initial))(fighter_gobj);
			return;
		}
		else if (stage == 1)
		{
			/* 0x8055ce40: MarthNSP.air_3_initial_ */
			((void (*)(GObj *))RMX_VS(0x8055CE40, ftRemixMarthNSPAir3Initial))(fighter_gobj);
			return;
		}
	}
	if (fighter_gobj->anim_frame <= 0.0F)
	{
		mpCommonSetFighterWaitOrFall(fighter_gobj);
	}
}
