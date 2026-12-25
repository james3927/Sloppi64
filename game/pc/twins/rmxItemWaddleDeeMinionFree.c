/* SRD twin of src/remix/callee/rmxItemWaddleDeeMinionFree.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 479cb129c4a5c1fb14b8d16dbfbda3533df73ccaf7a090ad71d5d6460c8686f1
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): Item.WaddleDee.minion_free_ (0x8044CB58), rmxItemWaddleDeeMinionFree from src/remix/verified/bs_009_item_waddle_dee_minion_free.c.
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
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
#ifdef PORT
#include <it/itremix/itremixwaddledee.h>
#include <it/itmap.h>
#include <mp/mpprocess.h>
#include <gm/gmcollision.h>
#include <stddef.h>
#endif
#include "rmx.h"
#ifdef PORT
extern GObj *sFTRemixDededeDSPFieldMinions[][2];
static void *srdFirstMinion(void) { return &sFTRemixDededeDSPFieldMinions[0][0]; }
static void *srdSecondMinion(void) { return &sFTRemixDededeDSPFieldMinions[0][1]; }
extern sb32 ftRemixDededeDSPIsLinked(GObj *, s32);
#endif
void rmxItemWaddleDeeMinionFree(GObj *item_gobj)
{
    ITStruct *ip = *(ITStruct **)(RMX_AT(item_gobj, 0x84, user_data.p));
    GObj *owner = *(GObj **)RMX_SX(ip, 0x1C4, item_vars, offsetof(ITRemixWaddleDeeVars, player_gobj));
    GObj *g = *(GObj **)RMX_DX(0x800466FC, &gGCCommonLinks[3]); /* gGCCommonLinks[fighter] */
    FTStruct *fp;

find:
    if (g == NULL)
    {
        return;
    }
    if (g != owner)
    {
        g = *(GObj **)RMX_AT(g, 4, link_next);
        goto find;
    }
    fp = *(FTStruct **)RMX_AT(owner, 0x84, user_data.p);
    if (*(s32 *)RMX_AT(fp, 8, fkind) != 0x40)
    {
        return;
    }
    if (*(GObj **)RMX_FWA(GObj *, fp, 0xB20, srdBsrDededeDSPMinion, sizeof(GObj *)) == item_gobj)
    {
        *(GObj **)RMX_FWA(GObj *, fp, 0xB20, srdBsrDededeDSPMinion, sizeof(GObj *)) = NULL;
    }
    if (*(GObj **)RMX_FWA(GObj *, fp, 0xADC, srdFirstMinion, 2 * sizeof(GObj *)) == item_gobj)
    {
        *(GObj **)RMX_FWA(GObj *, fp, 0xADC, srdFirstMinion, 2 * sizeof(GObj *)) = NULL;
        *(GObj **)RMX_FWA(GObj *, fp, 0xADC, srdFirstMinion, 2 * sizeof(GObj *)) = *(GObj **)RMX_FWA(GObj *, fp, 0xAE0, srdSecondMinion, 2 * sizeof(GObj *));
        *(GObj **)RMX_FWA(GObj *, fp, 0xAE0, srdSecondMinion, 2 * sizeof(GObj *)) = NULL;
    }
    else if (*(GObj **)RMX_FWA(GObj *, fp, 0xAE0, srdSecondMinion, 2 * sizeof(GObj *)) == item_gobj)
    {
        *(GObj **)RMX_FWA(GObj *, fp, 0xAE0, srdSecondMinion, 2 * sizeof(GObj *)) = NULL;
    }
}
