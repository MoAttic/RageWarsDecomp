#ifndef ENGINE_AUDIO_CHANNEL_H
#define ENGINE_AUDIO_CHANNEL_H
struct Channel;
#ifndef COMMON_CHANNEL_INNER_H
#define COMMON_CHANNEL_INNER_H
#include "types.h"
#include "Common/gameplay_camera.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "types.h"
#include "Common/sharedplayer.h"

/**
 * Volume mix record of one sound voice.
 *
 * @behavior Holds the frame, the left and right levels, the distance attenuation, the base attenuation, the
 *    priority and channel, the sound position and tracked position pointer, and the attenuation curve id.
 */
typedef struct AudioVolumeMix {
    s32 frame, reserved4;
    s32 left, right;
    u8 reserved10[0xC];
    f32 attenuation, baseAttenuation, spareAfterBaseAttenuation;
    s16 priority, channel;
    u8 reserved2C[8];
    CVector3 position;
    void *tracked;
    s8 curve;
    u8 reserved45[0x1F];
} AudioVolumeMix;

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
    s32 mode;
    f32 level;
    s32 state[3]; /* 0x08..0x10 */
};

struct Channel;
struct CameraShakeRecordView;
/**
 * View of a camera shake record.
 *
 * @behavior Holds a triple and a value after an eight byte header, followed by three shake channels.
 */
struct CameraShakeRecordView {
    char pad[8];
    Triple triple;
    f32 value;
    struct Channel channels[3];
};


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
 * Shake wave descriptor.
 *
 * @behavior Holds the wave kind, then the amplitude and phase at offsets 0xC and 0x10.
 */
struct Wave {
    s32 kind;
    char pad4[0xC - 4];
    f32 amplitude;
    f32 phase;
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




struct CameraShakeRecordView;
extern void Gsky_SetShakeRecord(struct CameraShakeRecordView *record, f32 first, f32 second, f32 third, f32 value, s32 mode, Triple triple);


extern void Gsky_AllocateScreenMessageStorage(void *screenMessageOwner, int count);

extern float k_floorSurfaceUpperDistance;

extern void Gsky_UpdateFloorSurface(void *gameplayCamera);

extern void Gsky_ViewportUpdateNoOp(void);






struct CCameraText_t;

#endif
#endif
