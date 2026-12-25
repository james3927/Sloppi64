/* SRD twin of src/remix/hook-parents/ftCommonAttackAirCheckInterruptCommon.c (written by make_twin.py).
 * source-sha256-lf: 98a5619e55a9c78262008f9041edd45e683d0dd70f824dd0d08839c80880fa26
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAttackAirCheckInterruptCommon -> BSR's ftCommonAttackAirCheckInterruptCommon through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonAttackAirCheckInterruptCommon
// Folds PeachFloat.prevent_item_throw_ (no item throw while Peach/NPeach floats), Item.item_drop (Toggles item
// dropping: R drops the held item instead of throwing it) and PeachFloat.auto_cancel_aerials_ (an aerial started in a
// float lands with mpCommonProcFighterWaitOrLanding as proc_map).
#include <ft/fighter.h>
#include <it/item.h>
#include "rmx.h"

extern u32 rmxTogglesEntryItemDropping[];   // Toggles.entry_item_dropping

// Also checks LightThrowAir and ItemShoot
sb32 rmxHP_ftCommonAttackAirCheckInterruptCommon(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTAttributes *attr = fp->attr;
    s32 status_id;
    ub32 is_have_attackair;
    f32 angle;
    sb32 is_goto_shoot = FALSE;

    if (fp->input.pl.button_tap & fp->input.button_mask_a)
    {
        if (ftHammerCheckHoldHammer(fighter_gobj) == FALSE)
        {
            // PeachFloat.prevent_item_throw_
            sb32 is_item_throw;
            if (((fp->fkind == 0x49) || (fp->fkind == 0x5F)) &&
                ((*(s32 *)(RMX_FWP(s32, fp, 0xADC))) != 0) &&
                ((*(s32 *)(RMX_FWP(s32, fp, 0xADC))) != 1))
            {
                is_item_throw = FALSE;
            }
            else
            {
                is_item_throw = ftCommonLightThrowCheckItemTypeThrow(fp);
            }

            if (is_item_throw != FALSE)
            {
                if ((ABS(fp->input.pl.stick_range.x) < FTCOMMON_ATTACKAIR_DIRECTION_STICK_RANGE_MIN) && (ABS(fp->input.pl.stick_range.y) < FTCOMMON_ATTACKAIR_DIRECTION_STICK_RANGE_MIN))
                {
                    // Item.item_drop
                    sb32 item_type;
                    if (rmxTogglesEntryItemDropping[1] == 0)
                    {
                        item_type = itGetStruct(fp->item_gobj)->type;
                    }
                    else
                    {
                        if ((*(u8 *)(RMX_ASP(fp, 0x1BF, input.pl.button_tap, 0)) & 0x10) != 0)
                        {
                            item_type = 2;
                        }
                        else
                        {
                            item_type = itGetStruct(fp->item_gobj)->type;
                        }
                    }

                    if (item_type == nITTypeThrow)
                    {
                        ftCommonItemThrowSetStatus(fighter_gobj, nFTCommonStatusLightThrowAirF);

                        return TRUE;
                    }
                    else ftSetupDropItem(fp);

                    return FALSE;
                }
                else
                {
                    angle = ftParamGetStickAngleRads(fp);

                    if (angle > F_CST_DTOR32(50.0F)) // 0.87266463F
                    {
                        if (fp->hold_stick_y < FTCOMMON_LIGHTTHROWAIR4_BUFFER_TICS_MAX)
                        {
                            status_id = nFTCommonStatusLightThrowAirHi4;
                        }
                        else status_id = nFTCommonStatusLightThrowAirHi;
                    }
                    else if (angle < F_CST_DTOR32(-50.0F)) // -0.87266463F
                    {
                        if (fp->hold_stick_y < FTCOMMON_LIGHTTHROWAIR4_BUFFER_TICS_MAX)
                        {
                            status_id = nFTCommonStatusLightThrowAirLw4;
                        }
                        else status_id = nFTCommonStatusLightThrowAirLw;
                    }
                    else if ((fp->input.pl.stick_range.x * fp->lr) >= 0)
                    {
                        if (fp->hold_stick_x < FTCOMMON_LIGHTTHROWAIR4_BUFFER_TICS_MAX)
                        {
                            status_id = nFTCommonStatusLightThrowAirF4;
                        }
                        else status_id = nFTCommonStatusLightThrowAirF;
                    }
                    else if (fp->hold_stick_x < FTCOMMON_LIGHTTHROWAIR4_BUFFER_TICS_MAX)
                    {
                        status_id = nFTCommonStatusLightThrowAirB4;
                    }
                    else status_id = nFTCommonStatusLightThrowAirB;

                    ftCommonItemThrowSetStatus(fighter_gobj, status_id);

                    return TRUE;
                }
            }
            else
            {
                if ((ABS(fp->input.pl.stick_range.x) < FTCOMMON_ATTACKAIR_DIRECTION_STICK_RANGE_MIN) && (ABS(fp->input.pl.stick_range.y) < FTCOMMON_ATTACKAIR_DIRECTION_STICK_RANGE_MIN))
                {
                    status_id = nFTCommonStatusAttackAirN;
                    is_have_attackair = attr->is_have_attackairn;
                    is_goto_shoot = TRUE;
                }
                else
                {
                    angle = ftParamGetStickAngleRads(fp);

                    if (angle > F_CST_DTOR32(50.0F)) // 0.87266463F
                    {
                        status_id = nFTCommonStatusAttackAirHi;
                        is_have_attackair = attr->is_have_attackairhi;
                    }
                    else if (angle < F_CST_DTOR32(-50.0F)) // -0.87266463F
                    {
                        status_id = nFTCommonStatusAttackAirLw;
                        is_have_attackair = attr->is_have_attackairlw;
                    }
                    else if ((fp->input.pl.stick_range.x * fp->lr) >= 0)
                    {
                        status_id = nFTCommonStatusAttackAirF;
                        is_have_attackair = attr->is_have_attackairf;
                        is_goto_shoot = TRUE;
                    }
                    else
                    {
                        status_id = nFTCommonStatusAttackAirB;
                        is_have_attackair = attr->is_have_attackairb;
                    }
                }
            }
            if (is_goto_shoot != FALSE)
            {
                if ((fp->item_gobj != NULL) && (itGetStruct(fp->item_gobj)->type == nITTypeShoot))
                {
                    ftCommonItemShootAirSetStatus(fighter_gobj);

                    return TRUE;
                }
            }
            if (is_have_attackair)
            {
                fp->motion_vars.flags.flag1 = 0;

                ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_FASTFALL);

                // PeachFloat.auto_cancel_aerials_
                if (((fp->fkind == 0x49) || (fp->fkind == 0x5F)) &&
                    ((*(s32 *)(RMX_FWP(s32, fp, 0xADC))) != 0) &&
                    ((*(s32 *)(RMX_FWP(s32, fp, 0xADC))) != 1))
                {
                    *(void (**)(GObj *))(RMX_ATP(fp, 0x9E4, proc_map)) = mpCommonProcFighterWaitOrLanding;
                }

                if (status_id == nFTCommonStatusAttackAirLw)
                {
                    fp->proc_hit = ftCommonAttackAirLwProcHit;

                    fp->status_vars.common.attackair.rehit_timer = 0;
                }
                ftMainPlayAnimEventsAll(fighter_gobj);

                fp->tics_since_last_z = FTINPUT_ZTRIGLAST_TICS_MAX;

                return TRUE;
            }
        }
    }
    return FALSE;
}
