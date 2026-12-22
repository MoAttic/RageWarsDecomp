#include "types.h"
#include "Engine/engine_address_symbols.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The earlier audio tables contain instruction labels inside the SDK event handlers. */

const struct {
    u32 recordWord;
    char tag[4];
    char sourcePath[16];
    u32 padding;
} g_earlyReverbLiterals = {
    0x1D41,
    "EX",
    "audio/reverb.c",
    0,
};


/* The compact player dispatches 24 events followed by 20 sequence messages.
 * Its MIDI and note off events share a target. */
const struct {
    const u32 *events[24];
    const u32 *messages[20];
} g_earlyCompactDispatch = {
    {
        g_earlyCompactReference, g_earlyCompactSequence,
        g_earlyCompactMidi, g_earlyCompactSequence,
        g_earlyCompactSequence, g_earlyCompactNoteEnd,
        g_earlyCompactEnvelope, g_earlyCompactMeta,
        g_earlyCompactIgnore, g_earlyCompactApi,
        g_earlyCompactVolume, g_earlyCompactIgnore,
        g_earlyCompactPriority, g_earlyCompactSequenceData,
        g_earlyCompactBank, g_earlyCompactPlay,
        g_earlyCompactStop, g_earlyCompactStopping,
        g_earlyCompactIgnore, g_earlyCompactIgnore,
        g_earlyCompactIgnore, g_earlyCompactMidi,
        g_earlyCompactTremolo, g_earlyCompactVibrato,
    },
    {
        g_earlyCompactMessageMidi, g_earlyCompactMessageIgnore,
        g_earlyCompactMessageMeta, g_earlyCompactMessageStop,
        g_earlyCompactMessageIgnore, g_earlyCompactMessageIgnore,
        g_earlyCompactMessageIgnore, g_earlyCompactMessageIgnore,
        g_earlyCompactMessageIgnore, g_earlyCompactMessageIgnore,
        g_earlyCompactMessageIgnore, g_earlyCompactMessageIgnore,
        g_earlyCompactMessageIgnore, g_earlyCompactMessageIgnore,
        g_earlyCompactMessageIgnore, g_earlyCompactMessageIgnore,
        g_earlyCompactMessageIgnore, g_earlyCompactMessageExtended,
        g_earlyCompactMessageExtended, g_earlyCompactMessageExtended,
    },
};

const u32 *const g_earlySequenceDispatch[24] = {
    g_earlySequenceReference, g_earlySequenceSequence,
    g_earlySequenceMidi, g_earlySequenceSequence,
    g_earlySequenceSequence, g_earlySequenceNoteEnd,
    g_earlySequenceEnvelope, g_earlySequenceMeta,
    g_earlySequenceIgnore, g_earlySequenceApi,
    g_earlySequenceVolume, g_earlySequenceLoop,
    g_earlySequencePriority, g_earlySequenceSequenceData,
    g_earlySequenceBank, g_earlySequencePlay,
    g_earlySequenceStop, g_earlySequenceStopping,
    g_earlySequenceIgnore, g_earlySequenceIgnore,
    g_earlySequenceIgnore, g_earlySequenceIgnore,
    g_earlySequenceTremolo, g_earlySequenceVibrato,
};

const u32 *const g_earlySoundDispatch[9] = {
    g_earlySoundPlay, g_earlySoundStop,
    g_earlySoundPan, g_earlySoundVolume,
    g_earlySoundPitch, g_earlySoundApi,
    g_earlySoundDecay, g_earlySoundEnd,
    g_earlySoundEffects,
};

const u32 *const g_earlyReverbDispatch[8] = {
    g_earlyReverbInput, g_earlyReverbOutput,
    g_earlyReverbFeedback, g_earlyReverbFeedforward,
    g_earlyReverbGain, g_earlyReverbRate,
    g_earlyReverbDepth, g_earlyReverbCutoff,
};
#endif
