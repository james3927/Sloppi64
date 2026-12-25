/* SRD twin of src/remix/callee/rmxEbiNSPGroundInterrupt.c (callee twin, written by make_callee.py).
 * source-sha256-lf: eee72120ed3feb833da92b6fff04be1ed99d510e62a7ff15cf8577ff074fe7e1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): EbiNSP.ground_interrupt_ (0x8057B158), rmxEbiNSPGroundInterrupt from src/remix/verified/goemon_ground_interrupt.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH2_H_
#include <ft/fighter.h>
#include "rmx.h"
#define RMX_FTKIND_EBI    70
#define GOEMON_ACTION_NSP_GROUND_WAIT    0x00E6 /* 230 */
#define GOEMON_ACTION_NSP_GROUND_WALK1   0x00E7 /* 231 */
#define GOEMON_ACTION_NSP_GROUND_WALK2   0x00E8 /* 232 */
#define GOEMON_ACTION_NSP_GROUND_BWALK1  0x00E9 /* 233 */
#define GOEMON_ACTION_NSP_GROUND_BWALK2  0x00EA /* 234 */
#define KIRBY_ACTION_EBI_NSP_GROUND_WAIT   0x01A2 /* 418 */
#define KIRBY_ACTION_EBI_NSP_GROUND_WALK1  0x01A3 /* 419 */
#define KIRBY_ACTION_EBI_NSP_GROUND_WALK2  0x01A4 /* 420 */
#define KIRBY_ACTION_EBI_NSP_GROUND_BWALK1 0x01A5 /* 421 */
#define KIRBY_ACTION_EBI_NSP_GROUND_BWALK2 0x01A6 /* 422 */
#ifdef PORT
extern void EbiNSP_ground_transition_(GObj *fighter_gobj, s32 target_action); RMX_XL(EbiNSP_ground_transition_, srdBsrEbiNSPGroundTransition)
static void rmxEbiNSPGroundTransition(GObj *fighter_gobj, s32 target_action)
{
    EbiNSP_ground_transition_(fighter_gobj, target_action);
}
#else
void rmxEbiNSPGroundTransition(GObj *fighter_gobj, s32 target_action);
#endif
#ifdef PORT
extern void EbiNSP_kirby_ground_transition_(GObj *fighter_gobj, s32 target_action); RMX_XL(EbiNSP_kirby_ground_transition_, srdBsrEbiNSPKirbyGroundTransition)
static void rmxEbiNSPKirbyGroundTransition(GObj *fighter_gobj, s32 target_action)
{
    EbiNSP_kirby_ground_transition_(fighter_gobj, target_action);
}
#else
void rmxEbiNSPKirbyGroundTransition(GObj *fighter_gobj, s32 target_action);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH2_H_ */
static s32 rmxClassifyNinjaWalkAction(s32 effective_stick,
                                      s32 act_bwalk2,
                                      s32 act_bwalk1,
                                      s32 act_wait,
                                      s32 act_walk1,
                                      s32 act_walk2)
{
	if (effective_stick < -44)
	{
		return act_bwalk2;
	}
	else if (effective_stick < -9)
	{
		return act_bwalk1;
	}
	else if (effective_stick < 10)
	{
		return act_wait;
	}
	else if (effective_stick < 45)
	{
		return act_walk1;
	}
	else
	{
		return act_walk2;
	}
}
void rmxEbiNSPGroundInterrupt(GObj *fighter_gobj)
{
	FTStruct *fp = ftGetStruct(fighter_gobj);
	s32 effective_stick = (s32)fp->input.pl.stick_range.x * (s32)fp->lr;
	s32 target_action;

	if (fp->fkind == RMX_FTKIND_EBI)
	{
		/* Ebisumaru uses the same action ID constants as Goemon */
		target_action = rmxClassifyNinjaWalkAction(effective_stick,
		                                           GOEMON_ACTION_NSP_GROUND_BWALK2,
		                                           GOEMON_ACTION_NSP_GROUND_BWALK1,
		                                           GOEMON_ACTION_NSP_GROUND_WAIT,
		                                           GOEMON_ACTION_NSP_GROUND_WALK1,
		                                           GOEMON_ACTION_NSP_GROUND_WALK2);

		if (target_action != fp->status_id)
		{
			rmxEbiNSPGroundTransition(fighter_gobj, target_action);
		}
	}
	else
	{
		/* Kirby with Ebi ability */
		target_action = rmxClassifyNinjaWalkAction(effective_stick,
		                                           KIRBY_ACTION_EBI_NSP_GROUND_BWALK2,
		                                           KIRBY_ACTION_EBI_NSP_GROUND_BWALK1,
		                                           KIRBY_ACTION_EBI_NSP_GROUND_WAIT,
		                                           KIRBY_ACTION_EBI_NSP_GROUND_WALK1,
		                                           KIRBY_ACTION_EBI_NSP_GROUND_WALK2);

		if (target_action != fp->status_id)
		{
			rmxEbiNSPKirbyGroundTransition(fighter_gobj, target_action);
		}
	}
}
