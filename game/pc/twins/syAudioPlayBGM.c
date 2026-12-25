/* SRD twin of src/remix/hook-parents/syAudioPlayBGM.c (written by make_twin.py).
 * source-sha256-lf: 221cd89ce2cd48a97109a32d4fcffc71039dcd4366099516959969fd80a65a75
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_syAudioPlayBGM -> BSR's syAudioPlayBGM through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: syAudioPlayBGM (vanilla 0x80020AB4, main, ROM 0x0216B4, 84 bytes).
// Folded Remix 2.0.1 patches:
//   0x80020AB4  BGM.play_music_._guard (src/BGM.asm:337, fragment 0x804869B4, 84 B):
//               stores dSYTaskmanUpdateCount to FD.music_fix_.timer_start (0x8048AFC0);
//               if play_music toggle (0x80462AB4) == 0, tail-calls BGM.play_music_._toggle_off (0x80486994).
//   0x80020AF8  BGM.set_safe_id_on_play_ (src/BGM.asm:1419, fragment 0x80489828, 16 B):
//               stores bgm to BGM.safe_id (0x80489848) when bgm < seqCount.
#include <sys/audio.h>
#include <sys/scheduler.h>
#include <sys/dma.h>
#include <sys/main.h>
#include <PR/rcp.h>
#include <PR/gu.h>
#include "rmx.h"

extern ALSeqFile *sSYAudioSeqFile;
extern u8 *sSYAudioCSPlayerStatuses;
extern s32 *sSYAudioBGMPlayingIDs;
extern u32 dSYTaskmanUpdateCount;
extern s32 RMX_XN(rmxBgmPlayMusicToggleOff)(void);

s32 rmxHP_syAudioPlayBGM(s32 sngplayer, u32 bgm)
{
    RMX_AUDIO_STAMP();

    if (RMX_AUDIO_ENABLED() == 0)
    {
        return RMX_AUDIO_OFF();
    }

    if (RMX_AUDIO_VALID())
    {
        sSYAudioCSPlayerStatuses[sngplayer] = AL_PLAYING;
        sSYAudioBGMPlayingIDs[sngplayer] = bgm;
        RMX_AUDIO_SAFE() = bgm;

        RMX_AUDIO_PLAYED();
    }
    else return -1;
}
