/* SRD twin of pc/callee/rmxCountdownPlayStep.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 2b21c44c6659ff2b0a87ab8bd2441765c06ddeb5f723488b4af86bd137ed7a78
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): PokemonAnnouncer.opening_comment (0x8050FFA4), rmxHP_ifCommonCountdownThread from src/remix/hook-parents/ifCommonCountdownThread.c.
#include <if/interface.h>
#include <sys/objman.h>
#include <sys/objdef.h>
#include <sc/scene.h>

#ifdef PORT
#include <if/ifremixcountdown.h>
#endif
#include "rmx.h"

#ifdef PORT
#define GO_ARGUMENT u16 voice_fgm
#define GO_VOICE voice_fgm
#else
#define GO_ARGUMENT void
#define GO_VOICE nSYAudioVoiceAnnounceGo
#endif

#define RMX_STAGE_BLUE      0x48
#define RMX_STAGE_MK64_A    0xA6
#define RMX_STAGE_MK64_B    0xA3
#define RMX_GKIND           (gSCManagerBattleState->gkind)  // *Global.match_info, byte 1

#ifndef PORT
extern u8 dIFCommonTrafficGoBacklightR[], dIFCommonTrafficGoBacklightG[], dIFCommonTrafficGoBacklightB[];
extern u8 dIFCommonTrafficGoShadowR[], dIFCommonTrafficGoShadowG[], dIFCommonTrafficGoShadowB[];
extern IFTraffic dIFCommonTrafficSpriteData[];
#endif
extern s32 rmxPokemonAnnouncerToggle(void);             // PokemonAnnouncer.toggle_announcer_ (0x80511104), O32: own
                                                        // 16-byte frame, saves the t0/t1 it uses, result in v0
extern s32 RMX_XN(syUtilsRandIntRange)(s32 range);

#define RMX_OPENING_COMMENT_FGM 0x479                   // first of the 3 opening-comment voices

// The stage dispatch is in static helpers so that this function keeps vanilla's registers and 0x68 stack frame
// (written inline, IDO keeps the stage ids in extra saved registers and the frame grows to 0x80).
static void rmxHPStoplightCount(u32 voice, u32 blue_fgm);
static void rmxHPStoplightGo(GO_ARGUMENT);
static void rmxHPOpeningComment(void);

#ifdef PORT
/* The native countdown thread already owns the timer, lamps and GO
 * transition. It passes the voice for each of the four sound sites. */
