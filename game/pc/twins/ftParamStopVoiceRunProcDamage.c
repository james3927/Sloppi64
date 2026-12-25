/* SRD twin of src/remix/hook-parents/ftParamStopVoiceRunProcDamage.c (written by make_twin.py).
 * source-sha256-lf: fe4ce21b0912c14ab2a9465d9d48e8cc563349acaa1624e7caf4d97a94d6b04c
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamStopVoiceRunProcDamage -> BSR's ftParamStopVoiceRunProcDamage through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamStopVoiceRunProcDamage (vanilla 0x800E823C, ovl2, ROM 0x063A3C, 64 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftparam.c, with the Remix 2.0.1 patches folded in:
//
//   0x800E8244  OnHit.on_hit (j, fragment 0x80517E8C): calls Character.on_hit.table[fkind] (0x8049DB48) if set.
//   0x800E824C  PeachFloat.end_float_on_hit_ (j, fragment 0x805832E8): PEACH 0x49 / NPEACH 0x5F with a float timer
//       (0xADC) set it to 1; then the original ftParamStopVoice call.
//   0x800E825C  Stamina.action_hit_crash_prevent (j, fragment 0x8050DB4C): in a VS (scene 0x16) stamina (mode 5) match
//       a fighter whose stock byte is -1 gets 0xB18 cleared; the port's air-dash flag is always cleared; then the
//       original proc_damage test.
//
// Register hand-over: PeachFloat reads a0 as fp after the on_hit call. The table has 97 slots and two distinct entries,
// SonicUSPRefresh (0x80560200) and EbiUSPRefresh (0x8057B594); both are `sw zero,0xADC(a0); jr ra`, so a0 is still fp.
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern void ftParamStopVoice(FTStruct *fp);

extern void (*rmxOnHitTable[])(FTStruct*);       // Character.on_hit.table
extern u8 rmxAirDashPortArray[];                 // AirDodge.air_dash_player_port_array

#define RMX_SCENE_VS_BATTLE  0x16
#define RMX_VS_MODE_STAMINA  5
#define RMX_FTKIND_PEACH     0x49
#define RMX_FTKIND_NPEACH    0x5F

#define RMX_U8(fp, o) (*(u8*)((u8*)(fp) + (o)))
#define RMX_S32(fp, o) (*(s32*)((u8*)(fp) + (o)))

void rmxHP_ftParamStopVoiceRunProcDamage(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    // OnHit.on_hit
    if (rmxOnHitTable[fp->fkind] != NULL)
    {
        rmxOnHitTable[fp->fkind](fp);
    }
    // PeachFloat.end_float_on_hit_
    if ((fp->fkind == RMX_FTKIND_NPEACH) || (fp->fkind == RMX_FTKIND_PEACH))
    {
        if (RMX_FWM(RMX_S32, s32, fp, 0xADC) != 0)
        {
            RMX_FWM(RMX_S32, s32, fp, 0xADC) = 1;
        }
    }
    ftParamStopVoice(fp);

    // Stamina.action_hit_crash_prevent
    if ((gSCManagerSceneData.scene_curr == RMX_SCENE_VS_BATTLE) && (RMX_VS_RULES() == RMX_VS_MODE_STAMINA))
    {
        if (*(s8*)(RMX_AT(gSCManagerBattleState, RMX_AM(RMX_U8, fp, 0xD, player) * 0x74 + 0x2B, players[fp->player].stock_count)) == -1)
        {
            RMX_FWM(RMX_S32, s32, fp, 0xB18) = 0;
        }
    }
    rmxAirDashPortArray[RMX_AM(RMX_U8, fp, 0xD, player)] = 0;

    if (fp->proc_damage != NULL)
    {
        fp->proc_damage(fighter_gobj);
    }
}
