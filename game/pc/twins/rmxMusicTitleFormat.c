/* SRD twin of src/remix/hook-parents/ifCommonCountdownMakeInterface.c (music_title_format_layout.py).
 * source-sha256-lf: bf9203ee3ea42934fe40f27d4b53cf46ba5b2dd70eecd127358d8105d38ef481
 * PC shares the track copy and suffix at 0x804888E4 through 0x8048891B. */
#ifdef PORT
#include <PR/ultratypes.h>
#include <string.h>

s32 rmxMusicTitleFormat(char *text, const char *src, u32 capacity)
{
    u8 *dst = (u8 *)text;

    /* The note, spaces and terminator take five bytes. For a longer
     * track the caller retains the native HUD's truncating formatter. */
    if (capacity < 5 || strlen(src) > capacity - 5)
    {
        return 0;
    }
    *dst++ = 0x80;
    *dst++ = 0x20;

#else
// Hook parent: ifCommonCountdownMakeInterface (ovl2, vanilla 0x80112668, ROM 0x08DE68, 428 bytes).
// Folded Remix 2.0.1 patch (exact 2/2 ROM word-diffs):
//   0x8011280C  j BGM.show_music_title_ (src/BGM.asm:1003, 0x80488834, 392 B) replaces the epilogue `jr ra`
//               + inline delay nop (0x80112810, was `addiu sp, sp, 0x30`; the fragment's last word does it).
//               When entry_show_music_title[1] != 0 and entry_play_music[1] != 0 it draws a translucent rectangle,
//               builds "<note> <track title> <note>" in the rectangle object's spare words (0x48..), and draws the
//               track title and the game title as two centred strings.
// The fragment's two non-C callees (register arguments s1-s6/t8, which C cannot pass) are folded as C:
//   Render.draw_rectangle_ (0x80400A7C, 76 B)   inline in rmxShowMusicTitle
//   Render.draw_string_    (0x804010BC, 728 B)  rmxRenderDrawString + three small helpers, only the arms this parent
//                                               can reach (plain text, centred, blur on)
// Both still call the Remix routine Render.create_display_object_ (0x80400938; a0-a3 in, v0 out).
// Live-in registers: none. The fragment saves/restores s1-s6 itself; draw_string_ stores the caller's s7 in its own
// frame as the number offset, which is read only when string_type >> 1 != 0 (here string_type is always 0).
// Return: v0 is the last object made (vanilla returns the last SObj; Remix leaves the game-title GObj in v0 when
// the titles are drawn). All three callers ignore it.
// Stack: all three callers are GObj threads, so this runs on a heap coroutine stack that the gate compares, and the
// thread is destroyed in the same frame. What the code leaves below sp therefore has to match the assembly as far as C
// allows: the frames are shaped so every shared callee runs at the depth the assembly calls it at. The words that
// still differ (return addresses into the assembly, register contents saved by callees, four frame slots) are listed
// in docs/lanes/hook-parents.gate-ifCommonCountdownMakeInterface.txt (docs/process.md section 7, 6 Dec ruling).
#include <if/interface.h>
#include <gm/generic.h>
#include <lb/library.h>
#include <mp/map.h>
#include <sys/obj.h>

extern void *gGMCommonFiles[];
extern MPGroundData *gMPCollisionGroundData;
extern u8 dIFCommonTrafficGoBacklightR[];
extern u8 dIFCommonTrafficGoBacklightG[];
extern u8 dIFCommonTrafficGoBacklightB[];
extern u8 dIFCommonTrafficGoShadowR[];
extern u8 dIFCommonTrafficGoShadowG[];
extern u8 dIFCommonTrafficGoShadowB[];
extern intptr_t llIFCommonGameStatusRodSprite;
extern intptr_t llIFCommonGameStatusFrameSprite;
extern intptr_t llIFCommonGameStatusRodShadowSprite;
extern void ifCommonCountdownThread(GObj *interface_gobj);
extern SObj *ifCommonTrafficMakeSObj(GObj *interface_gobj, s32 id);

extern u32 rmxEntryShowMusicTitle[];          // Toggles.entry_show_music_title
extern u32 rmxEntryPlayMusic[];               // Toggles.entry_play_music
extern GObj *rmxMusicTitleRectObj;            // BGM.show_music_title_.music_title_rectangle_object
extern GObj *rmxMusicTitleObj;                // BGM.show_music_title_.music_title_object
extern GObj *rmxMusicGameTitleObj;            // BGM.show_music_title_.music_game_title_object
extern u8 *rmxBGMStringTable[][2];            // BGM.string_table: { game title, track title } per bgm_id

extern GObj *rmxRenderCreateDisplayObject(void *routine, void *display, u32 room, u32 group);  // Render.create_display_object_
extern void rmxRenderDrawRectangleRender(GObj *gobj);   // Render.draw_rectangle_._render
extern u8 *rmxRenderFontFileAddress;          // Render.font_file_address
extern u8 *rmxRenderCharacterOffsetsAddress;  // Render.character_offsets_address
extern u32 rmxRenderDisplayOrderRoom;         // Render.display_order_room
extern u32 rmxRenderDisplayOrderGroup;        // Render.display_order_group

#define RMX_W(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define RMX_F(p, off) (*(f32 *)((u8 *)(p) + (off)))

// The parent runs on a GObj thread stack, which the gate compares. The helpers below are shaped so that
// Render.create_display_object_ and lbCommonMakeSObjForGObj are called at the stack depth the assembly calls them at
// (T-0x70 / T-0xA0 and T-0xD0 below the parent's entry sp T), and so that s0-s6 are saved and restored as the fragment
// does, and s7/s8 are not.

// Leaf: the 8-byte glyph record of a character (Render.character_offsets_address, first record is 0x20).
static u8 *rmxRenderGlyphRecord(u32 ch)
{
    return rmxRenderCharacterOffsetsAddress + ((ch << 3) - 0x100);
}

// Leaf: width of a space in pixels; the asm converts the integer at run time (li a2, 4; mtc1; cvt.s.w).
static s32 rmxRenderSpaceWidth(void)
{
    return 4;
}

// The asm lowers sp by 0x30 around its lbCommonMakeSObjForGObj call (0x804012A4); this frame does the same.
static SObj *rmxRenderGlyphSObj(GObj *gobj, u8 *glyph)
{
    u32 reserve[6];

    if (gobj == NULL)                           // never taken: keeps the 0x18 bytes above the saved ra in the frame, unwritten
    {
        return (SObj *)reserve;
    }
    return lbCommonMakeSObjForGObj(gobj, (Sprite *)(rmxRenderFontFileAddress + *(u32 *)(glyph + 4)));
}

// Leaf: Render.draw_string_ 0x804012AC-0x80401344, the SObj of one glyph (scale, position, attributes, colour) and
// the advance of the running x position.
static void rmxRenderGlyphPlace(SObj *sobj, GObj *gobj, u8 *glyph, f32 *ulx)
{
    RMX_F(sobj, 0x18) = RMX_F(gobj, 0x44);
    RMX_F(sobj, 0x58) = *ulx;
    *ulx = *ulx + ((f32)(s32)((u32)glyph[0] + 1) * RMX_F(gobj, 0x44));
    RMX_F(sobj, 0x1C) = RMX_F(gobj, 0x44);
    RMX_F(sobj, 0x5C) = RMX_F(gobj, 0x3C) + ((f32)(s32)(0x0E - (u32)glyph[1]) * RMX_F(gobj, 0x44));
    *(u16 *)((u8 *)sobj + 0x24) = 0x201;
    RMX_W(sobj, 0x28) = RMX_W(gobj, 0x40);
}

// Render.draw_string_ (0x804010BC) as this parent calls it: room 0x17, group 0xB, no routine, plain text (string type
// 0), blur on. The arms those constants make unreachable (pointer strings, numbers through String.itoa_, blur off) are
// left out; the manifest lists the live ranges only. ulx/uly/scale arrive as float bit patterns, as in the asm (s1,
// s2, s4).
static GObj *rmxRenderDrawString(u8 *str, u32 uly, u32 scale, u32 ulx_bits, u32 color)
{
    GObj *gobj = rmxRenderCreateDisplayObject(NULL, lbCommonDrawSObjAttr, 0x17, 0xB);
    u8 *p;
    u8 *glyph;
    u32 total_w;
    u32 ch;
    u32 align = 2;                              // Render.alignment.CENTER
    f32 *ulx = (f32 *)&ulx_bits;                // running x: kept in the argument's stack slot (the asm: 0xC(sp))

    RMX_F(gobj, 0x58) = *ulx;
    RMX_W(gobj, 0x3C) = uly;
    RMX_W(gobj, 0x40) = color;
    RMX_W(gobj, 0x44) = scale;
    RMX_W(gobj, 0x48) = align;
    RMX_W(gobj, 0x5C) = 1;                      // blur on
    RMX_W(gobj, 0x34) = (u32)str;
    RMX_W(gobj, 0x30) = (u32)str;
    RMX_W(gobj, 0x4C) = 0;                      // Render.string_type.TEXT
    RMX_W(gobj, 0x54) = 0;
    RMX_W(gobj, 0x60) = rmxRenderDisplayOrderRoom;
    RMX_W(gobj, 0x64) = rmxRenderDisplayOrderGroup;
    RMX_W(gobj, 0x68) = 0;
    RMX_W(gobj, 0x6C) = 0;
    RMX_W(gobj, 0x70) = 0;
    RMX_W(gobj, 0x74) = 0;
    RMX_W(gobj, 0x78) = 0;

    if (str == NULL)
    {
        return gobj;
    }

    total_w = 0;                                // _align / _length_loop
    p = str;
    while ((ch = *p) != 0)
    {
        glyph = rmxRenderCharacterOffsetsAddress + ((ch << 3) - 0x100);
        total_w += (u32)glyph[0] + 1;
        p++;
    }
    *ulx = *ulx - (((f32)(s32)total_w * RMX_F(gobj, 0x44)) / (f32)(s32)RMX_W(gobj, 0x48));

    while ((ch = *str) != 0)                    // _loop
    {
        if (ch == 0x20)                         // _space
        {
            *ulx = *ulx + ((f32)rmxRenderSpaceWidth() * RMX_F(gobj, 0x44));
        }
        else
        {
            rmxRenderGlyphPlace(rmxRenderGlyphSObj(gobj, rmxRenderGlyphRecord(ch)), gobj, rmxRenderGlyphRecord(*str), ulx);
        }
        str++;
    }
    return gobj;
}

// BGM.show_music_title_ body (0x8048885C), entered once both toggles are on.
static SObj *rmxShowMusicTitle(void)
{
    GObj *gobj;
    GObj *rect;
    u8 **titles;
    u8 *src;
    u8 *dst;
    u8 *str;
    u32 uly;
    u32 scale;
    GObj **slot;

    // Render.draw_rectangle(0x17, 0xB, 1, 156, 320, 28, 0x34343494, OS.TRUE); draw_rectangle_ (0x80400A7C) inline
    rect = rmxRenderCreateDisplayObject(NULL, rmxRenderDrawRectangleRender, 0x17, 0xB);
    RMX_W(rect, 0x30) = 1;
    RMX_W(rect, 0x34) = 156;
    RMX_W(rect, 0x38) = 320;
    RMX_W(rect, 0x3C) = 28;
    RMX_W(rect, 0x40) = 0x34343494U;
    RMX_W(rect, 0x44) = 1;
    rmxMusicTitleRectObj = rect;

    // the string lives in the rectangle object, from 0x48: musical note (0x80), space, title, space, note, NUL
    *(u16 *)((u8 *)rect + 0x48) = 0x8020;
    dst = (u8 *)rect + 0x4A;

    titles = rmxBGMStringTable[gMPCollisionGroundData->bgm_id];
    src = titles[1];                            // track title

#endif
    while (*src != 0)                           // _loop (the asm also stores the NUL, then overwrites it below)
    {
        *dst = *src;
        src++;
        dst++;
    }
    dst[0] = 0x20;
    dst[1] = 0x80;
    dst[2] = 0;
#ifdef PORT
    return 1;
}
#else

    // Two draw_string_ calls: the track title (y 158.0, scale 1.0; the string built in the rectangle object), then the
    // game title (y 172.0, scale 0.75); both x 160.0, white, centred, blur on. Written as a two-pass loop so that IDO
    // keeps seven values in s0-s6 across the calls: the fragment saves and restores s1-s6 (and the parent s0-s2), and
    // the thread's saved register context is part of what the gate compares.
    uly = 0x431E0000;
    scale = 0x3F800000;

    // slot: music_title_object, then music_game_title_object (the next word)
    for (slot = &rmxMusicTitleObj; ; slot++)
    {
        if (slot == &rmxMusicTitleObj)
        {
            str = (u8 *)rmxMusicTitleRectObj + 0x48;    // the string built above
        }
        else
        {
            str = titles[0];                    // game title
        }
        gobj = rmxRenderDrawString(str, uly, scale, 0x43200000, 0xFFFFFFFFU);
        *slot = gobj;

        if (slot != &rmxMusicTitleObj)
        {
            break;
        }
        uly = 0x432C0000;
        scale = 0x3F400000;
    }

    return (SObj *)gobj;
}

