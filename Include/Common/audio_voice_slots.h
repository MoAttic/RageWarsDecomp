#ifndef COMMON_AUDIO_VOICE_SLOTS_H
#define COMMON_AUDIO_VOICE_SLOTS_H
#include "types.h"
#include "Common/sharedplayer.h"
extern f32 g_initialVoiceUnitScale;

extern float g_spatialSoundRangeSquared;

extern int g_peakActiveVoiceCount;

extern float g_distancePitchRestFactor;

extern float g_voicePlaybackTimeThreshold;

struct ViewChannelUpdateVoicePlayback;

extern float g_voiceAttenuationOutputScale;

extern float g_voiceDistanceAttenuationConstants;

extern float g_distancePitchInitialFactor;

extern float g_voicePitchTableBase;

struct Emitter;

extern float g_voicePoolInitialUnitScale;

struct ViewChannelUpdateVoicePlayback;
typedef struct ViewChannelUpdateVoicePlayback ViewChannelUpdateVoicePlayback;

extern float g_distancePitchFactorBounds;

struct Emitter;
typedef struct Emitter Emitter;

#endif
