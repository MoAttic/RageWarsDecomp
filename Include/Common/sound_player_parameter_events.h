#ifndef COMMON_SOUND_PLAYER_PARAMETER_EVENTS_H
#define COMMON_SOUND_PLAYER_PARAMETER_EVENTS_H
#include "types.h"
#include "Common/runtime_declarations.h"

struct SoundPlayerWordParameterEvent;
struct SoundPlayerWordParameterEvent {
    s16 type;
    s32 eventTime;
    f32 value;
};

union ALSndpEvent;
union ALSndpEvent {
    ALEvent msg;
    struct {
        s16 type;
        void *state;
    } common;
};



union ALSndpEvent;




struct SoundPlayerByteParameterEvent;
typedef struct SoundPlayerByteParameterEvent SoundPlayerByteParameterEvent;



union ALSndpEvent;
typedef union ALSndpEvent ALSndpEvent;



struct SoundPlayerByteParameterEvent;
struct SoundPlayerByteParameterEvent {
    s16 type;
    s32 eventTime;
    s8 value;
};

struct SoundPlayerWordParameterEvent;
typedef struct SoundPlayerWordParameterEvent SoundPlayerWordParameterEvent;
#endif
