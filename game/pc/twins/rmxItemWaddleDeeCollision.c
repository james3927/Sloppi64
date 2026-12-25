/* SRD twin of src/remix/callee/rmxItemWaddleDeeCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 74d7b7c489c9353bb7bd96c1ec18c4b43b74c0f796c4294bd2ee87c86ead4df7
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.WaddleDee.waddle_dee_collision_ (0x8044BEC8), rmxItemWaddleDeeCollision from src/remix/verified/b2_112_item_waddle_dee_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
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
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
#include <it/itremix/itremixwaddledee.h>
#include <it/itmap.h>
#include <mp/mpprocess.h>
#include <gm/gmcollision.h>
#include <stddef.h>
#endif
#include "rmx.h"
extern u8 dItemWaddleDeeMinionAttributes[];
#ifdef PORT
extern sb32 itRemixWaddleDeeMinionDetectCollision(MPCollData *, GObj *, u32);
static sb32 rmxItemWaddleDeeMinionDetectCollision(MPCollData *coll, GObj *g, u32 flags)
{
    return itRemixWaddleDeeMinionDetectCollision(coll, g, flags);
}
#else
extern sb32 rmxItemWaddleDeeMinionDetectCollision(MPCollData *coll_data, GObj *gobj, u32 flags);
#endif
#ifdef PORT
extern void itRemixWaddleDeeLandingInitial(GObj *);
static void rmxItemWaddleDeeMinionLandingInitial(GObj *g) { itRemixWaddleDeeLandingInitial(g); }
#else
extern void rmxItemWaddleDeeMinionLandingInitial(GObj *gobj);
#endif
sb32 rmxItemWaddleDeeCollision(GObj *gobj)
{
    /* Frame image of the asm's 0x58-byte frame (rules 7, 8, 11): IDO saves s0 0x18 / ra 0x1C and puts this
     * array at sp+0x28 (IDO, checked on the object), so frame[i] is sp+0x28+4*i and the frame is 0x58 like the asm. The asm keeps gobj at
     * 0x30(sp) (frame[2]) and the mpProcessUpdateMain result at 0x28(sp) (frame[0]); its ra 0x14 and s0/s1 save
     * slots 0x40/0x44 cannot be placed from C. */
#ifdef PORT
    volatile intptr_t frame[12];
#else
    volatile s32 frame[12];
#endif
    ITStruct *ip;

#ifdef PORT
    frame[2] = (intptr_t)gobj;
#else
    frame[2] = (s32)gobj;
#endif
    ip = *(ITStruct **)(RMX_AT(gobj, 0x84, user_data.p));
    frame[0] = mpProcessUpdateMain(
        (MPCollData *)RMX_AT(ip, 0x38, coll_data),
        rmxItemWaddleDeeMinionDetectCollision,
        gobj,
        0x0C21);
    itMapCheckCollideAllRebound(
        gobj,
        0x0421,
#ifdef PORT
        0.3F,
#else
        ((f32 *)dItemWaddleDeeMinionAttributes)[3],
#endif
        NULL);

    if (frame[0] != 0)
    {
        ip = *(ITStruct **)(RMX_AT(gobj, 0x84, user_data.p));
        if ((*(u16 *)RMX_AT(ip, 0x92, coll_data.mask_stat) & 0x0800) != 0)
        {
            rmxItemWaddleDeeMinionLandingInitial(gobj);
            ip = *(ITStruct **)RMX_AT(((GObj *)frame[2]), 0x84, user_data.p);
            RMX_AM(RMX_IT_S32, ip, 0x10C, attack_coll.attack_state) = 1;
        }
    }
    return 0;
}
