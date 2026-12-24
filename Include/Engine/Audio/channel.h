#ifndef ENGINE_AUDIO_CHANNEL_H
#define ENGINE_AUDIO_CHANNEL_H
struct Channel;
#ifndef COMMON_CHANNEL_INNER_H
#define COMMON_CHANNEL_INNER_H
#include "types.h"
#include "Common/gameplay_camera.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/cartridgereadworker.h"
#include "types.h"
#include "Common/sharedplayer.h"

/**
 * Volume mix of one sound voice, from the start frame to the pitch ramp.
 *
 * @behavior The part of a voice record that volume setup and update address as one block.
 */
typedef struct AudioVolumeMix {
    s32 key; /* frame the voice was started in */
    s32 delayFrames; /* frames left before a queued sound starts */
    s32 left; /* left volume level */
    s32 right; /* right volume level */
    s16 fxMix; /* effect send before the context offset */
    f32 pitch; /* playback pitch ratio */
    s16 pan; /* 0 left, 64 center, 127 right */
    f32 attenuation; /* distance attenuation of the current frame */
    f32 baseAttenuation; /* attenuation at start */
    f32 pitchFactor; /* pitch ratio factor of the pitch motion */
    s16 priority; /* voice priority, higher survives stealing */
    s16 channel; /* exclusive key of the sound group */
    s16 variant; /* sound variant */
    s32 clearedBeforePosition; /* handle of a queued voice, -1 otherwise */
    CVector3 position; /* world position of the sound */
    s32 flag; /* address of a followed position, 0 for none */
    s8 distanceMode; /* attenuation curve, 0 to 2 */
    s32 clearedAfterDistanceMode; /* first pitch motion rate, cleared on reset */
    s32 clearedBeforeEnvelope; /* second pitch motion rate, cleared on reset */
    VoicePitchSweep pitchSweep; /* pitch ramp */
} AudioVolumeMix;

struct GameAudioContext;
/**
 * Volume envelope of one sound voice.
 *
 * @behavior Holds the three envelope levels, the frames of the ramp and the delay before it starts.
 */
typedef struct AudioVolumeControl {
    u16 levels[3]; /* start, ramp start and target levels */
    s16 frames; /* frames of the ramp */
    s16 delay; /* frames before the ramp starts */
} AudioVolumeControl;

/**
 * Sound voice as the volume update reads it.
 *
 * @behavior Holds the voice keys, the volume mix, the volume envelope, the pan ramp, the playback state, the
 *    audio context and the volume scale.
 */
typedef struct AudioVolumeVoice {
    s32 soundHandleIndex; /* slot of the context handle table, -1 without one */
    s32 sound; /* play id shared by the records of one sound */
    s32 primaryKey; /* -1 marks a free record */
    s32 secondaryKey; /* serial of the voice */
    AudioVolumeMix mix; /* volume mix */
    AudioVolumeControl control; /* volume envelope */
    f32 envelopeValue; /* current volume ramp level */
    f32 envelopeStep; /* change of the level per frame */
    VoicePanSweep panSweep; /* pan ramp */
    s32 pending; /* frames left before the voice starts */
    s32 flags; /* state and sound flags */
    s32 soundId; /* sound id */
    s32 releasePending; /* nonzero releases the voice */
    struct GameAudioContext *context; /* owning audio context */
    s32 ownerKey; /* owner key of the sound */
    f32 pitchScale; /* pitch scale given when the sound started */
    s32 followTrack; /* nonzero stops the voice when the track changes */
    s32 fixedPosition; /* nonzero keeps pan and volume */
    s32 musicGainScalingEnabled; /* nonzero ducks the voice for dialog */
    f32 volumeScale; /* per sound volume scale */
} AudioVolumeVoice;

struct ScreenMessageOwner;
extern void Gsky_ReleaseScreenMessageRendering(struct ScreenMessageOwner *owner);


extern float k_screenMessageChannelLevelScale;



extern float k_screenMessageWaveLevelScale;

extern float k_floorSurfaceLowerDistance;

extern void Gsky_SetShakeChannel(struct Channel *channel, float inputLevel, int waveMode);




extern void Gsky_StartFadeModeOne(char *object);


struct Channel;
/**
 * One camera shake channel.
 *
 * @behavior Holds a mode word, a level and three state words.
 */
struct Channel {
    s32 mode; /* wave mode */
    f32 level; /* scaled shake level */
    s32 state[3]; /* wave state words, cleared on reset */
};

struct Channel;


extern void Gsky_InitializeShakeRecord(void *channelRecord);




extern float k_screenMessageInitialNearestDistance;


extern float k_screenMessageWaveDefault;

extern int Gsky_StartFadeModeTwo(void *outputStorage);



struct GameplayCamera;
extern void Gsky_ActivateMessagePool(struct ScreenMessageOwner *owner, struct GameplayCamera *pool);

extern void Gsky_ReleaseMessageBuffer(void *bufferOwner);

extern s32 Gsky_UpdateShakeRecord(s32 waveRecord);









struct Wave;
/**
 * Shake wave descriptor, with the layout of one shake axis.
 *
 * @behavior Holds the wave kind, the shake level and its peak, then the amplitude and the phase.
 */
struct Wave {
    s32 kind; /* 1 sine, 0 noise */
    f32 value; /* shake level */
    f32 lastShake; /* decaying peak of the level */
    f32 amplitude; /* wave amplitude */
    f32 phase; /* sine phase angle */
};

extern float k_floorSurfaceDistanceScale;

extern double k_screenMessageScaleDivisorStep;




extern void Gsky_FloorSurfaceNoOp(void);


extern void Gsky_InitializeShakeChannel(void *channelStorage);


extern float k_screenMessageWavePhaseScale;


struct Wave;
extern f32 Gsky_SampleShakeWave(struct Wave *wave);


extern float k_floorShakeTargetHorizontal;

extern void Gsky_AllocateMessageBuffer(void *messageBuffer, s32 count);




extern void Gsky_SetShakeRecord(CShake *record, f32 first, f32 second, f32 third, f32 value, s32 mode, CVector3 triple);


extern void Gsky_AllocateScreenMessageStorage(void *screenMessageOwner, int count);

extern float k_floorSurfaceUpperDistance;

extern void Gsky_UpdateFloorSurface(void *gameplayCamera);

extern void Gsky_ViewportUpdateNoOp(void);






struct CCameraText_t;

#endif
#endif
