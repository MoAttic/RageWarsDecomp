#ifndef LIBULTRA_AUDIO_SYNTHESIZER_H
#define LIBULTRA_AUDIO_SYNTHESIZER_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/alauxbus_s.h"
#include "Common/alparam_s.h"
#include "Common/audio_effect_chain.h"
#include "Common/audio_loaddecodedsamples.h"
typedef struct PVoice_s PVoice_s;

/**
 * A physical voice: its decoder, resampler and envelope mixer chain.
 * @behavior The synthesizer MUST build the three filters before the voice is allocated.
 */
struct PVoice_s {
    /** Link in a driver voice list. @behavior MUST be on exactly one list. */
    ListLink node;
    /** Virtual voice bound to this voice. @behavior MUST be null while the voice is free. */
    struct Opaque_ALVoice_s *vvoice;
    /** Filter that receives voice updates. @behavior MUST point at the envelope mixer. */
    ALFilter_s14 *channelKnob;
    /** Sample loading filter. @behavior MUST feed the resampler. */
    ALLoadFilter48_2 decoder;
    /** Pitch resampler. @behavior MUST feed the envelope mixer. */
    ALResampler_s resampler;
    /** Volume and pan mixer. @behavior MUST feed an effect bus. */
    ALEnvMixer envmixer;
    /** Sample delay before updates apply. @behavior Updates MUST add it to their delta time. */
    s32 offset;
};

/**
 * Finds the player whose next event is due first.
 * @behavior The driver MUST have at least one player.
 * @param drvr the synthesis driver
 * @param client receives the due player
 * @return samples until that player is due
 */
extern s32 __nextSampleTime(ALSynth4C *drvr, ALPlayer_s14 **client);
extern void*__allocParam(void);
extern void __freeParam(void*parameterStorage);
extern void _freePVoice(s32 synthesizer, s32 listLink);
extern s32 _timeToSamples(ALSynth*synth, s32 microseconds);
extern const char s_audioSynthesizerText[];

s32 alResampleParam(void *resampler, s32 parameterId, s32 parameterValue);

extern ALGlobals *g_audioGlobals;

#endif
