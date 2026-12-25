/* SRD twin of pc/callee/rmxRenderStringAlign.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 6501880a2e2a1b1c659da2d8b81bc776d4c83ba0959f5fa3ab3df25e18f91982
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
/* Render.draw_string_ (0x804011EC..0x8040125C), src/remix/verified/t137_render_draw_string.c. */
#include <ft/fighter.h>
#ifndef PORT
typedef struct RmxGlyph
{
    u8 width;
    u8 height;
    u16 unused;
    u32 footer_offset;
} RmxGlyph;

/* The saved arguments and two locals at offsets 0x08..0x30 in draw_string_. */
typedef struct RmxStringFrame
{
    u32 text;
    f32 x;
    f32 y;
    u32 color;
    f32 scale;
    s32 alignment;
    u32 type;
    s32 number_offset;
    GObj *gobj;
    const RmxGlyph *glyph;
    u32 blur;
} RmxStringFrame;

extern RmxGlyph *rmxRenderCharacterOffsetsAddress;
#define RMX_ALIGN (frame->alignment)
#define RMX_WIDTH (rmxRenderCharacterOffsetsAddress[*p - ' '].width)

#else
#include "remix/remix_hud_layer_rules.h"
#include "remix/remix_font_layout.h"
#define RMX_ALIGN (frame->align)
#define RMX_WIDTH ((remix_font_layout_has_glyph(*p, font->max_character) ? font->widths[*p] : REMIX_FONT_LAYOUT_SPACE_ADVANCE - 1))

#endif
#include "rmx.h"
#ifdef PORT
void rmxRenderStringAlign(RemixHudLayerString *frame, const RemixHudLayerFont *font)
#else
u32 rmxRenderStringAlign(RmxStringFrame *frame)
#endif
{
    const u8 *p;
    u32 width = 0;

    if (RMX_ALIGN != 0)
    {
        for (p = (const u8 *)frame->text; *p != 0; p++)
        {
            width += RMX_WIDTH + 1;
        }
        frame->x -= ((f32)(s32)width * frame->scale) / (f32)RMX_ALIGN;
    }
#ifndef PORT
    return width;
#endif
}
