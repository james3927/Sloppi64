/* SRD twin of src/remix/hook-parents/ftCommonAttack12SetStatus.c (written by make_twin.py).
 * source-sha256-lf: bb4fe1c2f6eed62476422d03858a90897a04d62dcd1593234e7bacf2b7a30852
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAttack12SetStatus -> BSR's ftCommonAttack12SetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonAttack12SetStatus (ft/ftcommon/ftcommonattack1.c, ovl3 vram 0x8014EAD8, rom 0x0C9518, 216 bytes).
// Folds Remix 2.0.1 hook + relocated jump table:
//   0x8014EAD8 j 0x8055C620 Mewtwo.rapid_jab_patch_ (64 B) + delay nop @ 0x8014EADC
//   0x8014EB2C sltiu at, t7, 97; 0x8014EB40/48 relocated table Character.jab_3_timer.table (0x80497230)
//   table_frag Lanky.set_jab_3_timer_ (0x8058C0D0, 16 B) for fkind 76
#include <ft/fighter.h>
#include "rmx.h"

extern sb32 ftCommonGetCheckInterruptCommon(GObj *fighter_gobj);
extern void ftCommonAttack100StartSetStatus(GObj *fighter_gobj);
extern u32 rmxCharJab3TimerTable[];
extern u8 rmxLankySetJab3Timer[];
extern u8 rmxAttack12Return[];

void rmxHP_ftCommonAttack12SetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    if (fp->fkind == 0x39 || fp->fkind == 0x59)
    {
        ftCommonAttack100StartSetStatus(fighter_gobj);
        return;
    }

    if (ftCommonGetCheckInterruptCommon(fighter_gobj) == FALSE)
    {
        ftMainSetStatus(fighter_gobj, nFTCommonStatusAttack12, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);
        ftMainPlayAnimEventsAll(fighter_gobj);

        fp->motion_vars.flags.flag1 = 0;
        fp->status_vars.common.attack1.is_goto_followup = FALSE;
        fp->attack1_status_id = fp->status_id;

        if ((u32)fp->fkind < 97)
        {
            u32 tgt = rmxCharJab3TimerTable[fp->fkind];

            if (tgt == RMX_JAB_TAG(rmxLankySetJab3Timer))
            {
                fp->attack1_followup_frames = 42.0F;
            }
            else if (tgt != RMX_JAB_TAG(rmxAttack12Return))
            {
                fp->attack1_followup_frames = 24.0F;
            }
        }
    }
}
