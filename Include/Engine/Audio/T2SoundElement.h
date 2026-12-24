#ifndef ENGINE_AUDIO_T2SOUNDELEMENT_H
#define ENGINE_AUDIO_T2SOUNDELEMENT_H
#include "Common/music_track_volume.h"
#include "types.h"
#include "Sound/sound.h"
#include "Common/vector.h"


extern s32 SoundElement_PlayPositionedSoundWithScale(s32 trackId, CVector3 soundPosition, s32 spatialMode, s32 ownerId, f32 playbackScale);

extern s32 SoundElement_PlayFlatSound(s32 track);

extern s32 SoundElement_PlayInstrumentAtPosition(s32 index, CVector3 position, s32 voiceParameter);


extern void SoundElement_PlayDialogGroup(s32 callback);






extern void SoundElement_StopAudioExceptKey(s32 retainedKey);




extern s32 Sound_StopSoundsByIdentifier(void *context, s32 id);

struct GameAudioContext;

extern void Sound_InitializeContext(struct GameAudioContext *context);

extern int SoundElement_CountOwnerVoices(int owner);


s32 Sound_HasActiveOrPendingSound(struct GameAudioContext *, s32);
extern s32 SoundElement_PlaySoundAtPosition(s16 track, CVector3 soundPosition, s32 position, s32 ownerId);
extern void SoundElement_DisableMusicGainOverride(void);
#endif
