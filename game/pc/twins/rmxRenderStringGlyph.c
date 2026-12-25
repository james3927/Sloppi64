/* SRD twin of pc/callee/rmxRenderStringGlyph.c (callee twin, written by make_callee.py).
 * source-sha256-lf: a81dc7149693b889c6d21f19fdf1b042075050aed66f6218a3290355aba5751a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
/* Render.draw_string_ space dispatch and glyph selection (0x80401264..0x8040128C).
 * The space advance is in the separate _space tail at 0x80401364.
 * The host resolves the sprite footer later, when drawing the selected glyph. */
#include <ft/fighter.h>
#ifdef PORT
#include "remix/remix_hud_layer_rules.h"
#else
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
extern u8 *rmxRenderFontFileAddress;
#endif
#include "rmx.h"

#ifdef PORT
RemixHudLayerGlyph *rmxRenderStringGlyph(RemixHudLayerString *frame, RemixHudLayerGlyph *glyph, int ch)
#else
Sprite *rmxRenderStringGlyph(RmxStringFrame *frame, s32 ch)
#endif
{
    if (ch == ' ')
    {
        frame->x += 4.0F * frame->scale;
        return NULL;
    }
#ifdef PORT
    /* Layout and drawing both use the character code as their font table key. */
    glyph->character = ch;
    return glyph;
#else
    frame->glyph = &rmxRenderCharacterOffsetsAddress[ch - ' '];
    return (Sprite *)(rmxRenderFontFileAddress + frame->glyph->footer_offset);
#endif
}
