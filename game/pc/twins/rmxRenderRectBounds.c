/* SRD twin of pc/callee/rmxRenderRectBounds.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 0bdcb3484d0bbb7a1c1274e7bc2ed8457cdede5245f60551016207a7d2b11f5a
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
/* Render.draw_rectangle_._render (0x80400AE8..0x80400B00), bulk307_render.c.
 * The host truncates each component before this step and clips the resulting
 * exclusive corners afterwards. Only the console reads the GObj fields. */
#include <ft/fighter.h>
#ifdef PORT
#include "remix/remix_render_rect.h"
#define RMX_RECT_X x
#define RMX_RECT_Y y
#define RMX_RECT_WIDTH width
#define RMX_RECT_HEIGHT height
#else
typedef struct RemixHudLayerPixelRect
{
    s32 ulx, uly, lrx, lry;
} RemixHudLayerPixelRect;

#define RMX_RECT_X (*(s32*)((u8*)a0 + 0x30))
#define RMX_RECT_Y (*(s32*)((u8*)a0 + 0x34))
#define RMX_RECT_WIDTH (*(s32*)((u8*)a0 + 0x38))
#define RMX_RECT_HEIGHT (*(s32*)((u8*)a0 + 0x3C))
#endif
#include "rmx.h"

#ifdef PORT
void rmxRenderRectBounds(int x, int y, int width, int height, RemixHudLayerPixelRect *pixels)
#else
void rmxRenderRectBounds(void *a0, RemixHudLayerPixelRect *pixels)
#endif
{
    s32 s1, s2, s3, s4;

    s1 = RMX_RECT_X;
    s2 = RMX_RECT_Y;
    s3 = RMX_RECT_WIDTH;
    s3 = s1 + s3;
    s4 = RMX_RECT_HEIGHT;
    s4 = s2 + s4;

    pixels->ulx = s1;
    pixels->uly = s2;
    pixels->lrx = s3;
    pixels->lry = s4;
}
