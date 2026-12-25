/* SRD twin of src/remix/hook-parents/ftParamSetTexturePartID.c (written by make_twin.py).
 * source-sha256-lf: 821b7929167598c53ca7142aed41a0738a9a701d37e530aab612632ba6d639e1
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftParamSetTexturePartID -> BSR's ftParamSetTexturePartID through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftParamSetTexturePartID (vanilla 0x800E962C, ovl2, ROM 0x064E2C, 132 bytes). Frameless leaf.
// Vanilla body from ref/ssb-decomp-re ft/ftparam.c with one Remix 2.0.1 patch folded in:
//   0x800E962C  Command.texture_form_fix_ (src/Command.asm:230, fragment 0x804700AC, 40 bytes), `j`: re-runs the two
//               displaced vanilla words, then returns at once (`jr ra`) when the fighter kind is 0x0D (Metal Mario),
//               so the "Set Texture Form" command has no effect on him.
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_FKIND_METAL 0x0D

void rmxHP_ftParamSetTexturePartID(GObj *fighter_gobj, s32 texturepart_id, s32 texture_id)
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    FTTexturePart *texturepart;
    s32 detail;
    DObj *joint;

    // Command.texture_form_fix_
    if (fp->fkind == RMX_FKIND_METAL)
    {
        return;
    }
    texturepart = &RMX_RTF(FTTexturePartContainer *, portFixupFTTexturePartContainer, fp->attr->textureparts_container)->textureparts[texturepart_id];
    detail = texturepart->detail[fp->detail_curr - nFTPartsDetailStart];
    joint = fp->joints[texturepart->joint_id];

    if (joint != NULL)
    {
        MObj *mobj = joint->mobj;

        s32 i = 0;

    loop:
        if (mobj != NULL)
        {
            if (i != detail)
            {
                mobj = mobj->next;

                i++;

                goto loop;
            }
            mobj->texture_id_curr = texture_id;

            fp->texturepart_status[texturepart_id].texture_id_curr = texture_id;

            fp->is_texturepart_modify = TRUE;
        }
    }
}
