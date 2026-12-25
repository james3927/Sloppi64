/* SRD twin of src/remix/hook-parents/ftCommonAppearSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 8c849f3ee06ab03b2323181a7d96c232f64c13c7dfa52904c6dc719968e9dad8
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAppearSetStatus -> BSR's ftCommonAppearSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonAppearSetStatus (ft/ftcommon/ftcommonentry.c, ovl3 vram 0x8013DBE0, rom 0x0B8620, 512 bytes).
//
// Vanilla body from ref/ssb-decomp-re, with every Remix 2.0.1 change inside it (7 ROM words differ):
//
//   0x8013DC24 / 0x8013DC64  inline (Character.asm): the appear status table dFTCommonEntryAppearStatusIDs (0x801884A0)
//               becomes Character.entry_action.table (0x80498B30), 0x61 kinds * 2 status ids.
//   0x8013DC50  Sonic.sonic_facing_ (src/Sonic/Sonic.asm:1129) j 0x80563BE0, 60 B. The delay slot keeps the vanilla
//               `sw zero, 0xB24(s0)` (is_rotate = FALSE); the fragment replaces `sw zero, 0x44(s0)` (fp->lr = 0):
//               t6 = fp->fkind; lr is zeroed only for kinds < 0x0E and for kinds 0x1A..0x4C other than 0x3B (Sonic)
//               and 0x3D (Super Sonic). Kinds 0x0E..0x19 (polygons) and >= 0x4D keep lr. It returns with j 0x8013DC58.
//   0x8013DC68 / 0x8013DC78 / 0x8013DC80  inline (Character.asm): the fighter-kind switch grows from 0x1B to 0x61
//               entries and its jump table moves to Character.entry_script.table (0x80498E40). 92 of its 97 words
//               point back into the vanilla arms of this function (kinds are only added to them); five point at
//               identical 24 B routines in the extension:
//                 kind 0x3A Marth.marth_entry_routine_      (0x8055F384)
//                 kind 0x3F Marina.marina_entry_routine_    (0x8056C344)
//                 kind 0x41 Goemon.goemon_entry_routine_    (0x80573C08)
//                 kind 0x46 Ebi.ebisumaru_entry_routine_    (0x8057D238)
//                 kind 0x4A Roy.roy_entry_routine_          (0x80587EE8)
//               each: a1 = entry.lr; if (a1 == -1) is_rotate = v1 (TRUE); j 0x8013DCCC (the Link arm, which reads
//               only a0 = &fp->entry_pos, still set from 0x8013DC18).
//               Entry 0x1C is null in the Remix table (the ROM would jr to 0); here it takes the default (no arm).
//
// Register contract (read from the ROM, 0x8013DBE0..0x8013DDDC and the six fragments):
//   Live-in: a0 = fighter_gobj only. The fragments read s0 = fp, v1 = 1 and a0 = &fp->entry_pos, all set by the
//   parent itself (s0 at 0x8013DBF0, v1 at 0x8013DBF4, a0 at 0x8013DC18); they write t6, at, a1.
//   s0 = fp and s1 = fighter_gobj hold the vanilla values at every call (the compiled C keeps the same allocation).
//   Live-out: none (void); callers reload their own registers.
#include <ft/fighter.h>
#include <gr/ground.h>
#include "rmx.h"

extern void ftCommonAppearInitStatusVars(GObj *fighter_gobj);

#ifdef PORT
extern int port_fighter_entry_appear(int, int);
extern void port_fighter_entry_make_effect(int, struct FTStruct *);
#else
extern s32 rmxCharacterEntryActionTable[/* 0x61 */][2];            // Character.entry_action.table

extern u32 rmxCharacterEntryScriptTable[/* 0x61 */];              // Character.entry_script.table: one arm address per kind
extern u8 rmxMarthEntryRoutine[];                                  // Marth.marth_entry_routine_
extern u8 rmxMarinaEntryRoutine[];                                 // Marina.marina_entry_routine_
extern u8 rmxGoemonEntryRoutine[];                                 // Goemon.goemon_entry_routine_
extern u8 rmxEbiEntryRoutine[];                                    // Ebi.ebisumaru_entry_routine_
extern u8 rmxRoyEntryRoutine[];                                    // Roy.roy_entry_routine_

// The Link arm inside the parent, where the five entry routines jump (j 0x8013DCCC)
#define RMX_ARM_LINK        0x8013DCCC

// The kinds Remix adds to the fighter-kind switch (0x1B..0x60): `sltiu at, a1, 0x61`, then `jr` through
// Character.entry_script.table (0x80498E40). Each word is the address of an arm of the parent (or its exit) or of one
// of five identical 24 B entry routines in the extension (Marth, Marina, Goemon, Ebisumaru, Roy), which do
// a1 = entry.lr; if (a1 == -1) is_rotate = TRUE; then jump to the Link arm.
// This returns the first kind whose table word is the same arm. Table words 0x00..0x1A are the vanilla arm of each
// vanilla kind (checked against the ROM), so a result below 0x1B makes the parent's own switch run that arm from the
// parent's frame, as the ROM's `jr` does (the callees then build their frames at the same stack addresses as in the
// ROM). The scan ends at the latest at fp->fkind itself (or at kind 5, Link, for an entry routine). The exit word
// 0x8013DD68 finds a vanilla exit kind (0x0B), and the null word of kind 0x1C (the ROM would jr to 0) finds 0x1C
// itself; kinds >= 0x61 return 0x1B. Both take the parent's default: no arm.
// It is its own routine only for the register contract: with the added kinds inside the parent, IDO stops giving
// fighter_gobj a saved register, and the vanilla parent holds s0 = fp and s1 = fighter_gobj at every call (Remix hooks
// inside the efManager entry routines read s0 as fp). It is a leaf (no stack frame, no call): it leaves nothing on the
// thread stack.
static s32 rmxAppearEntryKind(FTStruct *fp)
{
    u32 arm;
    s32 kind;

    if ((u32)fp->fkind >= 0x61)
    {
        return 0x1B;
    }
    arm = rmxCharacterEntryScriptTable[fp->fkind];

    if ((arm == (u32)rmxMarthEntryRoutine) || (arm == (u32)rmxMarinaEntryRoutine) || (arm == (u32)rmxGoemonEntryRoutine) || (arm == (u32)rmxEbiEntryRoutine) || (arm == (u32)rmxRoyEntryRoutine))
    {
        // the entry routine's store, then its j 0x8013DCCC (the Link arm)
        if (fp->status_vars.common.entry.lr == -1)
        {
            fp->status_vars.common.entry.is_rotate = TRUE;
        }
        arm = RMX_ARM_LINK;
    }
    kind = 0;

    while (rmxCharacterEntryScriptTable[kind] != arm)
    {
        kind++;
    }
    return kind;
}

