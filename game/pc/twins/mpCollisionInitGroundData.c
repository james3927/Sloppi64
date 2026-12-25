/* SRD twin of src/remix/hook-parents/mpCollisionInitGroundData.c (written by make_twin.py).
 * source-sha256-lf: 693a064fc6b538d99ccc5a8b1a4d3745c60bb5ef6776447559da6df67a4bc31f
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_mpCollisionInitGroundData -> BSR's mpCollisionInitGroundData through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: mpCollisionInitGroundData (vanilla 0x800FC284, ovl2, ROM 0x077A84, 356 bytes).
//
// Vanilla body from ref/ssb-decomp-re src/mp/mpcollision.c with Remix 2.0.1 patches folded in:
//   0x800FC29C/A0  inline patch replacing dMPCollisionGroundFileInfos with Stages.stage_file_table (0x804577AC).
//   0x800FC314     BGM.apply_alt_or_random_music_ (jal 0x80486100, 96 bytes; delay slot stores gMPCollisionGroundData):
//                  if gSCManagerBattleState->game_type == 0 and *(s32*)(file_base + 0x7C) == 0x18 (FD BGM),
//                  writes 0x19 to *(s32*)(file_base + 0x7C); then clears BGM.random_disabled, calls
//                  BGM.alternate_music_(), and if BGM.random_disabled == 0 calls BGM.random_music_().
// Live-in registers: none.
#include <mp/map.h>
#include <mp/mpcollision.h>
#include <sc/scene.h>
#include <lb/library.h>
#include <sys/malloc.h>
#include <sys/debug.h>
#include "rmx.h"

typedef struct RmxStageFileInfo { u32 file_id; intptr_t offset; } RmxStageFileInfo;
extern RmxStageFileInfo RMX_XN(rmxStagesStageFileTable)[];   // Stages.stage_file_table (0x804577AC)
extern char RMX_XN(sMPCollisionNotFoundCll)[];
extern u32 RMX_XN(rmxBgmRandomDisabled);                     // BGM.random_disabled (0x80486164)
extern void RMX_XN(rmxBgmAlternateMusic)(void);              // BGM.alternate_music_ (0x80486168)
extern void RMX_XN(rmxBgmRandomMusic)(void);                 // BGM.random_music_ (0x80486A08)
extern void scManagerRunPrintGObjStatus(void);
extern void mpCollisionInitLineIDsAll(void);
extern void mpCollisionAllocVertexInfo(void);
extern void func_ovl2_800FB554(void);
extern s32 mpCollisionAllocLinesGetCountTotal(void);
extern void mpCollisionAllocYakumono(DObjDesc *dobjdesc);

// 0x800FC284
void rmxHP_mpCollisionInitGroundData(void)
{
    MPGeometryData *gdata;
    RMX_STAGE_LOCAL();

    file_base = lbRelocGetExternHeapFile
    (
        RMX_STAGE_FILE().file_id,
        syTaskmanMalloc
        (
            lbRelocGetFileSize(RMX_STAGE_FILE().file_id),
            0x10
        )
    );
    gMPCollisionGroundData = lbRelocGetFileData
    (
        MPGroundData*,
        file_base,
        RMX_STAGE_FILE().offset
    );

    // BGM.apply_alt_or_random_music_ (jal 0x80486100 at 0x800FC314)
    if (RMX_STAGE_DEMO())
    {
        s32 bgm = RMX_STAGE_TRACK();
        bgm += -0x18;
        if (bgm == 0)
        {
            RMX_STAGE_TRACK() = 0x19;
        }
    }
    RMX_STAGE_DISABLED() = 0;
    RMX_STAGE_ALTERNATE();
    if (RMX_STAGE_DISABLED() == 0)
    {
        RMX_STAGE_RANDOM();
    }

    RMX_STAGE_GEOMETRY();
    gdata = gMPCollisionGeometry;

    if (gdata == NULL)
    {
        while (TRUE)
        {
            syDebugPrintf(RMX_STAGE_ERROR());
            scManagerRunPrintGObjStatus();
        }
    }
    gMPCollisionVertexData  = RMX_STAGE_VERTICES();
    gMPCollisionVertexIDs   = RMX_STAGE_IDS();
    gMPCollisionVertexLinks = RMX_STAGE_LINKS();
    gMPCollisionMapObjs     = RMX_STAGE_OBJECTS();

    RMX_STAGE_COUNT();

    mpCollisionInitLineIDsAll();
    mpCollisionAllocVertexInfo();
    func_ovl2_800FB554();
    mpCollisionAllocYakumono(RMX_STAGE_DOBJ());

    gMPCollisionLightColor.r = 0xFF;
    gMPCollisionLightColor.g = 0xFF;
    gMPCollisionLightColor.b = 0xFF;
    gMPCollisionLightColor.a = 0xFF;

    gMPCollisionLightAngleX = gMPCollisionGroundData->light_angle.x;
    RMX_STAGE_LIGHT();
}
