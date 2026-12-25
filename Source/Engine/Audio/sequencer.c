#include "Common/externs.h"
#include "Sequencer/audio_loadmusicsequence.h"
#include "Engine/Audio/Sequencer/track_sequence_and_volume.h"
#include "Engine/Audio/sequencer.h"
#include "Engine/session.h"

/* FADE.CPP */

/**
 * Stores the length of a fade and computes the volume it drops per step.
 *
 * @behavior Writes time to track->fadeDuration and divides track->fadeStartVolume by time * rate.
 * @param track Track that fades.
 * @param time Fade length in seconds, MUST NOT be zero.
 * @param rate Steps per second.
 * @return Volume change per step.
 */
static inline f32 fade_rate(Track *track,f32 time,f32 rate) {track->fadeDuration=time;return (f32)track->fadeStartVolume/(time*rate);}

/**
 * Runs one frame of the music playback state machine.
 *
 * @behavior State 64 loads the requested sequence (16 when it is -1, 256 when it is not found); 128 attaches and starts it and records it in g_musicRequestedTrack; 256 returns to 64 after ten frames, or to 128 on flag 8; 32 waits for fade flag 4, then moves to 64 or 16. State 16 and any other state apply the track volume, ducked during dialog or scaled by the gain override, and on a new request start a fade or go to 64. A stopped player resets the request to 0.
 * @param queue Music track state; playbackState, flags and volumes are updated.
 */
void Audio_UpdateMusicPlayback(Track *queue) {
    f32 sequenceFadeDuration;
    f32 initialVolume;
    f32 targetVolume;
    f32 fadeDuration;
    s32 requestedSequence;
    s32 sectionIndex;
    s32 startupFrames;
    s32 sortedValueResult;
    s32 playbackState;
    s32 i;
    s32 nextPlaybackState;
    ALCMidiHdr *sequenceData;
    GameAudioContext *sequenceContext;
    struct Resource *sequenceInfo;
    GameAudioContext *volumeContext;
    ALCMidiHdr *selectedSequence;
    playbackState = queue->playbackState;
    switch (playbackState) { /* irregular */
    case 32:
        if (queue->playbackFlags & 4) {
            queue->playbackFlags = 0;
            g_musicRequestedTrack = -1;
            if (queue->requestedSequence >= 0) {
                queue->playbackState = 64;
                return;
            }
            queue->playbackState = 16;
            return;
        }
        return;
    case 256:
        if (queue->playbackFlags & 8) {
            queue->playbackState = 128;
            queue->playbackFlags = 0;
            return;
        }
        startupFrames = g_musicStartupFrameCount + 1;
        g_musicStartupFrameCount = startupFrames;
        if (startupFrames >= 10) {
            g_musicRequestedTrack = -1;
            queue->playbackState = 64;
            return;
        }
        break;
    case 64:
        requestedSequence = queue->requestedSequence;
        nextPlaybackState = 16;
        if (requestedSequence != -1) {
            sequenceContext = queue->context;
            sortedValueResult = Defs_FindSortedValue(sequenceContext->sequenceData, sequenceContext->sequenceCount, requestedSequence);
            sectionIndex = sortedValueResult;
            if (sectionIndex != -1) {
                sectionIndex *= 2;
                sequenceData = SetN64_GetPackSection(queue->context->sequenceIndex, sectionIndex | 1);
                sequenceInfo = SetN64_GetPackSection(queue->context->sequenceIndex, sectionIndex);
                queue->baseVolume = (s32) sequenceInfo->baseVolume;
                sequenceFadeDuration = Menu_ExpandFloatHighWord(sequenceInfo->durationHighWord);
                queue->fadeDuration = sequenceFadeDuration;
                if (sequenceFadeDuration <= 0.0f) {
                    queue->fadeDuration = g_musicDefaultFadeAndVolumeScale;
                }
                selectedSequence = sequenceData;
            } else {
                selectedSequence = NULL;
            }
            queue->midiHeader = selectedSequence;
            if (selectedSequence == NULL) {
                queue->playbackState = 256;
                g_musicStartupFrameCount = 0;
                queue->playbackFlags = 0;
                return;
            }
            queue->playbackState = 128;
            queue->sequenceLoaded = 1;
        case 128:
            i = 0;
            alCSeqNew(queue->sequence, queue->midiHeader);
            alCSPSetSeq(queue->sequencePlayer, queue->sequence);
            alCSPSetBank(queue->sequencePlayer, queue->sequenceTable->second);
            do {
                alCSPSetChlFXMix(queue->sequencePlayer, i & 0xFF, 0);
                i += 1;
            } while (i < 20);
            initialVolume = (f32) queue->baseVolume * (queue->context->green * *(&g_musicDefaultFadeAndVolumeScale+1));
            alCSPSetVol(queue->sequencePlayer, (s16) (s32) (initialVolume * g_musicVolumeAndFadeScale));
            queue->currentVolume = initialVolume;
            alCSPPlay(queue->sequencePlayer);
            queue->playbackFlags = 0;
            queue->playbackState = 16;
            g_musicRequestedTrack = queue->requestedSequence;
            return;
        }
        goto storePlaybackState;
    case 16:
    default:
        if ((g_musicRequestedTrack > 0) && (alCSPGetState((void *)queue->sequencePlayer) == 0)) {
            g_musicRequestedTrack = 0;
            queue->requestedSequence = 0;
        } else {
            if (queue->gainOverride != 0) {
                targetVolume = (f32) queue->baseVolume;
                targetVolume *= queue->context->green * *(&g_musicVolumeAndFadeScale+1);
                targetVolume *= queue->overrideGain;
                goto applyTargetVolume;
            }
            volumeContext = queue->context;
            targetVolume = (f32) queue->baseVolume * (volumeContext->green * g_musicPlaybackVolumeScale);
            if (volumeContext->dialogEnabled != 0) {
                targetVolume *= g_musicDuckedVolumeScale;
            }
            if (targetVolume != queue->currentVolume) {
applyTargetVolume:
                alCSPSetVol(queue->sequencePlayer, (s16) (s32) (targetVolume * g_musicTargetVolumeToMidiScale));
                queue->currentVolume = targetVolume;
            }
        }
        if (queue->requestedSequence != g_musicRequestedTrack) {
            if (g_musicRequestedTrack > 0) {
                fadeDuration = queue->fadeDuration;
                queue->playbackFlags = 2;
                queue->playbackState = 32;
                queue->fadeStartVolume = (s32) (queue->currentVolume * g_musicCurrentVolumeToMidiScale);
                if (!(fadeDuration >= g_musicFadeDurationLimits)) {
                    fadeDuration = g_musicFadeDurationLimits;
                }
                queue->fadeStep = fade_rate(queue,fadeDuration,*(&g_musicFadeDurationLimits+1));
                return;
            }
            nextPlaybackState = 64;
            queue->playbackFlags = 0;
storePlaybackState:
            queue->playbackState = nextPlaybackState;
        }
        break;
    }
}

