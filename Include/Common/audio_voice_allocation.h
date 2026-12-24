#ifndef COMMON_AUDIO_VOICE_ALLOCATION_H
#define COMMON_AUDIO_VOICE_ALLOCATION_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Audio/synth_player_and_voice_records.h"
typedef void ( *SharedRecV4)(void *, signed int, void *);

struct AudioVoiceAllocationUpdate;
typedef struct AudioVoiceAllocationUpdate AudioVoiceAllocationUpdate;

struct AudioIntegerControlUpdate;
typedef struct AudioIntegerControlUpdate AudioIntegerControlUpdate;

struct AudioPitchControlUpdate;
typedef struct AudioPitchControlUpdate AudioPitchControlUpdate;

typedef void ( *SharedRecV7)(void *, signed int, void *);

struct AudioVoiceAllocationUpdate;
/**
 * Queued filter update sent when a voice is stolen or freed: volume ramp, stop or free.
 * @behavior The voice filter MUST apply it at its delta time.
 */
struct AudioVoiceAllocationUpdate {
    /** Next queued update. @behavior MUST be null on the last update. */
    struct AudioVoiceAllocationUpdate *next;
    /** Sample time at which the update applies. @behavior The filter MUST NOT apply it earlier. */
    s32 delta;
    /** Filter update type. @behavior MUST select how the data members are read. */
    s16 type;
    union {
        /** Value as a float. @behavior MUST be used by float updates. */
        f32 f;
        /** Value as an integer. @behavior MUST be used by integer updates. */
        s32 i;
    } data; /**< First argument. @behavior A volume update holds the target; a free update holds the physical voice. */
    union {
        /** Value as a float. @behavior MUST be used by float updates. */
        f32 f;
        /** Value as an integer. @behavior MUST be used by integer updates. */
        s32 i;
    } moredata; /**< Second argument. @behavior A volume update MUST hold the ramp length in samples. */
};

typedef void ( *SharedRecV5)(void *, signed int, void *);

struct AudioIntegerControlUpdate;
/**
 * Queued voice update carrying one integer setting.
 * @behavior The filter MUST apply the value at its delta time.
 */
struct AudioIntegerControlUpdate {
    /** Address of the next queued update. @behavior MUST be zero when the update is queued alone. */
    s32 next;
    /** Sample time at which the update applies. @behavior The filter MUST NOT apply it earlier. */
    s32 delta;
    /** Filter update type. @behavior MUST name the change the filter makes. */
    s16 type;
    /** New setting. @behavior MUST be in the range of the update type. */
    s32 value;
};

typedef void ( *SharedRecV8)(void *, signed int, void *);

struct AudioPitchControlUpdate;
/**
 * Queued voice update carrying a pitch ratio.
 * @behavior The filter MUST apply the ratio at its delta time.
 */
struct AudioPitchControlUpdate {
    /** Address of the next queued update. @behavior MUST be zero when the update is queued alone. */
    s32 next;
    /** Sample time at which the update applies. @behavior The filter MUST NOT apply it earlier. */
    s32 delta;
    /** Filter update type. @behavior MUST name the change the filter makes. */
    s16 type;
    /** Playback pitch ratio. @behavior MUST be positive. */
    f32 pitch;
};

#endif
