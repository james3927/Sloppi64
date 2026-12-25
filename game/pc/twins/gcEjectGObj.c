/* SRD twin of src/remix/hook-parents/gcEjectGObj.c (written by make_twin.py).
 * source-sha256-lf: 134747c24144ef109946b8f65416870d359570a0e61308b2072e7fa1a9e58cea
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_gcEjectGObj -> BSR's gcEjectGObj through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: gcEjectGObj (main, 196 bytes).
// Vanilla body from ssb-decomp-re src/sys/objman.c with Remix 2.0.1 SonicNSP.destroyed_target_fix_ folded in.
#include <sys/obj.h>
#include <ft/fighter.h>
#include "rmx.h"

extern GObj *gGCCommonLinks[];
extern GObj *gGCCurrentCommon;
extern s32 sGCRunStatus;

extern void gcEndProcessAll(GObj *gobj); RMX_XL(gcEndProcessAll, srdEjectEndProcessAll)
extern void gcRemoveDObjAll(GObj *gobj);
extern void gcRemoveSObjAll(GObj *gobj);
extern void gcEjectCamera(CObj *cobj);
extern void gcRemoveGObjFromDLLinkedList(GObj *gobj);
extern void gcRemoveGObjFromLinkedList(GObj *gobj);
extern void gcSetGObjPrevAlloc(GObj *gobj);

void rmxHP_gcEjectGObj(GObj *gobj)
{
    if (gobj == NULL)
    {
        sGCRunStatus = 2;
        return;
    }

    if ((gobj->id == 0x3F5) || (gobj->id == 0x3E8))
    {
        GObj *fgobj = gGCCommonLinks[3];
        while (fgobj != NULL)
        {
            FTStruct *fp = ftGetStruct(fgobj);
            if ((fp->fkind == 0x3D) || (fp->fkind == 0x3B))
            {
                if (*(GObj **)(RMX_FWA(GObj *, fp, 0xB18, srdBsrSonicNSPTarget, sizeof(GObj *))) == gobj)
                {
                    *(GObj **)(RMX_FWA(GObj *, fp, 0xB18, srdBsrSonicNSPTarget, sizeof(GObj *))) = NULL;
                }
            }
            fgobj = fgobj->link_next;
        }
    }

    if (gobj == gGCCurrentCommon)
    {
        sGCRunStatus = 2;
        return;
    }

    gcEndProcessAll(gobj);

    switch (gobj->obj_kind)
    {
    case nGCCommonAppendDObj: gcRemoveDObjAll(gobj); break;
    case nGCCommonAppendSObj: gcRemoveSObjAll(gobj); break;
    case nGCCommonAppendCamera: gcEjectCamera(CObjGetStruct(gobj)); break;
    }

    if (gobj->dl_link_id != GC_COMMON_MAX_DLLINKS)
    {
        gcRemoveGObjFromDLLinkedList(gobj);
    }

    gcRemoveGObjFromLinkedList(gobj);
    gcSetGObjPrevAlloc(gobj);
}
