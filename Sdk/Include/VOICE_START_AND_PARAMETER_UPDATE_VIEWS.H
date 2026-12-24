#ifndef VOICE_START_AND_PARAMETER_UPDATE_VIEWS_H
#define VOICE_START_AND_PARAMETER_UPDATE_VIEWS_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/small_records.h"

struct ALParam_s;
typedef struct ALStartParamAlt ALStartParamAlt;

/**
 * Control update for AL_FILTER_START_VOICE_ALT, which starts a voice with its full mix settings.
 * @behavior The envelope mixer MUST apply it delta samples after the frame start.
 */
struct ALStartParamAlt {
    /** Next update in the voice control list. @behavior MUST be null when posted. */
    struct ALParam_s *next;
    /** Sample time of the update. @behavior MUST include the voice offset. */
    s32 delta;
    /** Update kind. @behavior MUST be AL_FILTER_START_VOICE_ALT. */
    s16 type;
    /** Unity pitch flag. @behavior A nonzero value MUST bypass resampling. */
    s16 unity;
    /** Pitch ratio. @behavior MUST be passed to the resampler as raw float bits. */
    f32 pitch;
    /** Target volume. @behavior The mixer MUST square it before use. */
    s16 volume;
    /** Stereo position. @behavior MUST index the equal power table. */
    u8 pan;
    /** Effect send. @behavior MUST index the equal power table. */
    u8 fxMix;
    /** Volume ramp length in samples. @behavior Zero MUST apply the volume at once. */
    s32 samples;
    /** Wave table to play. @behavior MUST be handed to the decoder. */
    void *wave;
};
#endif