/* AUDIO_UPDATEMUSICFADE.CPP */

/**
 * Creates the compact MIDI sequence player of a music track.
 *
 * @behavior Sets the playback state to 16, the requested sequence to -1 and the flags to 0. Allocates the player and its sequence object from the root heap, creates the player with 20 voices, 192 events and 20 channels, and sets base volume 50, the gain override off and the default fade and gain floats.
 * @param state Music track state to initialize.
 * @param root Audio root that owns the heap.
 * @hazard The heap allocations are not checked.
 */
void Audio_InitializeMusicPlayer(struct AudioStateD844 *state, struct AudioRootD844 *root) {
    ALSeqpConfig params;
    void *player;
    state->track.context = (GameAudioContext *)root;
    state->track.playbackState = 16;
    state->track.requestedSequence = -1;
    state->track.playbackFlags = 0;
    params.maxVoices = 20;
    params.maxEvents = 192;
    params.maxChannels = 20;
    params.heap = state->track.context->frames;
    params.initOsc = 0;
    params.updateOsc = 0;
    params.stopOsc = 0;
    player = alHeapDBAlloc(0, 0, state->track.context->frames, 1, 124);
    state->track.sequencePlayer = (s32)player;
    alCSPNew(player, &params);
    state->track.sequence = alHeapDBAlloc(0, 0, state->track.context->frames, 1, 248);
    state->track.baseVolume = 50;
    state->track.gainOverride = 0;
    state->track.fadeDuration = k_musicPlayerInitialUnitValue_de;
    state->track.fadeStep = k_musicPlayerInitialMiddleValue_de;
    state->track.overrideGain = k_musicPlayerInitialUnitValue_de;
    state->track.targetGain = k_musicPlayerInitialUnitValue_de;
}

