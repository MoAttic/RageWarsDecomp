#ifndef VOICE_VOICE_H
#define VOICE_VOICE_H
#include "Engine/Audio/voice.h"
#include "Common/audio_voice_slots.h"
#include "Audio/voice_and_spatial_source_views.h"
#include "Audio/voice.h"
struct Voice;
struct VoicePool;
extern void Audio_InitializeVoiceRecord(void *, int owner, int);
extern s32 Audio_ReleaseMatchingExclusiveVoice(struct VoicePool *record, s16 value, s16 id);
extern void Audio_SetVoiceTrackId(void *, int newTrackId);
extern f32 Audio_ComputeSpatialAttenuationCurve(char *source, char *listener);
extern void Audio_SetVoicePan(struct Voice *voiceRecord, s32 panValue);
extern void Audio_QueryVoicePlaybackState(struct Voice *voiceRecord);
extern void Audio_StartSelectedVoice(struct Voice *voiceRecord);
extern void Audio_StopVoiceForDifferentKey(struct Voice *voiceRecord);
extern void Audio_DeallocateVoiceSlot(struct Voice *voiceRecord);

extern void SoundVoicePool_RetireFinishedSounds(void *soundVoicePool);
extern void SoundVoicePool_StopAll(void *soundVoicePool);
extern void SoundVoicePool_GetGlobalStateNoOp(void);
extern s32 Audio_GetVoiceSoundState(struct VoicePool *voicePool, s16 slotIndex);
extern void Audio_PlayVoiceSound(struct VoicePool *base, s16 index);
#endif