void rmxCountdownPlayStep(IFRemixCountdownStep step, u16 voice_fgm)
{
    switch (step)
    {
    case nIFRemixCountdownStepThree:
        rmxHPStoplightCount(voice_fgm, 0x5CB);
        break;
    case nIFRemixCountdownStepTwo:
        rmxHPOpeningComment();
        rmxHPStoplightCount(voice_fgm, 0x5CC);
        break;
    case nIFRemixCountdownStepOne:
        rmxHPStoplightCount(voice_fgm, 0x5CD);
        break;
    case nIFRemixCountdownStepGo:
        rmxHPStoplightGo(voice_fgm);
        break;
    }
}
#else
// 0x801122F4
void rmxHP_ifCommonCountdownThread(GObj *interface_gobj)
{
    SObj *sobj;
    SObj *other_sobj;
    SObj *new_sobj;
    s32 timer;
    f32 rscale;
    f32 scale;
    s32 main_status;
    s32 lamp_status;
    SObj *child_sobj;

    for (timer = 0; timer < 60; timer++)
    {
        sobj = SObjGetStruct(interface_gobj);

        while (sobj != NULL)
        {
            sobj->pos.y += 0.8833333F;

            sobj = sobj->next;
        }
        gcSleepCurrentGObjThread(1);
    }
    sobj = ifGetSObj(interface_gobj);

    main_status = lamp_status = -1;

    child_sobj = sobj->next->next;

    while (TRUE)
    {
        switch (timer)
        {
        case I_SEC_TO_TICS(2):
            main_status = lamp_status = 6;

            // Hazards.stoplight_1
            rmxHPStoplightCount(nSYAudioVoiceAnnounceThree, 0x5CB);
            break;

        case I_SEC_TO_TICS(3):
            main_status = lamp_status = 7;

            // Hazards.stoplight_2
            rmxHPOpeningComment();                                  // Hazards.stoplight_2

            rmxHPStoplightCount(nSYAudioVoiceAnnounceTwo, 0x5CC);
            break;

        case I_SEC_TO_TICS(4):
            main_status = lamp_status = 8;

            // Hazards.stoplight_3
            rmxHPStoplightCount(nSYAudioVoiceAnnounceOne, 0x5CD);
            break;

        case I_SEC_TO_TICS(5):
            ifCommonAnnounceGoMakeInterface();
            ifCommonAnnounceGoSetStatus();
            ifCommonPlayerDamageSetShowInterface();

            main_status = lamp_status = 9;

            // Hazards.stoplight_go
            rmxHPStoplightGo();

            break;

        case I_SEC_TO_TICS(6):
            goto finish;
        }
        if (lamp_status != -1)
        {
            if (main_status != -1)
            {
                gcEjectSObj(sobj->next);
                gcEjectSObj(sobj);

                sobj = ifCommonTrafficMakeSObj(interface_gobj, lamp_status);

                sobj->sprite.scalex = sobj->sprite.scaley = scale = 3.0F;

                new_sobj = ifCommonTrafficMakeSObj(interface_gobj, lamp_status + 5);

                if (lamp_status == 9)
                {
                    other_sobj = child_sobj->prev;

                    child_sobj->sprite.red = dIFCommonTrafficGoBacklightR[1];
                    child_sobj->sprite.green = dIFCommonTrafficGoBacklightG[1];
                    child_sobj->sprite.blue = dIFCommonTrafficGoBacklightB[1];

                    child_sobj->envcolor.r = dIFCommonTrafficGoShadowR[1];
                    child_sobj->envcolor.g = dIFCommonTrafficGoShadowG[1];
                    child_sobj->envcolor.b = dIFCommonTrafficGoShadowB[1];

                    if (other_sobj != NULL)
                    {
                        other_sobj->next = child_sobj->next;
                    }
                    other_sobj = child_sobj->next;

                    if (other_sobj != NULL)
                    {
                        other_sobj->prev = child_sobj->prev;
                    }
                    new_sobj->next = child_sobj;

                    child_sobj->prev = new_sobj;
                    child_sobj->next = NULL;
                }
            }
            if (scale != 1.0F)
            {
                scale -= 0.2F;

                if (scale < 1.0F)
                {
                    scale = 1;
                }
                sobj->sprite.scalex = sobj->sprite.scaley = scale;

                rscale = (scale - 1.0F) * 0.5F;

                sobj->pos.x = dIFCommonTrafficSpriteData[lamp_status].pos.x - (rscale * sobj->sprite.width);
                sobj->pos.y = dIFCommonTrafficSpriteData[lamp_status].pos.y - (rscale * sobj->sprite.height);
            }
        }
        timer++;

        gcSleepCurrentGObjThread(1);

        main_status = -1;
    }
finish:
    for (timer = timer; timer < I_SEC_TO_TICS(7); timer++)
    {
        sobj = SObjGetStruct(interface_gobj);

        while (sobj != NULL)
        {
            sobj->pos.y += (-0.8833333F);

            sobj = sobj->next;
        }
        gcSleepCurrentGObjThread(1);
    }
    gcEjectGObj(NULL);
    gcSleepCurrentGObjThread(1);
}
#endif

// Hazards.stoplight_1, _2 and _3 (the same dispatch)
static void rmxHPStoplightCount(u32 voice, u32 blue_fgm)
{
    switch (RMX_GKIND)
    {
    case RMX_STAGE_BLUE:
        func_800269C0_275C0(blue_fgm);
        break;

    case RMX_STAGE_MK64_A:
    case RMX_STAGE_MK64_B:
        func_800269C0_275C0(voice);
        func_800269C0_275C0(0x405);
        break;

    default:
        func_800269C0_275C0(voice);
        break;
    }
}

// Hazards.stoplight_go
static void rmxHPStoplightGo(GO_ARGUMENT)
{
    switch (RMX_GKIND)
    {
    case RMX_STAGE_BLUE:
        func_800269C0_275C0(0x5CE);
        break;

    case RMX_STAGE_MK64_A:
    case RMX_STAGE_MK64_B:
        func_800269C0_275C0(0x406);
        // fallthrough
    default:
        func_800269C0_275C0(GO_VOICE);
        break;
    }
}

// PokemonAnnouncer.opening_comment (0x8050FFA4)
static void rmxHPOpeningComment(void)
{
    if (rmxPokemonAnnouncerToggle() == 0)
    {
        func_800269C0_275C0(RMX_OPENING_COMMENT_FGM + syUtilsRandIntRange(3));
    }
}
