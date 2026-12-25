/* SRD twin of src/remix/hook-parents/ftYoshiSpecialLwLandingProcUpdate.c (written by make_twin.py).
 * source-sha256-lf: b7dfa7dd9004a898c5a87055a5f936a75578b1622009f09dc63d85db61162030
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftYoshiSpecialLwLandingProcUpdate -> BSR's ftYoshiSpecialLwLandingProcUpdate through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
/* Vanilla ftyoshispeciallw.c with BowserDSP.skip_projectile_ folded
 * into the call to wpYoshiStarMakeStars (BowserSpecial.asm:1158). */
#include <ft/fighter.h>
#include <wp/weapon.h>
#include "rmx.h"

#define RMX_FKIND_BOWSER   0x34
#define RMX_FKIND_GBOWSER  0x35

/* Leaf check so wpYoshiStarMakeStars is called directly from the parent
 * (preserving the 0xD0 callee stack depth expected by PikaShared). */
static s32 rmxYoshiCanSpawnStars(GObj *fighter_gobj)
{
    s32 fkind = ftGetStruct(fighter_gobj)->fkind;

    return (fkind != RMX_FKIND_BOWSER) && (fkind != RMX_FKIND_GBOWSER);
}

void rmxHP_ftYoshiSpecialLwLandingProcUpdate(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f pos;

    if (fp->motion_vars.flags.flag0 != 0)
    {
        fp->motion_vars.flags.flag0 = 0;

        pos.x = 0.0F;
        pos.y = 0.0F;
        pos.z = 0.0F;

        gmCollisionGetFighterPartsWorldPosition(fp->joints[FTYOSHI_YOSHIBOMB_STAR_SPAWN_JOINT], &pos);
        if (rmxYoshiCanSpawnStars(fighter_gobj) != 0)
        {
            wpYoshiStarMakeStars(fighter_gobj, &pos);
        }
    }
    ftAnimEndCheckSetStatus(fighter_gobj, ftCommonWaitSetStatus);
}