SObj *rmxHP_ifCommonCountdownMakeInterface(void)
{
    GObj *interface_gobj;
    SObj *sobj;
    s32 i;

    interface_gobj = gcMakeGObjSPAfter(nGCCommonKindInterface, NULL, nGCCommonLinkIDInterface, GOBJ_PRIORITY_DEFAULT);

    gcAddGObjDisplay(interface_gobj, lbCommonDrawSObjAttr, 23, GOBJ_PRIORITY_DEFAULT, ~0);
    gcAddGObjProcess(interface_gobj, ifCommonCountdownThread, nGCProcessKindThread, 5);

    sobj = lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[1], &llIFCommonGameStatusRodSprite));

    sobj->sprite.attr = SP_TEXSHUF | SP_TRANSPARENT;

    sobj->pos.x = 103.0F;
    sobj->pos.y = -57.0F;

    sobj = lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[1], &llIFCommonGameStatusFrameSprite));

    sobj->sprite.attr = SP_TEXSHUF | SP_TRANSPARENT;

    sobj->pos.x = 111.0F;
    sobj->pos.y = -23.0F;

    for (i = 0; i < 6; i++)
    {
        sobj = ifCommonTrafficMakeSObj(interface_gobj, i);
    }
    ifSetSObj(interface_gobj, sobj);

    ifCommonTrafficMakeSObj(interface_gobj, 10);

    sobj = lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[1], &llIFCommonGameStatusRodShadowSprite));

    sobj->sprite.attr = SP_TEXSHUF | SP_TRANSPARENT;

    sobj->pos.x = 182.0F;
    sobj->pos.y = -11.0F;

    sobj->sprite.red   = dIFCommonTrafficGoBacklightR[0];
    sobj->sprite.green = dIFCommonTrafficGoBacklightG[0];
    sobj->sprite.blue  = dIFCommonTrafficGoBacklightB[0];
    sobj->envcolor.r = dIFCommonTrafficGoShadowR[0];
    sobj->envcolor.g = dIFCommonTrafficGoShadowG[0];
    sobj->envcolor.b = dIFCommonTrafficGoShadowB[0];

    // BGM.show_music_title_ (0x80488834): j from 0x8011280C in place of `jr ra`
    if ((rmxEntryShowMusicTitle[1] != 0) && (rmxEntryPlayMusic[1] != 0))
    {
        return rmxShowMusicTitle();
    }
    return sobj;
}
#endif
