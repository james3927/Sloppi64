/* SRD twin of pc/callee/rmxEnvMapLookAtScreen.c (callee twin, written by make_callee.py).
 * source-sha256-lf: c99433a59a6d9875e6564879ed1c26bd9a7d276b70d270314fe2e52175b3cf1d
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SinglePlayer.env_mapping_fix_ (0x804EA004), rmxHP_func_8001663C from src/remix/hook-parents/func_8001663C.c.
#include <sys/obj.h>
#include <sys/taskman.h>
#include <sys/matrix.h>
#include <sys/video.h>
#ifndef PORT
#include <config.h>
#endif
#include "rmx.h"

#ifdef PORT
/* Only the CSS, results and ending comparisons at [0x804EA040,
 * 0x804EA070) are common to both paths. The host identifies preview
 * and Continue by scene. The separate Continue override remains in
 * sysRemixEnvMapAppendLookAt. The ROM still checks both file IDs. */
int rmxEnvMapLookAtScreen(int screen)
{
    if ((screen == 0x0E) || (screen == 0x31))
    {
        return 1;
    }
    if
    (
#else
extern s32 dGCCameraScissorTop;
extern s32 dGCCameraScissorBottom;
extern s32 dGCCameraScissorLeft;
extern s32 dGCCameraScissorRight;

extern u32 rmxCustomLighting1[];            // SinglePlayer.custom_lighting_1
extern u32 rmxCustomLighting2[];            // SinglePlayer.custom_lighting_2


void rmxHP_func_8001663C(Gfx **dls, CObj *cobj, s32 buffer_id)
{
    Gfx *dl = dls[0];
    Vp_t *viewport = &cobj->viewport.vp;
    s32 ulx, uly, lrx, lry;
    s32 screen;

    if ((buffer_id == 0) || (buffer_id == 1))
    {
        if (cobj->flags & 0x20)
        {
            syTaskmanAppendGfxUcodeLoad(dls, D_80046626);
            D_80046628 = 1;

            dl = dls[0];
        }
    }
    gSPViewport(dl++, viewport);

    ulx = (viewport->vtrans[0] / 4) - (viewport->vscale[0] / 4);
    uly = (viewport->vtrans[1] / 4) - (viewport->vscale[1] / 4);
    lrx = (viewport->vtrans[0] / 4) + (viewport->vscale[0] / 4);
    lry = (viewport->vtrans[1] / 4) + (viewport->vscale[1] / 4);

    if (ulx < (gSYVideoResWidth / GS_SCREEN_WIDTH_DEFAULT) * dGCCameraScissorLeft)
    {
        ulx = (gSYVideoResWidth / GS_SCREEN_WIDTH_DEFAULT) * dGCCameraScissorLeft;
    }
    if (uly < (gSYVideoResHeight / GS_SCREEN_HEIGHT_DEFAULT) * dGCCameraScissorTop)
    {
        uly = (gSYVideoResHeight / GS_SCREEN_HEIGHT_DEFAULT) * dGCCameraScissorTop;
    }
    if (lrx > gSYVideoResWidth - ((gSYVideoResWidth / GS_SCREEN_WIDTH_DEFAULT) * dGCCameraScissorRight))
    {
        lrx = gSYVideoResWidth - ((gSYVideoResWidth / GS_SCREEN_WIDTH_DEFAULT) * dGCCameraScissorRight);
    }
    if (lry > gSYVideoResHeight - ((gSYVideoResHeight / GS_SCREEN_HEIGHT_DEFAULT) * dGCCameraScissorBottom))
    {
        lry = gSYVideoResHeight - ((gSYVideoResHeight / GS_SCREEN_HEIGHT_DEFAULT) * dGCCameraScissorBottom);
    }
    gDPSetScissor(dl++, G_SC_NON_INTERLACE, ulx, uly, lrx, lry);

    lrx--, lry--;

    if (cobj->flags & COBJ_FLAG_ZBUFFER)
    {
        gDPPipeSync(dl++);
        gDPSetCycleType(dl++, G_CYC_FILL);
        gDPSetRenderMode(dl++, G_RM_NOOP, G_RM_NOOP2);
        gDPSetColorImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gSYVideoResWidth, gSYVideoZBuffer);
        gDPSetFillColor(dl++, GPACK_FILL16(GPACK_ZDZ(G_MAXFBZ, 0)));
        gDPFillRectangle(dl++, ulx, uly, lrx, lry);
    }
    // SinglePlayer.env_mapping_fix_ (SinglePlayer.asm:2551)
    screen = (*(u8*)RMX_VS(0x800A4AD0, gSCManagerSceneData));
    if
    (
        ((screen == 0xE) && ((**(u32**)0x800D6300) == 0xB)) ||
        ((screen != 0xE) &&
            (
#endif
            ((screen >= 0x10) && (screen < 0x15)) || (screen == 0x18) || (screen == 0x30)
#ifdef PORT
    )
    {
        return 1;
    }
    return 0;
#else
            ||
             ((screen == 1) && ((**(u32**)0x800D6300) == 0x4F))))
    )
    {
        dl[0].words.w0 = 0xDC08000A;        // G_MOVEMEM, G_MV_LIGHT
        dl[0].words.w1 = (u32)rmxCustomLighting1;
        dl[1].words.w0 = 0xDC08030A;
        dl[1].words.w1 = (u32)rmxCustomLighting2;
        dl += 2;
    }
    gDPPipeSync(dl++);
    gDPSetColorImage(dl++, G_IM_FMT_RGBA, gSYVideoColorDepth, gSYVideoResWidth, (void*)0x0F000000);

    if (cobj->flags & COBJ_FLAG_FILLCOLOR)
    {
        gDPSetCycleType(dl++, G_CYC_FILL);
        gDPSetRenderMode(dl++, G_RM_NOOP, G_RM_NOOP2);
        gDPSetFillColor(dl++, syVideoGetFillColor(cobj->color));
        gDPFillRectangle(dl++, ulx, uly, lrx, lry);
    }
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_1CYCLE);

    if ((buffer_id == 0) || (buffer_id == 2))
    {
        gDPSetRenderMode(dl++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
    }
    else gDPSetRenderMode(dl++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);

    dls[0] = dl;
#endif
}
