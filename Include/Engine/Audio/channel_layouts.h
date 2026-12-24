#ifndef ENGINE_AUDIO_CHANNEL_LAYOUTS_H
#define ENGINE_AUDIO_CHANNEL_LAYOUTS_H
#include "types.h"
#include "Common/cartridgereadworker.h"

/**
 * Sound bank state of the sound engine.
 *
 * @behavior Holds the sound bank, the 88 byte sound player, the 16 slot handles, the allocated count and the current
 *    slot. It starts at the font field of the audio context.
 */
typedef struct SoundBankState {
    ALBank *bank; /* first bank of the bank file */
    ALBankFile *resource; /* bank file */
    char pool[88]; /* sound player storage */
    s16 slots[16]; /* sound handle of each slot, -1 when free */
    u16 allocated; /* sounds allocated since start */
    u16 unusedAfterAllocated[2]; /* halves no code reads */
    s16 current; /* slot being started, -1 idle */
} SoundBankState;
/**
 * Playback parameters of a sound voice.
 *
 * @behavior Holds the start frame, levels, FX mix, pan, pitch factor, priority, channel, variant, followed position
 *    and attenuation curve of a new voice.
 */
typedef struct SoundVoiceParameters {
    s32 startFrame; /* context frame of the start */
    s32 delayFrames; /* frames left before a queued sound starts */
    s32 left; /* left level */
    s32 right; /* right level */
    s16 fxMix; /* effect send */
    s32 pitchWord; /* cleared before the pitch motion sets it */
    s16 pan; /* 64 is center */
    u16 unusedAfterPan; /* alignment half no code reads */
    f32 attenuation; /* distance attenuation */
    f32 baseAttenuation; /* attenuation at start */
    f32 pitchFactor; /* starts at 1 */
    s16 priority; /* voice priority, higher survives stealing */
    s16 channel; /* sound group */
    s16 variant; /* sound variant */
    u16 unusedAfterVariant; /* high half no code reads */
    s32 ownerSerial; /* handle of a queued voice, -1 otherwise */
    CVector3 position; /* sound position */
    s32 trackedPosition; /* followed position, 0 for none */
    u8 curve; /* attenuation curve */
} SoundVoiceParameters;
/**
 * One sound voice.
 *
 * @behavior Holds the user data, the slot and serial number of the voice, its playback parameters, the start delay and
 *    the voice state words.
 */
typedef struct SoundVoice {
    s32 soundHandleIndex; /* slot of the context handle table */
    s32 userData; /* play id */
    s32 slot; /* sound handle, 99 for the spare record */
    s32 serial; /* serial of the voice */
    SoundVoiceParameters parameters; /* 0x10 */
    s32 pitchRateOne; /* first pitch motion rate */
    s32 pitchRateTwo; /* second pitch motion rate */
    VoicePitchSweep pitchSweep; /* 0x60 */
    VoiceGainSweep gainSweep; /* 0x74 */
    VoicePanSweep panSweep; /* 0x88 */
    s32 delayFrames; /* 0xA0, frames before the voice starts */
    s32 flags; /* 0xA4, sound flags */
    s32 soundId; /* 0xA8 */
    s32 releasePending; /* 0xAC */
    struct GameAudioContext *context; /* 0xB0 */
    s32 ownerKey; /* 0xB4 */
    f32 volumeAlpha; /* 0xB8 */
    s32 followTrack; /* 0xBC, nonzero stops the voice when the track changes */
    s32 fixed; /* 0xC0, nonzero keeps pan and volume */
    s32 attenuate; /* 0xC4, nonzero applies music volume ducking */
    f32 volumeScale; /* 0xC8 */
} SoundVoice;
/**
 * Envelope block of a voice.
 *
 * @behavior Holds the key, the start and end values, the duration and the delay of the envelope.
 */
typedef struct {
    u16 key; /* packed first level */
    u16 start; /* packed level the sweep starts from */
    u16 end; /* packed level the sweep ends at */
    s16 duration; /* frames of the sweep */
    s16 delay; /* frames before the sweep starts */
    u16 unusedAfterDelay; /* half no code reads */
} VoiceEnvelopeBlock;
typedef struct VoicePanEnvelopeState VoicePanEnvelopeState;
typedef struct SoundPanEnvelopeDescriptor SoundPanEnvelopeDescriptor;
/**
 * Pan envelope state of a voice.
 *
 * @behavior Holds the current pan, the position, the sweeping flag, the pan envelope with its value and step, the
 *    sound id, the audio context and the fixed pan. It covers a whole Voice record.
 */
struct VoicePanEnvelopeState {
    s32 soundHandleIndex; /* slot of the context handle table */
    s32 sound; /* play id */
    s32 primaryKey; /* -1 marks a free record */
    s32 secondaryKey; /* serial of the voice */
    s32 startFrame; /* frame the voice was started in */
    s32 delayFrames; /* frames left before a queued sound starts */
    s32 left; /* left level */
    s32 right; /* right level */
    s16 fxMix; /* effect send before the context offset */
    u16 unusedAfterFxMix; /* alignment half no code reads */
    f32 pitchRatio; /* playback pitch ratio */
    s16 pan; /* 0x28, 64 is center */
    u16 unusedAfterPan; /* alignment half no code reads */
    f32 attenuation; /* distance attenuation */
    f32 baseAttenuation; /* attenuation at start */
    f32 pitchFactor; /* second pitch factor */
    s16 priority; /* voice priority, higher survives stealing */
    s16 channel; /* exclusive key of the sound group */
    s16 variant; /* sound variant */
    u16 unusedAfterVariant; /* high half no code reads */
    s32 ownerSerial; /* handle of a queued voice, -1 otherwise */
    CVector3 position; /* 0x44 */
    s32 trackedPosition; /* followed position, 0 for none */
    s8 curve; /* attenuation curve, 0 to 2 */
    s32 pitchRateOne; /* first pitch motion rate */
    s32 pitchRateTwo; /* second pitch motion rate */
    VoicePitchSweep pitchSweep; /* pitch ramp */
    VoiceGainSweep gainSweep; /* volume ramp */
    s32 sweeping; /* 0x88 */
    VoiceEnvelopeBlock envelope; /* 0x8C */
    f32 envelopeValue; /* 0x98 */
    f32 envelopeStep; /* 0x9C */
    s32 pending; /* frames left before the voice starts */
    s32 flags; /* state and sound flags */
    s32 trackId; /* 0xA8, sound id */
    s32 releasePending; /* nonzero releases the voice */
    struct GameAudioContext *context; /* 0xB0 */
    s32 ownerKey; /* owner key of the sound */
    f32 volumeAlpha; /* volume scale given when the sound started */
    s32 followTrack; /* nonzero stops the voice when the track changes */
    s32 fixedPan; /* 0xC0 */
};
/**
 * Descriptor of a sound that names its pan envelope.
 *
 * @behavior Holds the leading fields of the sound descriptor through the pan envelope index.
 */
struct SoundPanEnvelopeDescriptor {
    s16 group; /* sound description group */
    s16 sample; /* start delay of the sound in frames */
    s8 priority; /* voice priority in percent */
    s8 mode; /* start chance in percent, 100 always */
    u16 flags; /* pan and sound flags */
    s16 volumePresetIndex; /* volume envelope preset, -1 for none */
    s16 pitchPresetIndex; /* pitch ramp preset, -1 for none */
    s16 panEnvelopeIndex; /* 0x0C, -1 for none */
};
#endif
