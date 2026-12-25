/* SRD twin of src/remix/hook-parents/gcPlayDObjAnimJoint.c (written by make_twin.py).
 * source-sha256-lf: 4dc5d311cc7e7fcf8cc3c6b62b3904126aa82eb7591ca9fddf7e0b8ab14e80cf
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_gcPlayDObjAnimJoint -> BSR's gcPlayDObjAnimJoint through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: gcPlayDObjAnimJoint (sys/objanim.c, main vram 0x8000CCBC, rom 0x00D8BC, 688 bytes).
// Folded Remix 2.0.1 patches (the ROM diff against the base ROM is exactly these 8 words):
//   0x8000CCBC  j 0x8057785C Slippy.animate_part_patch_ (src/Slippy/Slippy.asm, 20 B) over `addiu sp, -88`; nop over
//               `sw ra, 0x4C(sp)`. The fragment makes a 112-byte frame (`addiu sp, -112; sw ra, 0x4C(sp)`), stores the
//               Y multiplier 1.0F at 0x60(sp) and returns to 0x8000CCC4.
//   0x8000CEE8  j 0x80577870 Slippy.apply_y_multiplier_ (16 B) over `b 0x8000CF0C`; nop over `swc1 f26, 0x20(a3)`.
//               The TraY track value (f26) is multiplied by 0x60(sp) before the store, then `j 0x8000CF0C`.
//   0x8000CF68  `addiu sp, 112` over `addiu sp, 88` (the epilogue matches the larger frame).
//   0x8003DE5C/60/64  the track switch's jump table entries 7-9 (ScaX/Y/Z, vanilla 0x8000CEF8/CF00/CF08) point at
//               Size.item.apply_size_to_animation_._set_x/y/z_scale (0x80506818/28/38, 16 B each): `jal
//               Size.item.apply_size_to_animation_` (0x805067C4, 84 B), then `j 0x8000CF0C` with the scale store in
//               the delay slot. The helper: if the DObj's GObj is an item (id nGCCommonKindItem) of kind 0x49 with an
//               owner, f26 (the value) *= Size.multiplier_table[owner fighter's port].
// Slippy.animate_part_y_multiplier_ (0x80577880) is a second entry: Slippy code calls it with the multiplier in a1;
// it builds the same frame and enters the asm body at 0x8000CCC4, so it keeps running the original asm (the candidate
// redirects only the entry 0x8000CCBC) and is not part of this fold.
// From this entry the multiplier is always 1.0F; the C multiplies anyway, as the asm does.
//
// Register contract: the fragments read only sp/f26/a3 of the parent itself; no caller live-in, no live-out.
#include <sys/obj.h>
#include <sys/objdef.h>
#include <it/item.h>
#include <ft/fighter.h>
#include "rmx.h"

#define RMX_SIZE_ITEM_KIND 0x49

extern f32 rmxSizeMultiplierTable[];    // Size.multiplier_table (0x80504F54), one f32 per port

extern void syInterpCubic(Vec3f*, void*, f32);

// Size.item.apply_size_to_animation_ (0x805067C4): the scale of a kind 0x49 item follows its owner's size
static f32 rmxHPSizeItemScale(DObj *dobj, f32 value)
{
    GObj *gobj = dobj->parent_gobj;
    ITStruct *ip;

    if (gobj->id == nGCCommonKindItem)
    {
        ip = itGetStruct(gobj);

        if ((ip->kind == RMX_SIZE_ITEM_KIND) && (ip->owner_gobj != NULL))
        {
            value *= rmxSizeMultiplierTable[ftGetStruct(ip->owner_gobj)->player];
        }
    }
    return value;
}

void rmxHP_gcPlayDObjAnimJoint(DObj *dobj)
{
    f32 value; // array_dobjs
    AObj *aobj;
    f32 temp_f16;
    f32 temp_f12;
    f32 temp_f18;
    f32 temp_f14;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    RMX_YM(rmx_y_multiplier)    // Slippy.animate_part_patch_ (0x8057785C): `sw 1.0F, 0x60(sp)`

    if (dobj->anim_wait != AOBJ_ANIM_NULL) 
    {
        aobj = dobj->aobj;

        while (aobj != NULL)
        {
            if (aobj->kind != nGCAnimKindNone)
            {
                if (dobj->anim_wait != AOBJ_ANIM_END) 
                { 
                    aobj->length += dobj->anim_speed; 
                }
                if (!(dobj->parent_gobj->flags & GOBJ_FLAG_NOANIM)) 
                {
                    switch (aobj->kind) 
                    {
                    case nGCAnimKindLinear:
                        value = aobj->value_base + (aobj->length * aobj->rate_base); 
                        break;
                        
                    case nGCAnimKindCubic:
                        temp_f16 = SQUARE(aobj->length_invert);
                        temp_f12 = SQUARE(aobj->length);
                        temp_f18 = aobj->length_invert * temp_f12;
                        temp_f14 = aobj->length * temp_f12 * temp_f16;
                        temp_f20 = 2.0F * temp_f14 * aobj->length_invert;
                        temp_f22 = 3.0F * temp_f12 * temp_f16;
                        temp_f24 = temp_f14 - temp_f18;

                        value = 
                            (aobj->value_base * ((temp_f20 - temp_f22) + 1.0F)) + 
                            (aobj->value_target * (temp_f22 - temp_f20)) + 
                            (aobj->rate_base * ((temp_f24 - temp_f18) + aobj->length)) + 
                            (aobj->rate_target * temp_f24);
                        break;
                        
                    case nGCAnimKindStep: 
                        value = (aobj->length_invert <= aobj->length) ? aobj->value_target : aobj->value_base; 
                        break;

                    default:
                        break;
                    }
                    switch (aobj->track)
                    {
                    case nGCAnimTrackRotX: 
                        dobj->rotate.vec.f.x = value;
                        break;

                    case nGCAnimTrackRotY: 
                        dobj->rotate.vec.f.y = value;
                        break;

                    case nGCAnimTrackRotZ: 
                        dobj->rotate.vec.f.z = value;
                        break;

                    case nGCAnimTrackTraI:
                        if (value < 0.0F) 
                        {
                            value = 0.0F;
                        } 
                        else if (value > 1.0F) 
                        {
                            value = 1.0F;
                        }
                        syInterpCubic(&dobj->translate.vec.f, aobj->interpolate, value);
                        break;

                    case nGCAnimTrackTraX: 
                        dobj->translate.vec.f.x = value; 
                        break;

                    case nGCAnimTrackTraY: 
                        // Slippy.apply_y_multiplier_ (0x80577870): value *= the frame's y multiplier (1.0F from
                        // this entry; Slippy.animate_part_y_multiplier_ enters the asm body with its own)
                        value *= rmx_y_multiplier;
                        dobj->translate.vec.f.y = value; 
                        break;

                    case nGCAnimTrackTraZ: 
                        dobj->translate.vec.f.z = value; 
                        break;

                    case nGCAnimTrackScaX: 
                        value = rmxHPSizeItemScale(dobj, value);   // Size.item.apply_size_to_animation_._set_x_scale
                        dobj->scale.vec.f.x = value; 
                        break;
                        
                    case nGCAnimTrackScaY: 
                        value = rmxHPSizeItemScale(dobj, value);   // Size.item.apply_size_to_animation_._set_y_scale
                        dobj->scale.vec.f.y = value; 
                        break;

                    case nGCAnimTrackScaZ: 
                        value = rmxHPSizeItemScale(dobj, value);   // Size.item.apply_size_to_animation_._set_z_scale
                        dobj->scale.vec.f.z = value; 
                        break;
                    }
                }
            }
            aobj = aobj->next;
        }
        if (dobj->anim_wait == AOBJ_ANIM_END) 
        { 
            dobj->anim_wait = AOBJ_ANIM_NULL;
        }
    }
}
