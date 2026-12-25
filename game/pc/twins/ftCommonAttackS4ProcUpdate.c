/* SRD twin of src/remix/hook-parents/ftCommonAttackS4ProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: c03ae3742a35c33fd7852affee87a73c933a5ececc2ee6bcdce40a4129044c74
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftCommonAttackS4ProcUpdate -> BSR's ftCommonAttackS4ProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftCommonAttackS4ProcUpdate
#include <ft/fighter.h>
#include <it/item.h>
#include <reloc_data.h>
#include "rmx.h"

void rmxHP_ftCommonAttackS4ProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f offset;
    s32 fkind = fp->fkind;

    if ((fkind == nFTKindPikachu) || (fkind == nFTKindNPikachu) || (fkind == 0x2D) || (fkind == 0x32))
    {
        if ((fp->motion_vars.flags.flag1 != 0) || (fp->motion_vars.flags.flag2 != 0))
        {
            fp->status_vars.common.attack4.gfx_id += syUtilsRandIntRange((FTCOMMON_ATTACKS4_THUNDERSHOCK_GFX_ID_MAX - 1)) + 1;

            if (fp->status_vars.common.attack4.gfx_id >= FTCOMMON_ATTACKS4_THUNDERSHOCK_GFX_ID_MAX)
            {
                fp->status_vars.common.attack4.gfx_id -= FTCOMMON_ATTACKS4_THUNDERSHOCK_GFX_ID_MAX;
            }
            if (fp->motion_vars.flags.flag1 != 0)
            {
                fp->motion_vars.flags.flag1 = 0;

                offset.x = -FTCOMMON_ATTACKS4_THUNDERSHOCK_GFX_OFF_X;
                offset.z = FTCOMMON_ATTACKS4_THUNDERSHOCK_GFX_OFF_Z;
                offset.y = FTCOMMON_ATTACKS4_THUNDERSHOCK_GFX_OFF_Y;
            }
            if (fp->motion_vars.flags.flag2 != 0)
            {
                fp->motion_vars.flags.flag2 = 0;

                offset.x = FTCOMMON_ATTACKS4_THUNDERSHOCK_GFX_OFF_X;
                offset.z = FTCOMMON_ATTACKS4_THUNDERSHOCK_GFX_OFF_Z;
                offset.y = FTCOMMON_ATTACKS4_THUNDERSHOCK_GFX_OFF_Y;

            }
            gmCollisionGetFighterPartsWorldPosition(fp->joints[11], &offset);
            func_ovl2_800EE018(fp->joints[nFTPartsJointTopN], &offset);

            if (efManagerPikachuThunderShockMakeEffect(fighter_gobj, &offset, fp->status_vars.common.attack4.gfx_id) != NULL)
            {
                fp->is_effect_attach = TRUE;
            }
        }
        // Fallthrough (vanilla switch): the Pikachu family also runs the reflect block (0x8014FF78)
    }
    if ((fkind == nFTKindPikachu) || (fkind == nFTKindNPikachu) || (fkind == 0x2D) || (fkind == 0x32) ||
        (fkind == nFTKindNess) || (fkind == nFTKindNNess) || (fkind == 0x25) || (fkind == 0x26) || (fkind == 0x4E))
    {
        if ((fp->motion_vars.flags.flag1 != 0) && !(fp->is_reflect))
        {
            fp->is_reflect = TRUE;
        }
        if ((fp->motion_vars.flags.flag1 == 0) && (fp->is_reflect))
        {
            fp->is_reflect = FALSE;
        }
    }
    ftAnimEndSetWait(fighter_gobj);
}
