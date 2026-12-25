/* SRD twin of src/remix/hook-parents/ifCommonPlayerTagMakeInterface.c (player_tag_layout.py).
 * source-sha256-lf: 855d1b3bc41792b71a1374952b76253cf2d6bfa1e85c675e4319f1da09243b07
 * PC uses only rmxPlayerTagSpriteOffset. */
#ifdef PORT
#include <stdint.h>
#include <gm/gmremixpanel.h>
#include "rmx.h"

#define RMX_TAG_VALUE(player) rmxPlayerTagEnableForPort(REMIX_PANEL_PLAYER_TAG, (player))

intptr_t rmxPlayerTagSpriteOffset(s32 player, intptr_t vanilla_offset)
{
    return
#else
#define RMX_TAG_VALUE(player) rmxPlayerTagEnableForPort[player]
// Hook parent: ifCommonPlayerTagMakeInterface (if/ifcommon.c, ovl2 vram 0x80111BE4, rom 0x08D3E4, 384 bytes).
// Folds two Remix 2.0.1 jal fragments (4 ROM words differ: each jal plus the vanilla word moved into its delay slot):
//   0x80111C9C jal 0x8050ECDC PlayerTag.use_custom_tag_image_ (src/PlayerTag.asm:17, 40 B)
//     delay `addu t4, s7, t3` (&dIFCommonPlayerTagSpriteOffsets[tag]). With PlayerTag.enable_for_port[player] set the
//     tag sprite is the custom arrow at 0x1158 of gGMCommonFiles[6]; else the vanilla `lw t5, 0(t4)`.
//   0x80111D1C jal 0x8050ED2C PlayerTag.create_custom_tag_ (src/PlayerTag.asm:72, 520 B)
//     delay `sb t5, 0x62(v0)` (envcolor.b); the vanilla `sw s2, 0x84(s1)` (ifSetPlayer) is the fragment's return
//     delay slot. With enable_for_port[player] = n != 0 it draws CharacterSelectDebugMenu.PlayerTag.string_table[n]
//     twice with Render.draw_string_ (black outline copy, then the tag colour), limits each to 0x60 wide
//     (Render.apply_max_width_), moves the letter SObjs behind the arrow SObj of the tag GObj and ejects the two
//     string GObjs.
// Render.draw_string_ (0x804010BC, 728 B) takes s1-s7 and t8 as arguments, which C cannot pass, so it is folded as
// the static helper rmxRenderDrawString (table_frags in the manifest). Render.load_file_, Render.apply_max_width_
// and Render.create_display_object_ take a0-a3 and return v0, and stay calls.
//
// Register contract (read from the ROM, 0x80111BE4..0x80111D60 and 0x8050ECDC..0x8050EF30):
//   use_custom_tag_image_ is a leaf: reads s2 (player, the parent's loop counter) and t4 (its delay slot), writes
//   t3, t5. create_custom_tag_ reads s2 (player), v0 (the tag SObj, from lbCommonMakeSObjForGObj at 0x80111CA4) and
//   s1 (the tag GObj, return delay slot only); it saves s0-s8, v0 and ra in its own 0x40 frame and restores them.
//   Everything they read is set by the parent: no caller live-in. The fragment at 0x8050ED2C is also entered from
//   PlayerTag.create_custom_tag_._results (jal at 0x8050EF58, the results screen); that caller keeps using the ROM
//   fragment and is not part of this parent.
#include <ft/fighter.h>
#include <if/interface.h>
#include <sc/scene.h>
#include <gm/generic.h>
#include <lb/library.h>
#include <sys/obj.h>

extern void *gGMCommonFiles[];
extern intptr_t dIFCommonPlayerTagSpriteOffsets[];
extern u8 dIFCommonPlayerTagPrimColorsR[];
extern u8 dIFCommonPlayerTagPrimColorsG[];
extern u8 dIFCommonPlayerTagPrimColorsB[];
extern u8 dIFCommonPlayerTagEnvColorsR[];
extern u8 dIFCommonPlayerTagEnvColorsG[];
extern u8 dIFCommonPlayerTagEnvColorsB[];
extern void ifCommonPlayerTagProcDisplay(GObj *interface_gobj);
extern void lbCommonDrawSObjAttr(GObj *gobj);

extern u32 rmxPlayerTagEnableForPort[];                            // PlayerTag.enable_for_port
extern u8 *rmxPlayerTagStringTable[];                              // CharacterSelectDebugMenu.PlayerTag.string_table

extern void rmxRenderLoadFile(u32 file_id, void *dst);             // Render.load_file_
extern GObj *rmxRenderApplyMaxWidth(GObj *gobj, u32 width);        // Render.apply_max_width_
extern GObj *rmxRenderCreateDisplayObject(void *routine, void *display, u32 room, u32 group);  // Render.create_display_object_
extern u8 *rmxRenderFontFileAddress;                               // Render.font_file_address
extern u8 *rmxRenderCharacterOffsetsAddress;                       // Render.character_offsets_address
extern f32 rmxRenderDefaultFontSize;                               // Render.default_font_size
extern u8 rmxRenderCharacterOffsetsCustom[];                       // Render.character_offsets_custom
extern u32 rmxRenderDisplayOrderRoom;                              // Render.display_order_room
extern u32 rmxRenderDisplayOrderGroup;                             // Render.display_order_group
extern u8 *rmxStringItoa(s32 value, u32 is_signed, u32 pad, u32 decimals);   // String.itoa_

#define RMX_W(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define RMX_F(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define RMX_P(p, off) (*(void **)((u8 *)(p) + (off)))

// Render.draw_string_ (0x804010BC): a0 room, a1 group, a2 string (or pointer), a3 routine, s1 ulx, s2 uly, s3 color,
// s4 scale, s5 alignment, s6 string type, s7 number offset, t8 blur.
static GObj *rmxRenderDrawString(u32 room, u32 group, u32 str_or_ptr, void *routine, f32 ulx, f32 uly, u32 color, f32 scale, u32 align, u32 str_type, s32 num_offset, u32 blur)
{
    GObj *gobj = rmxRenderCreateDisplayObject(routine, lbCommonDrawSObjAttr, room, group);
    u8 *str_ptr;
    u8 *p;
    u32 total_w;
    u8 ch;
    u8 *glyph;
    u8 *volatile glyph_slot;                    // the asm keeps the glyph record pointer in its frame (0x2C(sp)) across the SObj call
    volatile s32 space_width;                   // the asm converts the integer 4 at run time (li a2, 4; mtc1; cvt.s.w)
    SObj *sobj;
    s32 attr;

    RMX_F(gobj, 0x58) = ulx;
    RMX_F(gobj, 0x3C) = uly;
    RMX_W(gobj, 0x40) = color;
    RMX_F(gobj, 0x44) = scale;
    RMX_W(gobj, 0x48) = align;
    RMX_W(gobj, 0x5C) = blur;
    RMX_W(gobj, 0x34) = str_or_ptr;
    RMX_W(gobj, 0x30) = str_or_ptr;
    RMX_W(gobj, 0x4C) = str_type;
    RMX_W(gobj, 0x54) = 0;
    RMX_W(gobj, 0x60) = rmxRenderDisplayOrderRoom;
    RMX_W(gobj, 0x64) = rmxRenderDisplayOrderGroup;
    RMX_W(gobj, 0x68) = 0;
    RMX_W(gobj, 0x6C) = 0;
    RMX_W(gobj, 0x70) = 0;
    RMX_W(gobj, 0x74) = 0;
    RMX_W(gobj, 0x78) = 0;

    if ((str_type & 1) != 0)                    // pointer to a string
    {
        if (str_or_ptr != 0)
        {
            str_or_ptr = *(u32 *)str_or_ptr;
        }
        RMX_W(gobj, 0x30) = str_or_ptr;
    }

    if ((str_type >> 1) != 0)                   // _check_number
    {
        if (str_or_ptr != 0)
        {
            str_or_ptr = *(u32 *)str_or_ptr;
        }
        RMX_W(gobj, 0x50) = num_offset;
        str_or_ptr += (u32)num_offset;
        RMX_W(gobj, 0x30) = str_or_ptr;
        str_ptr = rmxStringItoa((s32)str_or_ptr, str_type & 4, str_type & 8, str_type >> 4);
    }
    else
    {
        str_ptr = (u8 *)str_or_ptr;
    }

    if (str_ptr == NULL)
    {
        return gobj;
    }

    if (align != 0)                             // _align / _length_loop
    {
        total_w = 0;
        p = str_ptr;
        while ((ch = *p) != 0)
        {
            glyph = rmxRenderCharacterOffsetsAddress + ((ch << 3) - 0x100);
            total_w += (u32)glyph[0] + 1;
            p++;
        }
        ulx = ulx - (((f32)(s32)total_w * scale) / (f32)(s32)align);
    }

    p = str_ptr;
    while ((ch = *p) != 0)                      // _loop
    {
        if (ch == 0x20)                         // _space
        {
            space_width = 4;
            ulx = ulx + ((f32)space_width * scale);
        }
        else
        {
            glyph_slot = rmxRenderCharacterOffsetsAddress + ((ch << 3) - 0x100);
            sobj = lbCommonMakeSObjForGObj(gobj, (Sprite *)(rmxRenderFontFileAddress + *(u32 *)(glyph_slot + 4)));
            glyph = glyph_slot;
            RMX_F(sobj, 0x18) = scale;
            RMX_F(sobj, 0x58) = ulx;
            ulx = ulx + ((f32)(s32)((u32)glyph[0] + 1) * scale);
            RMX_F(sobj, 0x1C) = scale;
            RMX_F(sobj, 0x5C) = uly + ((f32)(s32)(0x0E - (u32)glyph[1]) * scale);
            attr = 0x201 - (blur == 0);         // li a1, 0x201; blur off: addiu a1, a1, -1
            if (blur == 0)
            {
                RMX_W(sobj, 0x60) = 0x30303030U;
            }
            *(u16 *)((u8 *)sobj + 0x24) = attr;
            RMX_W(sobj, 0x28) = color;
        }
        p++;
    }

    return gobj;
}

// PlayerTag.create_custom_tag_, 0x8050ED8C..0x8050EDBC (Render.load_font_): the custom font file and its glyph table.
// The file load is a DMA that the game waits for, and the loader leaves pointers into its own stack frames in
// sSYDmaMesg, sSYDmaVpkBuffer and sLBRelocExternFileIDs. The fragment calls Render.load_file_ from a 0x40 frame
// directly under the parent's, so this function has a 0x40 frame too (the pad) and is called from the parent.
static void rmxPlayerTagLoadFont(void)
{
	volatile s32 pad[10];

	pad[0] = 0;

	rmxRenderLoadFile(0xA15, &rmxRenderFontFileAddress);
	rmxRenderCharacterOffsetsAddress = rmxRenderCharacterOffsetsCustom;
	rmxRenderDefaultFontSize = 1.0F;
}

// PlayerTag.create_custom_tag_ (0x8050ED2C) after the font load: v0 = the tag's arrow SObj, t5 = the tag string.
static void rmxPlayerTagCreateCustomTag(SObj *tag_sobj, u8 *string)
{
	GObj *string_gobj;
	GObj *tag_gobj;
	u8 *sobj;
	u8 *next;
	f32 scale;

	// black copy: room 0x17, group 0xB, at the arrow's position, colour 0x000000FF, scale 1, centred, blur on
	string_gobj = rmxRenderDrawString(0x17, 0xB, (u32)string, NULL, RMX_F(tag_sobj, 0x58), RMX_F(tag_sobj, 0x5C), 0x000000FF, 1.0F, 2, 0, 0, 1);

	if (RMX_P(string_gobj, 0x74) != NULL)
	{
		string_gobj = rmxRenderApplyMaxWidth(string_gobj, 0x60);

		tag_gobj = RMX_P(tag_sobj, 0x04);
		sobj = RMX_P(string_gobj, 0x74);
		RMX_P(string_gobj, 0x74) = NULL;
		RMX_P(tag_sobj, 0x08) = sobj;
		scale = RMX_F(sobj, 0x18) * 1.25F;

		// _loop_black (0x8050EE3C)
		for (;;)
		{
			RMX_P(sobj, 0x04) = tag_gobj;
			next = RMX_P(sobj, 0x08);
			RMX_F(sobj, 0x48) = RMX_F(sobj, 0x58) + 7.0F;
			RMX_F(sobj, 0x4C) = RMX_F(sobj, 0x5C) + -1.625F;
			RMX_F(sobj, 0x18) = scale;
			RMX_W(sobj, 0x1C) = 0x3FA00000;       // 1.25F, stored from the integer register (sw t4, 0x1C(t1))

			if (next == NULL)
			{
				break;
			}
			sobj = next;
		}
		gcEjectGObj(string_gobj);

		// the tag colour copy: colour = the arrow's sprite colour word (0x28)
		string_gobj = rmxRenderDrawString(0x17, 0xB, (u32)string, NULL, RMX_F(tag_sobj, 0x58), RMX_F(tag_sobj, 0x5C), RMX_W(tag_sobj, 0x28), 1.0F, 2, 0, 0, 1);
		string_gobj = rmxRenderApplyMaxWidth(string_gobj, 0x60);

		// sobj is the last black letter
		tag_gobj = RMX_P(sobj, 0x04);
		next = RMX_P(string_gobj, 0x74);
		RMX_P(string_gobj, 0x74) = NULL;
		RMX_P(sobj, 0x08) = next;
		sobj = next;

		// _loop (0x8050EED4)
		do
		{
			RMX_P(sobj, 0x04) = tag_gobj;
			next = RMX_P(sobj, 0x08);
			RMX_F(sobj, 0x48) = RMX_F(sobj, 0x58) + 8.0F;
			RMX_W(sobj, 0x4C) = 0;
			sobj = next;
		}
		while (next != NULL);
	}
	// _destroy_and_end (0x8050EEF4)
	gcEjectGObj(string_gobj);
}

// 0x80111BE4
void rmxHP_ifCommonPlayerTagMakeInterface(void)
{
	GObj *interface_gobj;
	SObj *sobj;
	s32 player;
	u8 color_id;

	for (player = 0; player < ARRAY_COUNT(gSCManagerBattleState->players); player++)
	{
		if (gSCManagerBattleState->players[player].pkind != nFTPlayerKindNot)
		{
			interface_gobj = gcMakeGObjSPAfter(nGCCommonKindInterface, NULL, nGCCommonLinkIDInterface, GOBJ_PRIORITY_DEFAULT);

			gcAddGObjDisplay(interface_gobj, ifCommonPlayerTagProcDisplay, 23, GOBJ_PRIORITY_DEFAULT, ~0);

			// PlayerTag.use_custom_tag_image_ (0x8050ECDC): the custom arrow sprite for a port with a custom tag
			sobj = lbCommonMakeSObjForGObj(interface_gobj, lbRelocGetFileData(Sprite*, gGMCommonFiles[6],
#endif
        (RMX_TAG_VALUE(player) != 0) ? 0x1158 :
#ifdef PORT
            vanilla_offset;
}
#else
dIFCommonPlayerTagSpriteOffsets[gSCManagerBattleState->players[player].tag]));

			sobj->sprite.attr = SP_TEXSHUF | SP_TRANSPARENT;

			color_id = gSCManagerBattleState->players[player].color;

			sobj->sprite.red   = dIFCommonPlayerTagPrimColorsR[color_id];
			sobj->sprite.green = dIFCommonPlayerTagPrimColorsG[color_id];
			sobj->sprite.blue  = dIFCommonPlayerTagPrimColorsB[color_id];

			sobj->envcolor.r = dIFCommonPlayerTagEnvColorsR[color_id];
			sobj->envcolor.g = dIFCommonPlayerTagEnvColorsG[color_id];
			sobj->envcolor.b = dIFCommonPlayerTagEnvColorsB[color_id];

			// PlayerTag.create_custom_tag_ (0x8050ED2C): the tag text for a port with a custom tag
			if (rmxPlayerTagEnableForPort[player] != 0)
			{
				rmxPlayerTagLoadFont();
				rmxPlayerTagCreateCustomTag(sobj, rmxPlayerTagStringTable[rmxPlayerTagEnableForPort[player]]);
			}

			ifSetPlayer(interface_gobj, player);
		}
	}
}
#endif
