#ifndef COMMON_MUSIC_TRACK_VOLUME_H
#define COMMON_MUSIC_TRACK_VOLUME_H
#include "types.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
struct MusicFadeState;

extern void SoundElement_StopAudioByKey(s32 matchingKey);


extern void SoundElement_StopSoundsByIdentifier(s32 soundId);

struct MusicStopState;

extern void SoundElement_UpdateContext(void);


extern float g_defaultMusicGain;

extern float g_musicFadeGainStep;


struct MusicFadeState;
typedef struct MusicFadeState MusicFadeState;

extern float g_sequencerInitialVolumeScale;

struct Track;

struct MusicStopState;
typedef struct MusicStopState MusicStopState;






extern void SoundElement_InitializeContext(void);







extern float g_sequencerVolumePercentScale;

extern float g_sequencerVolumeScale;
extern float g_sequencerOverrideVolumePercentScale;


extern int SoundElement_PlayFlatInstrument(int index);



extern void SoundElement_StopDialog(void);

extern void SoundElement_StopAudioByMask(s32 matchingFlags);

extern s32 alLoadParam(void *, s32, struct ALWaveTable_s *);
extern s32 alEnvmixerParam(void *, s32, void *);

struct GameAudioContext;
extern s32 Sound_PlaySoundAtPosition(struct GameAudioContext *, s32, CVector3, s32, s32);
#endif
