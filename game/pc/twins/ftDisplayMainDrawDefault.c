/* SRD twin of src/remix/hook-parents/ftDisplayMainDrawDefault.c (written by make_twin.py).
 * source-sha256-lf: 0c6cacea94789a0a2b76b4179c3d398fbc0c0913c0687a7d011d527d6add11e6
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftDisplayMainDrawDefault -> BSR's ftDisplayMainDrawDefault through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftDisplayMainDrawDefault
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>
#include <sys/malloc.h>
#include <sys/matrix.h>
#include <sys/develop.h>
#include "rmx.h"

void rmxHP_ftDisplayMainDrawDefault(DObj *dobj)
{
    FTStruct *fp = ftGetStruct(dobj->parent_gobj);
    s32 sp58;
    s32 unused;
    Vec3f sp48;
    FTParts *parts;
    DObj *sibling_dobj;
    Gfx **dls;

    parts = ftGetParts(dobj);

    if (!(dobj->flags & DOBJ_FLAG_HIDDEN))
    {
        sp48 = gLBCommonScale;

        if (parts != NULL)
        {
            switch (parts->flags & 0xF)
            {
            case 0:
                sp58 = gcPrepDObjMatrix(gSYTaskmanDLHeads, dobj);

                /* JigglypuffKirbyShared.pokemon_hat_fix_1: any accessory except the Pikachu family (9, EPika 0x2D, JPika 0x32) */
                if ((parts != NULL) && (parts->gobj != NULL) &&
                    (fp->fkind != nFTKindPikachu) && (fp->fkind != 0x2D) && (fp->fkind != 0x32))
                {
                    ftDisplayMainDrawAccessory(fp, dobj, parts);
                }
                if ((dobj->dv != NULL) && !(dobj->flags & DOBJ_FLAG_NOTEXTURE))
                {
                    gcDrawMObjForDObj(dobj, gSYTaskmanDLHeads);
                    ftDisplayMainDecideFogDraw(parts->flags, fp);

                    gSPDisplayList(gSYTaskmanDLHeads[0]++, dobj->dl);
                }
                break;

            case 1:
                dls = dobj->dls;

                if ((dls != NULL) && (RMX_DL_AT(dls, 0) != NULL) && !(dobj->flags & DOBJ_FLAG_NOTEXTURE))
                {
                    ftDisplayMainDecideFogDraw(parts->flags, fp);

                    gSPDisplayList(gSYTaskmanDLHeads[0]++, RMX_DL_AT(dls, 0));
                }
                sp58 = gcPrepDObjMatrix(gSYTaskmanDLHeads, dobj);

                if ((dls != NULL) && (RMX_DL_AT(dls, 1) != NULL) && !(dobj->flags & DOBJ_FLAG_NOTEXTURE))
                {
                    gcDrawMObjForDObj(dobj, gSYTaskmanDLHeads);
                    ftDisplayMainDecideFogDraw(parts->flags, fp);

                    gSPDisplayList(gSYTaskmanDLHeads[0]++, RMX_DL_AT(dls, 1));
                }
                break;
            }
        }
        else
        {
            sp58 = gcPrepDObjMatrix(gSYTaskmanDLHeads, dobj);

            /* unpatched vanilla check; dead here (parts is NULL) */
            if ((parts != NULL) && (parts->gobj != NULL) && (fp->fkind == nFTKindPurin))
            {
                ftDisplayMainDrawAccessory(fp, dobj, parts);
            }
        }
        /* JigglypuffKirbyShared.pokemon_hat_fix_2: any accessory except the Purin family (0xA, EPuff 0x2F, JPuff 0x2E) */
        if ((parts != NULL) && (parts->gobj != NULL) &&
            (fp->fkind != nFTKindPurin) && (fp->fkind != 0x2F) && (fp->fkind != 0x2E))
        {
            ftDisplayMainDrawAccessory(fp, dobj, parts);
        }
        if (dobj->child != NULL)
        {
            ftDisplayMainDrawDefault(dobj->child);
        }
        if ((sp58 != FALSE) && ((dobj->parent == DOBJ_PARENT_NULL) || (dobj->sib_next != NULL)))
        {
            gSPPopMatrix(gSYTaskmanDLHeads[0]++, G_MTX_MODELVIEW);
        }
        gLBCommonScale = sp48;
    }
    if (dobj->sib_prev == NULL)
    {
        sibling_dobj = dobj->sib_next;

        while (sibling_dobj != NULL)
        {
            ftDisplayMainDrawDefault(sibling_dobj);

            sibling_dobj = sibling_dobj->sib_next;
        }
    }
}
