/* SRD twin of src/remix/hook-parents/mpCommonSetFighterLandingParams.c (written by make_twin.py).
 * source-sha256-lf: d7925c53c21e4ba18ede5b66c92f99e65cd56e244ae3897340bcf623e4e81c98
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_mpCommonSetFighterLandingParams -> BSR's mpCommonSetFighterLandingParams through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: mpCommonSetFighterLandingParams (vanilla 0x800DE368, ovl2, ROM 0x059B68, 244 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/mp/mpcommon.c, with every Remix 2.0.1 change inside it:
//
//   0x800DE408..0x800DE41C  inline: the fighter-kind switch is extended from 0x19 to 0x61 entries and its jump table
//               moved into the Remix extension (0x80499160).
//   0x800DE420  AirDodge.reset_air_dash_grounded_  (src/AirDodge.asm:65, fragment 0x80512438): `j`, replaces
//               `jr t7; nop`. Clears the port's air-dash byte for every kind below 0x61, then does the `jr t7`.
//   Table targets in the extension, each ending in `j 0x800DE44C`:
//     kind 0x46         Ebi.grounded_script_      (0x8057D22C): clears 0xADC and 0xAE0
//     kinds 0x49, 0x5F  Peach.grounded_script_    (0x8058597C): clears 0xADC unless ledge_flag is set; clears ledge_flag
//     kinds 8, 0x30     Kirby.clear_marth_flag_   (0x8058E6D0): clears 0xAE0 if the copied kind (0xADC) is 0x3A or 0x4A
//   The other table entries point back into the vanilla cases and only add kinds to them. Entry 0x1C is null in the
//   Remix table (the original would jump to 0); here it falls to the default.
//
// Rule 2 scan: Remix `j`s into the interior are the fragment's return (to 0x800DE428) and the three table targets' `j
// 0x800DE44C`, all folded.
// Live-in registers: none beyond a0. The fragments read v0 = fp (set by the parent) and t0 = fp->player.
// Reverse live-in: the vanilla routine leaves v0 = fp, and a Remix hook after the caller (LedgeTrump.track_ledge_grabs,
// 0x80514E58, reached through Peach.ledge_patch_ on a ledge grab) reads v0 as fp. So the C returns fp in every path.
#include <ft/fighter.h>
#include <wp/weapon.h>
#include <it/item.h>
#include "rmx.h"

extern u8 rmxAirDashPortArray[];            // AirDodge.air_dash_player_port_array (one byte per port)
extern s32 rmxPeachLedgeFlag;               // Peach.ledge_flag

FTStruct* rmxHP_mpCommonSetFighterLandingParams(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 *vars;

    if (fp->public_knockback != 0.0F)
    {
        if (fp->public_knockback >= 100.0F)
        {
            if 
            (
                (fp->joints[nFTPartsJointTopN]->translate.vec.f.x < (gMPCollisionBounds.current.left + 450.0F)) || 
                (fp->joints[nFTPartsJointTopN]->translate.vec.f.x > (gMPCollisionBounds.current.right - 450.0F))
            )
            {
                ftPublicPlayCliffReact(fighter_gobj, fp->public_knockback);
            }   
        }
        fp->public_knockback = 0.0F;
    }
    // AirDodge.reset_air_dash_grounded_ (AirDodge.asm:65), reached only for kinds inside the extended table
    if ((u32)fp->fkind < 0x61)
    {
        rmxAirDashPortArray[fp->player] = 0;
    }
    vars = (s32*)&fp->passive_vars;         // [0] = 0xADC, [1] = 0xAE0

    switch (fp->fkind)
    {
    case nFTKindMario:
    case nFTKindMMario:
    case nFTKindNMario:
    case 0x20: case 0x2A: case 0x3A: case 0x3B: case 0x3D: case 0x41:    // Remix table entries
    case 0x48: case 0x4A: case 0x4C: case 0x51: case 0x52: case 0x60:
        vars[0] = FALSE;
        break;

    case nFTKindSamus:
    case nFTKindNSamus:
    case 0x22: case 0x24: case 0x33: case 0x57:
        vars[1] = 0;
        return fp;

    case nFTKindLuigi:
    case nFTKindNLuigi:
    case 0x2B: case 0x45: case 0x4B:
        vars[0] = FALSE;
        break;

    case nFTKindCaptain:
    case nFTKindNCaptain:
    case 0x1B: case 0x1E: case 0x28: case 0x3C: case 0x3E:
    case 0x47: case 0x53: case 0x56: case 0x58:
        vars[0] = FALSE;
        break;

    case nFTKindPurin:
    case nFTKindNPurin:
    case 0x2E: case 0x2F:
        vars[0] = FALSE;
        break;

    // Ebi.grounded_script_
    case 0x46:
        vars[0] = 0;
        vars[1] = 0;
        break;

    // Peach.grounded_script_
    case 0x49: case 0x5F:
        if (rmxPeachLedgeFlag == 0)
        {
            vars[0] = 0;
        }
        rmxPeachLedgeFlag = 0;
        break;

    // Kirby.clear_marth_flag_ (Kirby.asm:1120)
    case 8: case 0x30:
        if ((vars[0] == 0x3A) || (vars[0] == 0x4A))
        {
            vars[1] = 0;
        }
        break;
    }
    return fp;
}
