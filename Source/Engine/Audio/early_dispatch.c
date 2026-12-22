#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The earlier audio tables contain instruction labels inside the SDK event handlers. */

const struct {
    u32 recordWord;
    f32 precedingValue;
    char sourcePath[16];
    u32 padding;
} g_earlyReverbLiterals = {
    0x1D41,
    3456.0f,
    "audio/reverb.c",
    0,
};

extern const u32 g_earlyCompactReference[];
extern const u32 g_earlyCompactSequence[];
extern const u32 g_earlyCompactMidi[];
extern const u32 g_earlyCompactNoteEnd[];
extern const u32 g_earlyCompactEnvelope[];
extern const u32 g_earlyCompactMeta[];
extern const u32 g_earlyCompactIgnore[];
extern const u32 g_earlyCompactApi[];
extern const u32 g_earlyCompactVolume[];
extern const u32 g_earlyCompactPriority[];
extern const u32 g_earlyCompactSequenceData[];
extern const u32 g_earlyCompactBank[];
extern const u32 g_earlyCompactPlay[];
extern const u32 g_earlyCompactStop[];
extern const u32 g_earlyCompactStopping[];
extern const u32 g_earlyCompactTremolo[];
extern const u32 g_earlyCompactVibrato[];
extern const u32 g_earlyCompactMessageMidi[];
extern const u32 g_earlyCompactMessageIgnore[];
extern const u32 g_earlyCompactMessageMeta[];
extern const u32 g_earlyCompactMessageStop[];
extern const u32 g_earlyCompactMessageExtended[];
extern const u32 g_earlySequenceReference[];
extern const u32 g_earlySequenceSequence[];
extern const u32 g_earlySequenceMidi[];
extern const u32 g_earlySequenceNoteEnd[];
extern const u32 g_earlySequenceEnvelope[];
extern const u32 g_earlySequenceMeta[];
extern const u32 g_earlySequenceIgnore[];
extern const u32 g_earlySequenceApi[];
extern const u32 g_earlySequenceVolume[];
extern const u32 g_earlySequenceLoop[];
extern const u32 g_earlySequencePriority[];
extern const u32 g_earlySequenceSequenceData[];
extern const u32 g_earlySequenceBank[];
extern const u32 g_earlySequencePlay[];
extern const u32 g_earlySequenceStop[];
extern const u32 g_earlySequenceStopping[];
extern const u32 g_earlySequenceTremolo[];
extern const u32 g_earlySequenceVibrato[];
extern const u32 g_earlySoundPlay[];
extern const u32 g_earlySoundStop[];
extern const u32 g_earlySoundPan[];
extern const u32 g_earlySoundVolume[];
extern const u32 g_earlySoundPitch[];
extern const u32 g_earlySoundApi[];
extern const u32 g_earlySoundDecay[];
extern const u32 g_earlySoundEnd[];
extern const u32 g_earlySoundEffects[];
extern const u32 g_earlyReverbInput[];
extern const u32 g_earlyReverbOutput[];
extern const u32 g_earlyReverbFeedback[];
extern const u32 g_earlyReverbFeedforward[];
extern const u32 g_earlyReverbGain[];
extern const u32 g_earlyReverbRate[];
extern const u32 g_earlyReverbDepth[];
extern const u32 g_earlyReverbCutoff[];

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
