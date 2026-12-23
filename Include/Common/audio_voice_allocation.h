#ifndef COMMON_AUDIO_VOICE_ALLOCATION_H
#define COMMON_AUDIO_VOICE_ALLOCATION_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Audio/synth_player_and_voice_records.h"
typedef void ( *SharedRecV4)(void *, signed int, void *);

struct AudioPhysicalVoiceStealView;
typedef struct AudioPhysicalVoiceStealView AudioPhysicalVoiceStealView;

struct AudioFreeVoiceUpdateView;
typedef struct AudioFreeVoiceUpdateView AudioFreeVoiceUpdateView;

struct AudioVoiceAllocationUpdate;
typedef struct AudioVoiceAllocationUpdate AudioVoiceAllocationUpdate;

struct AudioIntegerControlUpdate;
typedef struct AudioIntegerControlUpdate AudioIntegerControlUpdate;

struct AudioFreeVoiceUpdateView;
/**
 * @behavior View of a free voice update. Exposes the delta time, update type and the physical voice pointer at offset 0xC.
 */
struct AudioFreeVoiceUpdateView {
    char pad0[0x4];
    s32 delta;
    char pad4[0x8 - 0x4 - sizeof(s32)];
    s16 type;
    char pad8[0xC - 0x8 - sizeof(s16)];
    void * pvoice;
};


struct AudioPitchControlUpdate;
typedef struct AudioPitchControlUpdate AudioPitchControlUpdate;

typedef void ( *SharedRecV7)(void *, signed int, void *);

struct AudioAllocatedPhysicalVoiceView;

struct AudioVoiceAllocationUpdate;
/**
 * @behavior Queued update used during voice allocation. Holds the next link, delta time, update type and two data unions of float or int.
 */
struct AudioVoiceAllocationUpdate {
    struct AudioVoiceAllocationUpdate *next;
    s32 delta;
    s16 type;
    union {
        f32 f;
        s32 i;
    } data;
    union {
        f32 f;
        s32 i;
    } moredata;
};

typedef void ( *SharedRecV5)(void *, signed int, void *);

struct SoundPlayerEventStateView;
/**
 * @behavior View of a sound player for event processing. Exposes the event queue at offset 0x14, the frame sample count and the event time.
 */
struct SoundPlayerEventStateView {
    u8 padding000[0x14];
    ALEventQueue events; /* 0x14 */
    u8 padding028[0x14];
    s32 frameSampleCount;
    s32 eventTime;
};


struct AudioIntegerControlUpdate;
/**
 * @behavior Queued control update that carries an integer value. Holds the next link, delta time, update type and the value at offset 0xC.
 */
struct AudioIntegerControlUpdate {
    s32 next;
    char pad0[0x4 - 0x0 - sizeof(s32)];
    s32 delta;
    char pad4[0x8 - 0x4 - sizeof(s32)];
    s16 type;
    char pad8[0xC - 0x8 - sizeof(s16)];
    s32 value;
};

struct Limit;
struct AudioPhysicalVoiceStealView;
/**
 * @behavior View of a physical voice considered for stealing. Exposes the next link, the virtual voice limit pointer and the offset at 0xD4.
 */
struct AudioPhysicalVoiceStealView {
    struct AudioPhysicalVoiceStealView *next;
    char pad4[4];
    struct Limit *vvoice;
    char padC[0xCC];
    s32 offset;
};

typedef void ( *SharedRecV8)(void *, signed int, void *);

struct AudioPitchControlUpdate;
/**
 * @behavior Queued control update that carries a pitch. Holds the next link, delta time, update type and the float pitch at offset 0xC.
 */
struct AudioPitchControlUpdate {
    s32 next;
    char pad0[0x4 - 0x0 - sizeof(s32)];
    s32 delta;
    char pad4[0x8 - 0x4 - sizeof(s32)];
    s16 type;
    char pad8[0xC - 0x8 - sizeof(s16)];
    f32 pitch;
};

struct SoundPlayerEventStateView;
typedef struct SoundPlayerEventStateView SoundPlayerEventStateView;

/**
 * @behavior View of a virtual voice exposing its limit value at offset 0x16.
 */
struct Limit {
    char pad[0x16];
    s16 limit;
};
typedef struct Limit Limit;

#endif
