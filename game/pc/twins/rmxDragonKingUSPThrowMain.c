/* SRD twin of pc/callee/rmxDragonKingUSPThrowMain.c (DragonKingUSP.throw_main_)
 * source-sha256-lf: 541f095545d12e8df7b6c14866e3e84b89bd9a445414ba566425f937133b49f8 */
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH56_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftchar/ftness/ftnessfunctions.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <gm/gmcollision.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
RMX_DK_CLOAK_DECL();
#endif
void rmxDragonKingUSPThrowMain(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);

    ftCommonThrowProcUpdate(fighter_gobj);

    if (fp->motion_vars.flags.flag0 == 1)
    {
        fp->damage_heal += 1;

        if (fp->catch_gobj != NULL)
        {
            FTStruct *victim_fp = ftGetStruct(fp->catch_gobj);

            if (victim_fp->star_invincible_tics == 0)
            {
                if (RMX_DK_CLOAK(victim_fp->player) == 0)
                {
                    ftParamUpdateDamage(victim_fp, 1);
                }
            }
        }
    }
}