/**
 * Steps the music fade out or the override gain once per frame.
 *
 * @behavior With flag 2 set, sends the fade volume to the player, lowers it by fadeStep and at zero stops the player and sets flag 4. Otherwise, with the gain override on, moves overrideGain toward targetGain by g_musicFadeGainStep downward or 1/60 upward, without overshooting.
 * @param queue Music track state (Track).
 */
void Audio_UpdateMusicFade(void *queue) {
    Track *o = queue;
    f32 currentGain;
    f32 targetGain;
    f32 nextGain;
    s32 nextVolume;

    if (o->playbackFlags & 2) {
        alCSPSetVol(o->sequencePlayer, (s16)o->fadeStartVolume);
        nextVolume = (s32) ((f32) o->fadeStartVolume - o->fadeStep);
        o->fadeStartVolume = nextVolume;
        if (nextVolume <= 0) {
            o->fadeStartVolume = 0;
            alCSPStop(o->sequencePlayer);
            o->playbackFlags |= 4;
        }
    } else if (o->gainOverride != 0) {
        currentGain = o->overrideGain;
        targetGain = o->targetGain;
        if (targetGain < currentGain) {
            nextGain = currentGain - g_musicFadeGainStep;
            if (targetGain <= nextGain) {
                goto store;
            }
            goto clamp;
        }
        if (currentGain < targetGain) {
            nextGain = currentGain + (0.01666666753590107f);
            if (nextGain <= targetGain) {
                goto store;
            }
            clamp:
            nextGain = targetGain;
            store:
            o->overrideGain = nextGain;
        }
    }
}



/* AUDIO_LOADMUSICSEQUENCE.CPP */

/**
 * Loads the header and settings of a music sequence into a track.
 *
 * @behavior Looks the index up in the context's sorted sequence list. When found it stores the base volume and fade duration, using g_musicSequenceFallbackDuration when the duration is not positive. It stores the sequence data as midiHeader, or NULL when not found. Playback is not started.
 * @param state Music track state.
 * @param index Music sequence index.
 * @return 1 when midiHeader was set to a non-null pointer, otherwise 0.
 */
s32 Audio_LoadMusicSequence(Track *state, s32 index) {
    s32 selection;

    ALCMidiHdr *result;
    ALCMidiHdr *selected;
    Resource *command;
    f32 duration;
    selection = Defs_FindSortedValue(state->context->sequenceData, state->context->sequenceCount, index);
    if (selection != -1) {
        selection *= 2;
        selected = SetN64_GetPackSection(state->context->sequenceIndex, selection | 1);
        command = SetN64_GetPackSection(state->context->sequenceIndex, selection);
        state->baseVolume = command->baseVolume;
#if defined(VERSION_EU)
        duration = Menu_ExpandFloatHighWord(command->durationHighWord);
#else
        duration = Menu_ExpandFloatHighWord(command->durationHighWord);
#endif
        state->fadeDuration = duration;
        if (duration <= 0.0f) state->fadeDuration = g_musicSequenceFallbackDuration;
        result = selected;
    } else {
        result = NULL;
    }
    state->midiHeader = result;
    return result != NULL;
}

/**
 * Starts the fade out of the current music.
 *
 * @behavior Sets fade flag 2 and playback state 32, converts the current volume to MIDI units (times 32767), raises the fade duration to at least 0.1 seconds, sets the requested sequence to 0 and sets the step that reaches zero over the duration at 60 frames a second.
 * @param musicState Music track state.
 */
void Audio_FadeOutMusic(MusicFadeState *musicState) {
    f32 fadeDuration;

    fadeDuration = musicState->track.fadeDuration;
    musicState->track.playbackFlags = 2;
    musicState->track.playbackState = 32;
    musicState->track.fadeStartVolume = (s32) (musicState->track.currentVolume * 32767.0f);
    if (!(fadeDuration >= 0.1f)) {
        fadeDuration = 0.1f;
    }
    musicState->track.fadeDuration = fadeDuration;
    musicState->track.requestedSequence = 0;
    musicState->track.fadeStep = (f32) ((f32) musicState->track.fadeStartVolume / (fadeDuration * 60.0f));
}

/**
 * Turns on the gain override of a track and aims its gain at silence.
 *
 * @behavior Sets gainOverride to 1 and targetGain to 0; Audio_UpdateMusicFade then ramps overrideGain toward 0.
 * @param track Music track.
 */
void Audio_EnableMusicGainOverride(Track *track) {
    track->gainOverride = 1;
    track->targetGain = 0;
}

/**
 * Turns off the gain override of a track.
 *
 * @behavior Sets targetGain to g_defaultMusicGain and clears gainOverride. overrideGain keeps its current value.
 * @param track Music track.
 */
