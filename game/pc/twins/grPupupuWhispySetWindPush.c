/* SRD twin of src/remix/hook-parents/grPupupuWhispySetWindPush.c (written by make_twin.py).
 * source-sha256-lf: e61e6a3d4d9b312c18d271ce81d93aba18516f7c862956df4ebfe649ca9f65a8
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_grPupupuWhispySetWindPush -> BSR's grPupupuWhispySetWindPush through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: grPupupuWhispySetWindPush (vanilla 0x8010595C, ovl2, ROM 0x08115C, 404 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/gr/grcommon/grpupupu.c, with all three Remix 2.0.1 patches folded in
// (every OS.patch_start site in [0x8010595C, 0x80105AF0) in analysis/hooks.csv):
//
//   0x801059A0  Hazards.dream_land_wind_parameters   (src/Hazards.asm:3130, j 0x8048D37C, back to 0x801059AC/C8)
//       Wind box limits. Stage id = lbu 1(Global.match_info) (gSCManagerBattleState->gkind); 0x95 = DREAM_LAND_SR
//       (Dream Greens): edge right 3811.0 (0x456E3000), edge left -3811.0 (0xC56E3000), Whispy x 0.0, then the
//       vanilla top 1000.0 / bottom -10.0 / zero (it skips the lwc1 of POS_X). Otherwise, unless Global.current_screen
//       (0x800A4AD0, scene_curr) == 1, Toggles.entry_whispy_mode[1] (0x80466F44) == 2 scales both edges by 1.09375
//       (0x3F8C0000), == 3 by 1.1953125 (0x3F990000). The fragment also scales f24 (top), but the parent reloads f24
//       = 1000.0 at 0x801059B8 after the j-back, so that product is dead and not folded.
//       The fragment's first word (0x8048D37C, lwc1 f28, 0xA98(at)) is vanilla's displaced 0x801059A8 word, same
//       bytes, with at = 0x8013 from 0x8010599C: edge left = vanilla .rodata 0x80130A98 = -2325.0, which is
//       GRPUPUPU_WHISPY_WINDBOX_EDGELEFT below. The manifest checks this fragment's own code from 0x8048D380.
//   0x80105A50  Hazards.dreamland_wind_speed_max_    (src/Hazards.asm:3092, jal 0x8048D334)
//       Base wind velocity: mode 0 or 1 -> 6.0 (vanilla 0x40C0); any other mode -> 30.0 (0x41F0). The asm comment
//       says super = 20 (0x41A0), but in the ROM bytes (0x8048D354: beq t2,t1 / li t1,2 / beq t2,t1 / lui at,0x41A0 /
//       lui at,0x41F0) t2 = 1 and t1 = 2 at the second beq, so it is never taken; its delay-slot lui at, 0x41A0 is
//       overwritten by the fall-through lui at, 0x41F0. 20.0 is dead code and not folded.
//   0x80105A74  Hazards.dreamland_wind_speed_multiplier_ (src/Hazards.asm:3038, jal 0x8048D2B4)
//       Distance decay: mode 1 (JAPANESE) -> 0.0003 (0x399D4952); every other path (mode 0, 1P screen, super,
//       hyper) -> 0x3A1D4952, which is the vanilla U value at 0x80130AA0 (0.0006). So: mode == 1 ? 0.0003 : 0.0006.
//
// Both fragments with a jal read the toggle on every fighter; the C reads it in the loop too. Top, bottom and zero
// are locals (vanilla keeps them in f24/f26/f22); with them IDO's frame is vanilla's 0x80.
// The fragments' own scratch stores (t1/t2/f2 at sp-0x10..sp, below the parent's frame) are not reproduced.
// Rule 2 scan of 0x02C00000..+4 MB: the only j/jal into the parent are the parameters fragment's two j-backs
// (0x8048D3C8 -> 0x801059C8, 0x8048D440 -> 0x801059AC).
#include <gr/ground.h>
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

#define RMX_GKIND_DREAM_GREENS      0x95        // Stages.id.DREAM_LAND_SR
#define RMX_SCENE_1P                1           // Global.current_screen value the fragments test
#define RMX_WHISPY_MODE_JAPANESE    1
#define RMX_WHISPY_MODE_SUPER       2
#define RMX_WHISPY_MODE_HYPER       3

extern s32 rmxToggleEntryWhispyMode[];          // Toggles.entry_whispy_mode; [1] = current value

void rmxHP_grPupupuWhispySetWindPush(void)
{
    GObj *fighter_gobj = gGCCommonLinks[nGCCommonLinkIDFighter];
    sb32 lr_wind = gGRCommonStruct.pupupu.lr_players;
    f32 edge_right, edge_left, whispy_x;
    f32 top, bottom, zero;

    if (fighter_gobj == NULL)
    {
        return;
    }
    // Hazards.dream_land_wind_parameters
    if (RMX_IX(gSCManagerBattleState, 1, gkind, 0) == RMX_GKIND_DREAM_GREENS)
    {
        edge_right = 3811.0F;
        edge_left = -3811.0F;
        whispy_x = 0.0F;
    }
    else
    {
        edge_right = GRPUPUPU_WHISPY_WINDBOX_EDGERIGHT;
        edge_left = GRPUPUPU_WHISPY_WINDBOX_EDGELEFT;

        if (gSCManagerSceneData.scene_curr != RMX_SCENE_1P)
        {
            if (rmxToggleEntryWhispyMode[1] == RMX_WHISPY_MODE_SUPER)
            {
                edge_right = 1.09375F * edge_right;
                edge_left = 1.09375F * edge_left;
            }
            else if (rmxToggleEntryWhispyMode[1] == RMX_WHISPY_MODE_HYPER)
            {
                edge_right = 1.1953125F * edge_right;
                edge_left = 1.1953125F * edge_left;
            }
        }
        whispy_x = GRPUPUPU_WHISPY_POS_X;
    }
    top = GRPUPUPU_WHISPY_WINDBOX_TOP;
    bottom = GRPUPUPU_WHISPY_WINDBOX_BOTTOM;
    zero = 0.0F;

    while (fighter_gobj != NULL)
    {
        FTStruct *fp = ftGetStruct(fighter_gobj);
        DObj *joint = fp->joints[nFTPartsJointTopN];
        f32 dist_x;
        Vec3f push;
        f32 pos_x = joint->translate.vec.f.x, pos_y = joint->translate.vec.f.y;

        if ((pos_y <= top) && (pos_y >= bottom))
        {
            if
            (
                ((lr_wind == 0) && (pos_x >= edge_left)  && (pos_x <= whispy_x)) ||
                ((lr_wind != 0) && (pos_x <= edge_right) && (pos_x >= whispy_x))
            )
            {
                dist_x = ((pos_x < whispy_x) ? -(pos_x - whispy_x) : (pos_x - whispy_x));

                // Hazards.dreamland_wind_speed_max_ (6.0 for mode 0 or 1, else 30.0) and
                // Hazards.dreamland_wind_speed_multiplier_ (0.0003 for JAPANESE, else vanilla 0.0006)
                push.x = (((rmxToggleEntryWhispyMode[1] == 0) || (rmxToggleEntryWhispyMode[1] == RMX_WHISPY_MODE_JAPANESE)) ?
                          GRPUPUPU_WHISPY_WIND_VEL_BASE : 30.0F) -
                         (dist_x * ((rmxToggleEntryWhispyMode[1] == RMX_WHISPY_MODE_JAPANESE) ? 0.0003F : GRPUPUPU_WHISPY_WIND_DIST_DECAY));

                if (push.x > zero)
                {
                    push.z = zero;
                    push.y = zero;

                    push.x = (lr_wind == 0) ? -push.x : push.x;

                    ftParamSetVelPush(fighter_gobj, &push);
                }
            }
        }
        fighter_gobj = fighter_gobj->link_next;
    }
}
