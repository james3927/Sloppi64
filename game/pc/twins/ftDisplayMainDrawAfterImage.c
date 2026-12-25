/* SRD twin of src/remix/hook-parents/ftDisplayMainDrawAfterImage.c (written by make_twin.py).
 * source-sha256-lf: cd6d358bc1a7140d9999aaa4cf153889764801b17146e3e7f2f11c67dcca4fa4
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ftDisplayMainDrawAfterImage -> BSR's ftDisplayMainDrawAfterImage through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ftDisplayMainDrawAfterImage (vanilla 0x800F1020, ovl2, ROM 0x06C820, 1992 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/ft/ftdisplaymain.c, with the one Remix 2.0.1 patch inside it folded in:
//
//   0x800F1060  SwordTrail.draw_trail_  (src/SwordTrail.asm:257, fragment 0x80509398)
//               `j`, replaces `lbu v0, 0xA9C(a0)` (done by the fragment); `move s2, a0` stays in the delay slot.
//               For a sword trail id (fp->afterimage.is_itemswing) in [2, new_trail_count + 2) it takes the start and
//               end positions and the two colour pointers from SwordTrail.sword_trail_table[id], sets the rest up as
//               the vanilla case 0 (alpha 255/0, rotate step, the two display lists) and returns to 0x800F1130, after
//               the vanilla switch. Other ids return to 0x800F1068 and run the vanilla switch.
//
// Rule 2 scan: the only Remix `j`s into the interior of [0x800F1020, 0x800F17E8) are the fragment's `j 0x800F1068`
// and `j 0x800F1130`.
// Live-in registers: none beyond a0 (fp); the fragment reads only a0 and writes registers the parent itself sets.
#include <ft/fighter.h>
#include <sys/develop.h>
#include "rmx.h"

#define RMX_SWORD_TRAIL_FIRST   2       // ids 0 and 1 are the vanilla sword and item trails
#define RMX_SWORD_TRAIL_END     23      // SwordTrail.new_trail_count (21) + 2

typedef struct rmxSwordTrail            // SwordTrail.struct
{
    u16 character;                      // 0x00 (read by initial_setup_, not here)
    u8 model_part;                      // 0x02
    u8 axis;                            // 0x03
    SYColorRGBA colour_1;               // 0x04
    SYColorRGBA colour_2;               // 0x08
    f32 start_pos;                      // 0x0C
    f32 end_pos;                        // 0x10

} rmxSwordTrail;

extern rmxSwordTrail *rmxSwordTrailTable[];     // SwordTrail.sword_trail_table
extern SYColorRGBA dFTDisplayMainDefaultAfterImageColor1;
extern SYColorRGBA dFTDisplayMainDefaultAfterImageColor2;
extern SYColorRGBA dFTDisplayMainItemAfterImageColor1;
extern SYColorRGBA dFTDisplayMainItemAfterImageColor2;
extern Gfx dFTDisplayMainAfterImageVertexDL[];
extern Gfx dFTDisplayMainAfterImageTriangleDL[];

void rmxHP_ftDisplayMainDrawAfterImage(FTStruct *fp)
{
    s32 i, j;
    s32 next_index;
    s32 index;
    Vtx *base_p_vtx;
    Vtx *p_vtx;
    s32 vtx_count;
    s32 add_alpha;
    s32 base_alpha;
    f32 var_f20;
    f32 var_f22;
    f32 rotate;
    SYColorRGBA *color1, *color2;
    Gfx *vtx_dl, *tri_dl;
    FTAfterImage *afterimage;
    Vec3f spC8;
    FTAfterImage *next_afterimage;
    s32 alpha;
    f32 scale;
    s32 alphainc;
    Vec3f spAC;

    index = fp->afterimage.desc_id;

    // SwordTrail.draw_trail_ (SwordTrail.asm:257): custom trail ids skip the vanilla switch
    if ((fp->afterimage.is_itemswing >= RMX_SWORD_TRAIL_FIRST) && (fp->afterimage.is_itemswing < RMX_SWORD_TRAIL_END))
    {
        rmxSwordTrail *trail = rmxSwordTrailTable[fp->afterimage.is_itemswing];

        var_f20 = trail->start_pos;
        var_f22 = trail->end_pos;

        add_alpha = 0;
        base_alpha = 0xFF;

        rotate = F_CLC_DTOR32(30.0F);

        color1 = &trail->colour_1;
        color2 = &trail->colour_2;

        vtx_dl = dFTDisplayMainAfterImageVertexDL;
        tri_dl = dFTDisplayMainAfterImageTriangleDL;
    }
    else switch (fp->afterimage.is_itemswing)
    {
    case FALSE:
        var_f20 = 50.0F;
        var_f22 = 250.0F;

        add_alpha = 0;
        base_alpha = 0xFF;

        rotate = F_CLC_DTOR32(30.0F); // 0.5235988F

        color1 = &dFTDisplayMainDefaultAfterImageColor1;
        color2 = &dFTDisplayMainDefaultAfterImageColor2;

        vtx_dl = dFTDisplayMainAfterImageVertexDL;
        tri_dl = dFTDisplayMainAfterImageTriangleDL;
        break;

    case TRUE:
        var_f20 = 80.0F;
        var_f22 = 580.0F;

        add_alpha = 0;
        base_alpha = 0xFF;

        rotate = F_CLC_DTOR32(30.0F); // 0.5235988F

        color1 = &dFTDisplayMainItemAfterImageColor1;
        color2 = &dFTDisplayMainItemAfterImageColor2;

        vtx_dl = dFTDisplayMainAfterImageVertexDL;
        tri_dl = dFTDisplayMainAfterImageTriangleDL;
        break;
    }
    base_p_vtx = p_vtx = (Vtx*)gSYTaskmanGraphicsHeap.ptr;

    if (index != 0)
    {
        index = index - 1;
    }
    else index = ARRAY_COUNT(fp->afterimage.desc) - 1;

    for (i = fp->afterimage.drawstatus - 1; i >= 0; index = next_index, i--)
    {
        afterimage = &fp->afterimage.desc[index];

        alpha = (((base_alpha - add_alpha) / (fp->afterimage.drawstatus - 1)) * i) + add_alpha;

        p_vtx->v.ob[0] = (afterimage->translate_x + (afterimage->vec.x * var_f20));
        p_vtx->v.ob[1] = (afterimage->translate_y + (afterimage->vec.y * var_f20));
        p_vtx->v.ob[2] = (afterimage->translate_z + (afterimage->vec.z * var_f20));

        p_vtx->v.flag = 0;

        p_vtx->v.tc[0] = p_vtx->v.tc[1] = 0;

        p_vtx->v.cn[0] = color1->r;
        p_vtx->v.cn[1] = color1->g;
        p_vtx->v.cn[2] = color1->b;
        p_vtx->v.cn[3] = alpha;

        p_vtx = (gSYTaskmanGraphicsHeap.ptr = (Vtx*)gSYTaskmanGraphicsHeap.ptr + 1);

        p_vtx->v.ob[0] = (afterimage->translate_x + (afterimage->vec.x * var_f22));
        p_vtx->v.ob[1] = (afterimage->translate_y + (afterimage->vec.y * var_f22));
        p_vtx->v.ob[2] = (afterimage->translate_z + (afterimage->vec.z * var_f22));

        p_vtx->v.flag = 0;

        p_vtx->v.tc[0] = p_vtx->v.tc[1] = 0;

        p_vtx->v.cn[0] = color2->r;
        p_vtx->v.cn[1] = color2->g;
        p_vtx->v.cn[2] = color2->b;
        p_vtx->v.cn[3] = alpha;

        p_vtx = (gSYTaskmanGraphicsHeap.ptr = (Vtx*)gSYTaskmanGraphicsHeap.ptr + 1);

        if (i != 0)
        {
            if (index != 0)
            {
                next_index = index - 1;
            }
            else next_index = ARRAY_COUNT(fp->afterimage.desc) - 1;

            next_afterimage = &fp->afterimage.desc[next_index];

            if (syVectorNormCross3D(&afterimage->vec, &next_afterimage->vec, &spC8) != NULL)
            {
                f32 f_angle_diff = syVectorAngleDiff3D(&afterimage->vec, &next_afterimage->vec);
                s32 target_angle = f_angle_diff / rotate;

                if (target_angle != 0)
                {
                    s16 n_ai_x;
                    s16 vtx_x;
                    s16 vtx_y;
                    s16 vtx_z;
                    s16 n_ai_y;
                    s16 n_ai_z;

                    target_angle++;

                    scale = 1.0F / (target_angle);

                    n_ai_x = afterimage->translate_x;
                    n_ai_y = afterimage->translate_y;
                    n_ai_z = afterimage->translate_z;

                    f_angle_diff *= scale;

                    vtx_x = ((next_afterimage->translate_x - n_ai_x) * scale);
                    vtx_y = ((next_afterimage->translate_y - n_ai_y) * scale);
                    vtx_z = ((next_afterimage->translate_z - n_ai_z) * scale);

                    spAC = afterimage->vec;

                    alphainc = (((((base_alpha - add_alpha) / (fp->afterimage.drawstatus - 1)) * (i - 1)) + add_alpha) - alpha) * scale;

                    for (j = 0; j < target_angle - 1; j++)
                    {
                        n_ai_x += vtx_x;
                        n_ai_y += vtx_y;
                        n_ai_z += vtx_z;

                        syVectorRotateAbout3D(&spAC, &spC8, f_angle_diff);

                        alpha += alphainc;

                        p_vtx->v.ob[0] = (n_ai_x + (spAC.x * var_f20));
                        p_vtx->v.ob[1] = (n_ai_y + (spAC.y * var_f20));
                        p_vtx->v.ob[2] = (n_ai_z + (spAC.z * var_f20));

                        p_vtx->v.flag = 0;

                        p_vtx->v.tc[0] = p_vtx->v.tc[1] = 0;

                        p_vtx->v.cn[0] = color1->r;
                        p_vtx->v.cn[1] = color1->g;
                        p_vtx->v.cn[2] = color1->b;
                        p_vtx->v.cn[3] = alpha;

                        p_vtx = (gSYTaskmanGraphicsHeap.ptr = (Vtx*)gSYTaskmanGraphicsHeap.ptr + 1);

                        p_vtx->v.ob[0] = (n_ai_x + (spAC.x * var_f22));
                        p_vtx->v.ob[1] = (n_ai_y + (spAC.y * var_f22));
                        p_vtx->v.ob[2] = (n_ai_z + (spAC.z * var_f22));

                        p_vtx->v.flag = 0;

                        p_vtx->v.tc[0] = p_vtx->v.tc[1] = 0;

                        p_vtx->v.cn[0] = color2->r;
                        p_vtx->v.cn[1] = color2->g;
                        p_vtx->v.cn[2] = color2->b;
                        p_vtx->v.cn[3] = alpha;

                        p_vtx = (gSYTaskmanGraphicsHeap.ptr = (Vtx*)gSYTaskmanGraphicsHeap.ptr + 1);
                    }
                }
            }
        }
    }
    vtx_count = ((uintptr_t)p_vtx - (uintptr_t)base_p_vtx) / (sizeof(*p_vtx) | sizeof(*base_p_vtx));

    gSPDisplayList(gSYTaskmanDLHeads[1]++, vtx_dl);
    gSPVertex(gSYTaskmanDLHeads[1]++, base_p_vtx, vtx_count, 0);

    for (i = 0; i < (vtx_count - 2); i += 2)
    {
        gSP2Triangles(gSYTaskmanDLHeads[1]++, i, i + 1, i + 2, FALSE, i + 1, i + 3, i + 2, FALSE);
    }
    gSPDisplayList(gSYTaskmanDLHeads[1]++, tri_dl);
}

