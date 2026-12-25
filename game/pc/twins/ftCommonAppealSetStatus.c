/* SRD twin of src/remix/hook-parents/ftCommonAppealSetStatus.c (written by make_twin.py).
 * source-sha256-lf: 06ca4d038ce07be5a1747e3a8f115e8977b6cdca7fdb1bbfef627886e0509547
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAppealSetStatus -> BSR's ftCommonAppealSetStatus through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_KIND_JKIRBY 0x30
#define RMX_TAUNT_ITEM_RANDOM 0x13

extern alSoundEffect *RMX_XN(func_800269C0_275C0)(u32 fgm_id);
extern s32 rmxAnnouncerToggle(void);
extern u64 rmxAnnouncerMain(s32 type, s32 count, u32 *calls);
extern u32 rmxTauntCall[];
extern u32 RMX_XN(rmxTauntSpawnItem)[];
extern u32 RMX_XN(rmxTauntItemTable)[];
extern void rmxItemCreateAndAssign(GObj *fighter_gobj, u32 item_id, u32 gfx, u32 sfx,
    u32, u32, u32, u32, u32, u32, u32 stack_item_id);

void rmxHP_ftCommonAppealSetStatus(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    GObj *player_gobj;
    u32 index, item_id;
    union
    {
        u64 both;
        struct { u32 v0, v1; } reg;
    } call;

    /* PokemonAnnouncer.taunt_announcement_ precedes the fighter kind load. */
    if (rmxAnnouncerToggle() == 0)
    {
        call.both = RMX_HEAL_CALL(rmxAnnouncerMain, 3, 1, rmxTauntCall);
        if (call.reg.v0 == 0)
        {
            func_800269C0_275C0(call.reg.v1);
        }
    }
    /* JigglypuffKirbyShared.kirby_taunt_fix_1 restores Kirby's ID for
     * the copy check and leaves the vanilla N-Kirby path intact. */
    if ((fp->fkind == nFTKindKirby) || (fp->fkind == RMX_KIND_JKIRBY) || (fp->fkind == nFTKindNKirby))
    {
        if ((fp->passive_vars.kirby.copy_id != nFTKindKirby) && (fp->passive_vars.kirby.is_ignore_losecopy == FALSE))
        {
            ftKirbySpecialNLoseCopy(fighter_gobj);
        }
    }
    ftMainSetStatus(fighter_gobj, nFTCommonStatusAppeal, 0.0F, 1.0F, FTSTATUS_PRESERVE_NONE);

    /* Item.taunt_spawn_item_ first replays the displaced flag clear. */
    fp->motion_vars.flags.flag1 = 0;
    index = RMX_TAUNT_INDEX(fp);
    player_gobj = fp->fighter_gobj;
    if ((index != 0) && (player_gobj != NULL))
    {
        if (index == RMX_TAUNT_ITEM_RANDOM)
        {
            index = syUtilsRandIntRange(RMX_TAUNT_ITEM_RANDOM);
            if (index == 0)
            {
                index = 1;
            }
        }
        item_id = RMX_TAUNT_KIND(index);
        /* The hammer check reads the caller's saved item ID at sp+0x28
         * (sp+0x38 after its own frame), the eleventh O32 argument. */
        rmxItemCreateAndAssign(player_gobj, item_id, TRUE, TRUE, 0, 0, 0, 0, 0, 0, item_id);
    }
}
