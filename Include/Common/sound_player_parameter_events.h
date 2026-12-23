#ifndef COMMON_SOUND_PLAYER_PARAMETER_EVENTS_H
#define COMMON_SOUND_PLAYER_PARAMETER_EVENTS_H
#include "types.h"
#include "Common/runtime_declarations.h"

struct SoundPlayerWordParameterEvent;
/**
 * @behavior Sound player event that sets a parameter to a float value at a given event time.
 */
struct SoundPlayerWordParameterEvent {
    s16 type;
    s32 eventTime;
    f32 value;
};

union ALSndpEvent;
/**
 * @behavior Sound player event union read either as a full audio library event message or as a type and state pointer pair.
 */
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
/**
 * @behavior Sound player event that sets a parameter to a signed byte value at a given event time.
 */
struct SoundPlayerByteParameterEvent {
    s16 type;
    s32 eventTime;
    s8 value;
};

struct SoundPlayerWordParameterEvent;
typedef struct SoundPlayerWordParameterEvent SoundPlayerWordParameterEvent;
#endif