void Audio_DisableMusicGainOverride(Track *track) {
    track->targetGain = g_defaultMusicGain;
    track->gainOverride = 0;
}

/**
 * Stops the music immediately.
 *
 * @behavior Sets the requested sequence to -1 and stops the sequence player.
 * @param a Address of the music track state.
 */
void Audio_StopMusic(s32 a) {
    ((Track *)a)->requestedSequence = -1;
    alCSPStop(((Track *)a)->sequencePlayer);
}

/* TRACK_SEQUENCE_AND_VOLUME.CPP */

/**
 * Fetches the data of a music sequence and applies its settings to a track.
 *
 * @behavior Looks the index up in the context's sorted sequence list. When found it stores the base volume and fade duration, using g_sequencerFallbackDuration when the duration is not positive. midiHeader is not changed.
 * @param state Music track state.
 * @param index Sequence index.
 * @return The sequence data, or NULL when the index is not listed.
 */
void *Sequencer_SelectTrackSequence(Track *state, s32 index) {
    s32 selection;

    void *result;
    Resource *command;
    f32 duration;
    selection = Defs_FindSortedValue(state->context->sequenceData, state->context->sequenceCount, index);
    if (selection != -1) {
        selection *= 2;
        result = SetN64_GetPackSection(state->context->sequenceIndex, selection | 1);
        command = SetN64_GetPackSection(state->context->sequenceIndex, selection);
        state->baseVolume = command->baseVolume;
#if defined(VERSION_EU)
        duration = Menu_ExpandFloatHighWord(command->durationHighWord);
#else
        duration = Menu_ExpandFloatHighWord(command->durationHighWord);
#endif
        state->fadeDuration = duration;
        if (duration <= 0.0f) state->fadeDuration = g_sequencerFallbackDuration;
        return result;
    }
    return NULL;
}

/**
 * Sets the volume of a track directly.
 *
 * @behavior Sends volume times g_sequencerVolumeScale to the sequence player and stores the unscaled value in currentVolume.
 * @param trackState Music track (Track).
 * @param volume Requested volume in track units.
 */
void Sequencer_SetTrackVolume(void *trackState, f32 volume) {
    Track *track = trackState;
    f32 requestedVolume = volume;
    f32 scaledVolume = requestedVolume * g_sequencerVolumeScale;
    alCSPSetVol(track->sequencePlayer, (s16)(s32) scaledVolume);
    track->currentVolume = requestedVolume;
}

/**
 * Recomputes and applies the effective volume of a track.
 *
 * @behavior With the gain override on, uses base volume, context volume and overrideGain and always applies the result. Otherwise uses base times context volume, scaled by 0.7 while dialog is enabled, and applies it only when it differs from currentVolume. Applying sets the player volume and currentVolume.
 * @param trackState Music track (Track).
 */
void Sequencer_UpdateTrackVolume(void *trackState) {
    Track *o = trackState;
    f32 effectiveVolume;
    GameAudioContext *context;

    if (o->gainOverride != 0) {
        f32 prod = o->context->green;
        prod = prod * g_sequencerOverrideVolumePercentScale;
        effectiveVolume = (f32) (o->baseVolume);
        effectiveVolume = effectiveVolume * prod;
        effectiveVolume = effectiveVolume * o->overrideGain;
        goto do_update;
    }
    context = o->context;
    effectiveVolume = (f32) (o->baseVolume) * (context->green * g_sequencerVolumePercentScale);
    if (context->dialogEnabled != 0) {
        effectiveVolume = effectiveVolume * (0.699999988079071f);
    }
    if (effectiveVolume != o->currentVolume) {
        do_update:
        alCSPSetVol(o->sequencePlayer, (s16) (s32) (effectiveVolume * g_sequencerContextVolumeScale));
        o->currentVolume = effectiveVolume;
    }
}

/**
 * Attaches the track's loaded sequence to its player.
 *
 * @behavior Builds the sequence from midiHeader, sets it and the sound bank on the player, clears the effect mix of 20 channels, then sets the player volume and currentVolume from the base and context volumes. It does not start playback.
 * @param track Music track with a non-null midiHeader.
 */
