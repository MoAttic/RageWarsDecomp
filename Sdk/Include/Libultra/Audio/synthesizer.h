#ifndef LIBULTRA_AUDIO_SYNTHESIZER_H
#define LIBULTRA_AUDIO_SYNTHESIZER_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/alauxbus_s.h"
typedef struct PVoice_s PVoice_s;
typedef struct ALEnvMixer4C ALEnvMixer4C;

struct ALEnvMixer4C {
    char pad[0x4C];
};
struct PVoice_s {
    ListLink node;
    struct Opaque_ALVoice_s *vvoice;
    ALFilter_s14 *channelKnob;
    ALLoadFilter decoder;
    ALResampler resampler;
    ALEnvMixer4C envmixer;
    s32 offset;
};

extern void*__allocParam(void);
extern void __freeParam(void*parameterStorage);
extern void _freePVoice(s32 synthesizer, s32 listLink);
extern s32 _timeToSamples(ALSynth*synth, s32 microseconds);
extern const char s_audioSynthesizerText[];

s32 alResampleParam(void *resampler, s32 parameterId, s32 parameterValue);

extern ALGlobals *g_audioGlobals;

#endif
