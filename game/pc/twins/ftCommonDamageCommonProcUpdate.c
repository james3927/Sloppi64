/* SRD twin of src/remix/hook-parents/ftCommonDamageCommonProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: d10cd4aa9658f52b739352b5126c797e9ca092b36b193c440af808d01be827c5
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonDamageCommonProcUpdate -> BSR's ftCommonDamageCommonProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonDamageCommonProcUpdate (vanilla 0x801404E0, ovl3, ROM 0x0BAF20, 76 bytes).
// Vanilla body from ref/ssb-decomp-re ft/ftcommon/ftcommondamage.c with one Remix 2.0.1 patch folded in:
//   0x801404E8  Tripping.damaged_check_trip (src/Tripping.asm, fragment 0x8050FD30, 272 bytes), `jal`, before the hit
//               stun is decremented: with the Z-cancel punishment toggle at 0x0A (Trip) or 0x0B (Random), or the
//               tripping toggle on, a fighter whose trip flag is set and who has been in status 0x2D (DamageLow3)
//               for at least 6 frames gets the flag cleared and is put into status 0x43 on the ground or 0x39 in the
//               air, then the whole routine returns (the vanilla body is skipped). In status 0x2D with fewer than 6
//               frames it runs the vanilla body with the flag kept; in any other status the flag is cleared first.
// Live-in: a2 = fp, left by the caller (this fighter's own fp).
#include <ft/fighter.h>
#include "rmx.h"

extern u32 rmxTogglePunishZCancel[];   // Toggles.entry_punish_on_failed_z_cancel; [1] = value
extern u32 rmxToggleTripping[];        // Toggles.entry_tripping; [1] = value
extern u8 rmxTripFlag[];               // Tripping.tripping.player_trip_flag

void rmxHP_ftCommonDamageCommonProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    // Tripping.damaged_check_trip
    if ((rmxTogglePunishZCancel[1] == 0xA) || (rmxTogglePunishZCancel[1] == 0xB) || (rmxToggleTripping[1] != 0))
    {
        u8 *trip_flag = &rmxTripFlag[fp->player];

        if (*trip_flag != 0)
        {
            if (fp->status_id != 0x2D)
            {
                *trip_flag = 0;
            }
            else if (*(s32*)(RMX_AT(fp, 0x1C, status_total_tics)) >= 6)
            {
                *trip_flag = 0;

                ftMainSetStatus(fighter_gobj, (fp->ga == nMPKineticsGround) ? 0x43 : 0x39, 0.0F, 1.0F, 0);
                ftMainPlayAnimEventsAll(fighter_gobj);

                return;
            }
        }
    }
    ftCommonDamageDecHitStunSetPublic(fighter_gobj);

    if ((fighter_gobj->anim_frame <= 0.0F) && (fp->status_vars.common.damage.hitstun_tics == 0))
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