void Sequencer_AttachTrackSequence(Track *track) {
    s32 i;
    f32 scaled;

    i = 0;
    alCSeqNew(track->sequence, track->midiHeader);
    alCSPSetSeq(track->sequencePlayer, track->sequence);
    alCSPSetBank(track->sequencePlayer,
        track->sequenceTable->second);
    do {
        alCSPSetChlFXMix(track->sequencePlayer, i & 0xFF, 0);
        i++;
    } while (i < 20);

    scaled = (f32)track->baseVolume *
        (track->context->green * (&g_sequencerContextVolumeScale)[1]);
    alCSPSetVol(track->sequencePlayer, (s16)(s32)(scaled * g_sequencerInitialVolumeScale));
    track->currentVolume = scaled;
}





/* SEQUENCER.CPP */







/* AUDIO_DISABLEMUSICGAINOVERRIDE_DATA.CPP */



/* G_AUDIOPITCHRATIOCURVE.CPP */

#if defined(VERSION_DE)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 g_musicRequestedTrack; /* music track waiting to start */
    s32 g_musicStartupFrameCount; /* frames counted before music starts */
    u8 retainedInstructionWords[8]; /* bytes retained from the ROM that no code reads */
} g_sequencerDrDonLabel __attribute__((aligned(4))) = {
    0,
    0,
    { 0x3c, 0x3, 0xa4, 0x60, 0x34, 0x63, 0x0, 0x10 }
};
typedef char g_sequencerDrDonLabelSizeCheck[(sizeof(g_sequencerDrDonLabel) == 16) ? 1 : -1];
#endif

#if defined(VERSION_EU)
char g_sequencerDrDonLabel[16] __attribute__((aligned(4))) = "\000\000\000\000\000\000\000\000DR. DON ";
#endif

#if defined(VERSION_EU_X)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 g_musicRequestedTrack; /* music track waiting to start */
    s32 g_musicStartupFrameCount; /* frames counted before music starts */
    u8 retainedPitchRatioWords[8]; /* bytes retained from the ROM that no code reads */
} g_sequencerDrDonLabel __attribute__((aligned(4))) = {
    0,
    0,
    { 0x3f, 0x8a, 0xb0, 0x6c, 0x3f, 0x8a, 0x8c, 0x29 }
};
typedef char g_sequencerDrDonLabelSizeCheck[(sizeof(g_sequencerDrDonLabel) == 16) ? 1 : -1];
#endif

#if defined(VERSION_US)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 g_musicRequestedTrack; /* music track waiting to start */
    s32 g_musicStartupFrameCount; /* frames counted before music starts */
    u8 retainedEosTagWords[8]; /* bytes retained from the ROM that no code reads */
} g_sequencerDrDonLabel __attribute__((aligned(4))) = {
    0,
    0,
    { 0x65, 0x71, 0x75, 0x4, 0x2e, 0x65, 0x6f, 0x73 }
};
typedef char g_sequencerDrDonLabelSizeCheck[(sizeof(g_sequencerDrDonLabel) == 16) ? 1 : -1];
#endif

#if defined(VERSION_US_REV1)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 g_musicRequestedTrack; /* music track waiting to start */
    s32 g_musicStartupFrameCount; /* frames counted before music starts */
    u8 retainedPitchRatioWords[8]; /* bytes retained from the ROM that no code reads */
} g_sequencerDrDonLabel __attribute__((aligned(4))) = {
    0,
    0,
    { 0x3f, 0x8b, 0x41, 0x41, 0x3f, 0x8b, 0x1d, 0x14 }
};
typedef char g_sequencerDrDonLabelSizeCheck[(sizeof(g_sequencerDrDonLabel) == 16) ? 1 : -1];
#endif

/* Retained data for this translation unit. */

const float g_audio_LoadMusicSequenceConstant[1] = {
    0.1f,
};

const float g_trackCommandFallbackDuration[1] = {
    0.1f,
};

const float g_trackNormalizedVolumeScale[1] = {
    32767.0f,
};

const float g_trackContextVolumePercentScales[2] = {
    0.01f, 0.01f,
};

const float g_trackContextVolumeScale[1] = {
    32767.0f,
};

const float g_trackSequenceVolumeFactors[2] = {
    0.01f, 32767.0f,
};

const float g_audio_UpdateMusicPlaybackConstant[10] = {
    0.1f, 0.01f, 32767.0f, 0.01f, 0.01f, 0.7f,
    32767.0f, 32767.0f, 0.1f, 6.0e+01f,
};

const float g_audio_InitializeMusicPlayerConstant[2] = {
    1.0f, 125.0f,
};

const float g_audio_UpdateMusicFadeConstant[1] = {
    0.016666668f,
};

const float g_audio_DisableMusicGainOverrideConstant[1] = {
    1.0f,
};
