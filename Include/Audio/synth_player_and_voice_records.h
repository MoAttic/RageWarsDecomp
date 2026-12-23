#ifndef AUDIO_SYNTH_PLAYER_AND_VOICE_RECORDS_H
#define AUDIO_SYNTH_PLAYER_AND_VOICE_RECORDS_H
#include "Common/small_records.h"
#include "types.h"
#include <Pr/libaudio.h>
#include "Common/audio_callbacks.h"

/**
 * Client of the audio synthesizer in a timed list.
 * @behavior The synthesizer calls the player's handler when its call time arrives, and keeps the samples left until then.
 */
struct ALPlayer_s14 {
    struct ALPlayer_s14 *next;
    void *clientData;
    ALVoiceHandler handler;
    s32 callTime;
    s32 samplesLeft;
};

typedef struct ALPlayer_s14 ALPlayer_s14;

#endif