#endif
void rmxHP_ftCommonAppearSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    s32 status_id;
    s32 entry_id;
#ifdef PORT
#else
    GObj *boss_target_gobj;

#endif
    entry_id = (fp->lr == +1) ? 0 : 1;

    fp->entry_pos = DObjGetStruct(fighter_gobj)->translate.vec.f;

    fp->status_vars.common.entry.is_rotate = FALSE;

    fp->status_vars.common.entry.lr = fp->lr;

    // Sonic.sonic_facing_ (0x80563BE0): kinds that keep their facing through the entry
    if (fp->fkind < 0x4D)
    {
        if (fp->fkind < 0x0E)
        {
            fp->lr = 0;
        }
        else if ((fp->fkind >= 0x1A) && (fp->fkind != 0x3B) && (fp->fkind != 0x3D))
        {
            fp->lr = 0;
        }
    }
    fp->status_vars.common.entry.floor_line_id = fp->coll_data.floor_line_id;

#ifdef PORT
    status_id = port_fighter_entry_appear(fp->fkind, entry_id);
    port_fighter_entry_make_effect(fp->fkind, fp);
#else
    status_id = rmxCharacterEntryActionTable[fp->fkind][entry_id];

    // The vanilla arms (kinds 0x00..0x1A), unchanged; an added kind takes the arm its table word names.
    // entry_id is dead here and is reused for the kind on purpose: a fifth local takes a stack slot and moves the
    // Link arm's spill of &fp->entry_pos from the vanilla 0x2C(sp) to 0x28(sp), a dead-stack word the ROM never writes.
    entry_id = fp->fkind;

    if (entry_id >= 0x1B)
    {
        entry_id = rmxAppearEntryKind(fp);
    }
    switch (entry_id)
    {
    case nFTKindMario:
    case nFTKindLuigi:
    case nFTKindMMario:
        efManagerMarioEntryDokanMakeEffect(&fp->entry_pos, fp->fkind);
        break;

    case nFTKindFox:
        efManagerFoxEntryArwingMakeEffect(&fp->entry_pos, fp->status_vars.common.entry.lr);
        break;

    case nFTKindDonkey:
    case nFTKindGDonkey:
        efManagerDonkeyEntryTaruMakeEffect(&fp->entry_pos);
        break;

    case nFTKindSamus:
        efManagerSamusEntryPointMakeEffect(&fp->entry_pos);
        break;

    case nFTKindLink:
        efManagerLinkEntryWaveMakeEffect(&fp->entry_pos);
        efManagerLinkEntryBeamMakeEffect(&fp->entry_pos);
        break;

    case nFTKindYoshi:
        efManagerYoshiEntryEggMakeEffect(&fp->entry_pos);
        break;

    case nFTKindKirby:
        efManagerKirbyEntryStarMakeEffect(&fp->entry_pos, fp->status_vars.common.entry.lr);
        break;

    case nFTKindPikachu:
    case nFTKindPurin:
        efManagerMBallThrownMakeEffect(&fp->entry_pos, fp->status_vars.common.entry.lr);
        break;

    case nFTKindCaptain:
        if (fp->status_vars.common.entry.lr == -1)
        {
            fp->status_vars.common.entry.is_rotate = TRUE;
        }
        efManagerCaptainEntryCarMakeEffect(&fp->entry_pos, fp->status_vars.common.entry.lr);
        break;

    case nFTKindBoss:
        boss_target_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];

        while (boss_target_gobj != NULL)
        {
            if (boss_target_gobj != fighter_gobj) 
            {
                break; // This assumes Master Hand has found its target, since it is not his own object
            }
            else boss_target_gobj = boss_target_gobj->link_next;
        }
        fp->passive_vars.boss.p->target_gobj = boss_target_gobj;

        break;

    default:
        break;
    }
#endif
    mpCommonSetFighterAir(fp);
    ftMainSetStatus(fighter_gobj, status_id, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
    ftCommonAppearInitStatusVars(fighter_gobj);

    fp->status_vars.common.entry.entry_wait = FTCOMMON_ENTRY_WAIT;

    fp->motion_vars.flags.flag1 = 0;
    fp->motion_vars.flags.flag2 = 0;
    fp->motion_vars.flags.flag0 = 0;

    if ((fp->fkind == nFTKindCaptain) && (fp->status_vars.common.entry.lr == -1))
    {
        ftParamMoveDLLink(fighter_gobj, 1);
    }
}
