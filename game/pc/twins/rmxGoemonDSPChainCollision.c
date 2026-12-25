/* SRD twin of pc/callee/rmxGoemonDSPChainCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: e5c2bcee6120e74b7c5eaa3a6e80b6a58bed38ef80987c13c22474ad67df8dd1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): GoemonDSP.chain_collision_ (0x8057224C), rmxGoemonDSPChainCollision from src/remix/verified/turbo_goemon_dsp_chain_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#include "rmx.h"
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
extern void gmCollisionGetFighterPartsWorldPosition(DObj *dobj, Vec3f *pos);
s32 rmxGoemonDSPChainCollision(GObj *fighter_gobj)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    Vec3f pos;
#ifdef PORT
    MPCollData coll;
    extern s32 srdGoemonDetectChainWalls(MPCollData *);
#else
    u32 coll[53];
    u32 *src;
    s32 i;
#endif

    pos.x = 0.0F;
    pos.y = 0.0F;
    pos.z = 0.0F;
    gmCollisionGetFighterPartsWorldPosition((DObj *)RMX_AM(RMX_FP_PTR, fp, 0x94C, joints[25]), &pos);

    fp = ftGetStruct(fighter_gobj);
#ifdef PORT
    /* The 53-word N64 copy includes pointers. Copy the host record by value
     * and rebase both interior references before calling the wall detector. */
    coll = fp->coll_data;
    coll.p_translate = &pos;
    coll.map_coll.top = 10.0F;
    coll.map_coll.center = 5.0F;
    coll.map_coll.bottom = 0.0F;
    coll.map_coll.width = 40.0F;
    coll.p_map_coll = &coll.map_coll;
    return srdGoemonDetectChainWalls(&coll);
#else
    src = (u32 *)((u8 *)fp + 0x78);
    coll[0] = (u32)&pos;
    for (i = 1; i <= 52; i++)
    {
        coll[i] = src[i];
    }

    coll[0x38 / 4] = 0x41200000U;
    coll[0x3C / 4] = 0x40A00000U;
    coll[0x40 / 4] = 0;
    coll[0x44 / 4] = 0x42200000U;
    coll[0x48 / 4] = (u32)&coll[0x38 / 4];

    return ((s32 (*)(void *, GObj *, s32))0x805722E8)(coll, fighter_gobj, 0);
#endif
}
