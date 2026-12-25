/* SRD twin of src/remix/callee/rmxSonicUSPMainAir.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 5e44038efa64dc83eadc6d1c3f79ced16254c2c1abb47ad9628e65a61e3847f1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicUSP.main_air_ (0x805602E4), rmxSonicUSPMainAir from src/remix/verified/sonic_usp_main_air.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BATCH47_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftchar/ftsamus/ftsamusfunctions.h>
#include <ft/ftchar/ftkirby/ftkirbyfunctions.h>
#include <mp/mpcommon.h>
#include <gm/gmcollision.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define SONIC_USP_Y_SPEED                       (129.0F) /* 0x43010000 */
#define SONIC_USP_SPRING_Y_OFFSET               (-228.0F) /* 0xC3640000 */
#ifdef PORT
extern void ftRemixSonicUSPSpringStageSetting(GObj *, Vec3f *);
static void rmxSonicUSPSpringStageSetting(GObj *g, Vec3f *pos, s32 unused)
{
    ftRemixSonicUSPSpringStageSetting(g, pos);
}
#else
extern void rmxSonicUSPSpringStageSetting(GObj *fighter_gobj, Vec3f *pos, s32 unused);
#endif
#endif /* _REMIX_FAMILY_TRANSLATE_BATCH47_H_ */
static void rmxSonicUSPUncoil(FTStruct *fp)
{
    MObj *img = *(MObj **)RMX_AT((*(DObj **)RMX_AT((*(GObj **)RMX_FWA(GObj *, fp, 0x0184, srdBsrSonicUSPSpringGObjs, sizeof(GObj *))), 0x74, obj)), 0x80, mobj);
    s16 idx = *(s16 *)RMX_AT(img, 0x80, texture_id_curr);

    if (idx & 1)
    {
        *(s16 *)RMX_AT(img, 0x80, texture_id_curr) = idx - 1;
        *(f32 *)RMX_AT(img, 0x88, palette_id) = (f32)(s16)(idx - 1);
    }
}
void rmxSonicUSPMainAir(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    volatile s32 pad_hi[7];
    FTStruct * volatile saved_fp;
    Vec3f spawn_pos;
    volatile s32 pad_a;
    volatile s32 pad_b;

#ifdef PORT
    if ((*(GObj **)RMX_FWA(GObj *, fp, 0x0184, srdBsrSonicUSPSpringGObjs, sizeof(GObj *))) == NULL)
#else
    if (*(u16 *)(RMX_AS(fp, 0x0184, motion_vars.flags.flag2, 2)) == 0)
#endif
    {
        spawn_pos.x = 0.0F;
        spawn_pos.z = 0.0F;
        spawn_pos.y = 0.0F;
        saved_fp = fp;
        gmCollisionGetFighterPartsWorldPosition(*(void **)(RMX_AT(fp, 0x08F8, joints[4])), &spawn_pos);
        fp = saved_fp;
        spawn_pos.z = 0.0F;
        spawn_pos.y += SONIC_USP_SPRING_Y_OFFSET;
        rmxSonicUSPSpringStageSetting(fighter_gobj, &spawn_pos, 0);
    }
    else if (fp->motion_vars.flags.flag0 != 0)
    {
#ifdef PORT
        extern sb32 ftRemixSonicUSPSpringIsAlive(GObj *);
        if (ftRemixSonicUSPSpringIsAlive((*(GObj **)RMX_FWA(GObj *, fp, 0x0184, srdBsrSonicUSPSpringGObjs, sizeof(GObj *)))))
#else
        if ((*(DObj **)RMX_AT((*(GObj **)RMX_FWA(GObj *, fp, 0x0184, srdBsrSonicUSPSpringGObjs, sizeof(GObj *))), 0x74, obj)) != NULL)
#endif
        {
            rmxSonicUSPUncoil(fp);
        }
        fp->physics.vel_air.y = SONIC_USP_Y_SPEED;
        fp->motion_vars.flags.flag0 = 0;
        RMX_FWMA(RMX_FP_S32, s32, fp, 0x0B18, srdBsrSonicUSPMovement, 4) = 1;
        RMX_FWM(RMX_FP_S32, s32, fp, 0x0ADC) = 1;
        if (RMX_FWMA(RMX_FP_S32, s32, fp, 0x0B1C, srdBsrSonicUSPGrounded, 4) == 0)
        {
            fp->jumps_used = fp->attr->jumps_max;
        }
    }
    if (fighter_gobj->anim_frame <= 0.0F)
    {
        mpCommonSetFighterWaitOrFall(fighter_gobj);
    }
}
