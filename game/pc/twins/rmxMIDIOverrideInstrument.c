/* SRD twin of src/remix/m6/rmxMIDIOverrideInstrument.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: f4d9a7257097b0ff389cc90dd69cf71b85108c1a6fe9fbe83ab3af5cdf8268bc
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C2): MIDI.override_instrument_parameters_ (0x804113A0, 168 B), a leaf entered by jal from
// __n_CSPHandleMIDIMsg with the sequence player in $a0, the instrument in $a1, the channel in $a2, and the program
// number in the caller's $s8. It stores the instrument into the channel state (seqp->chanState[chan]), then the
// priority, bend range and the instrument's volume (vol2): priority and bend range come from the instrument unless
// the last played song (BGM.safe_id) has a Remix override table entry for that program that is nonzero. The shim
// replays the fragment's own words for the registers; this does the stores.
// Retyped 12 Dec from raw offsets (+0x68, 24-byte channels, +4/+8/+17, inst +2/+12) to the decomp's own types, so that
// BSR compiles its twin with the PC layout: retype_check.py shows the IDO object identical to the gated one.
// The volatile re-read of seqp->chanState keeps the loads the asm makes before each store.
#include <PR/ultratypes.h>
#include <n_audio/n_libaudio.h>
#include "rmx.h"

RMX_MIDI_SONG_DECL();                // BGM.safe_id, the last played bgm_id
RMX_MIDI_PRIORITY_DECL();     // 0x80411480, per song
RMX_MIDI_BEND_DECL();   // 0x80411A60, per song

#define CHANNELS(p) (*(ALChanState * volatile *)&(p)->chanState)

void rmxMIDIOverrideInstrument(N_ALCSPlayer *seqp, ALInstrument *inst, s32 chan, s32 program)
{
    u8 *prio;
    s16 *bend;
    u32 priority;
    s32 range;

    CHANNELS(seqp)[chan].instrument = inst;
    prio = RMX_MIDI_PRIORITY_ROW(program);
    priority = inst->priority;
    if ((prio != NULL) && (prio[program] != 0))
    {
        priority = prio[program];
    }
    bend = RMX_MIDI_BEND_ROW(program);
    range = inst->bendRange;
    if ((bend != NULL) && (bend[program] != 0))
    {
        range = bend[program];
    }
    CHANNELS(seqp)[chan].priority = priority;
    CHANNELS(seqp)[chan].bendRange = range;
    CHANNELS(seqp)[chan].vol2 = inst->volume;
}
