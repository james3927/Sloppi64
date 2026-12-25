/* SRD twin of pc/callee/rmxRenderStringPlace.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2a469bd047f4ceb6811ea424b13e2b8ca3cf4f4bca46ed05dca0e6e85e6062a5
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
/* Render.draw_string_ (0x804012B0..0x8040131C), src/remix/verified/t137_render_draw_string.c. */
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

#define RMX_WIDTH (glyph->width)
#define RMX_HEIGHT (glyph->height)
#define RMX_SCALEX (sobj->sprite.scalex)
#define RMX_SCALEY (sobj->sprite.scaley)
#define RMX_X (sobj->pos.x)
#define RMX_Y (sobj->pos.y)

#else
#include "remix/remix_hud_layer_rules.h"
#include "remix/remix_font_layout.h"
#define RMX_WIDTH (font->widths[sobj->character])
#define RMX_HEIGHT (font->heights[sobj->character])
#define RMX_SCALEX (sobj->scalex)
#define RMX_SCALEY (sobj->scaley)
#define RMX_X (sobj->x)
#define RMX_Y (sobj->y)

#endif
#include "rmx.h"
#ifdef PORT
void rmxRenderStringPlace(RemixHudLayerString *frame, const RemixHudLayerFont *font, RemixHudLayerGlyph *sobj)
#else
void rmxRenderStringPlace(RmxStringFrame *frame, SObj *sobj)
#endif
{
#ifndef PORT
    const RmxGlyph *glyph = frame->glyph;
#endif

    RMX_SCALEX = frame->scale;
    RMX_X = frame->x;
    frame->x += (f32)(RMX_WIDTH + 1) * frame->scale;
    RMX_SCALEY = frame->scale;
    RMX_Y = (f32)(14 - RMX_HEIGHT) * frame->scale + frame->y;
}
