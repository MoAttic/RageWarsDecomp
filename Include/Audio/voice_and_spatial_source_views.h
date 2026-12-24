#ifndef AUDIO_VOICE_AND_SPATIAL_SOURCE_VIEWS_H
#define AUDIO_VOICE_AND_SPATIAL_SOURCE_VIEWS_H
#include "types.h"
#include "Common/audio_voice_slots.h"
#include "Common/audio_context.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
typedef struct VoiceChannelUpdateVoicePan VoiceChannelUpdateVoicePan;
typedef struct ViewChannelUpdateVoicePitch ViewChannelUpdateVoicePitch;
typedef struct Emitter Emitter;
typedef struct ViewChannelUpdateVoicePlayback ViewChannelUpdateVoicePlayback;
struct Triple;
/**
 * Envelope of a sound.
 *
 * @behavior A sound's volume moves from its initial to its target value over the given frames.
 */
typedef struct SoundEnvelope {
    u16 flags; /* first packed level */
    u16 initial; /* packed level the ramp starts from */
    u16 target; /* packed level the ramp ends at */
    s16 frames; /* frames of the ramp */
    u32 unusedAfterFrames; /* word no code reads */
} __attribute__((packed)) SoundEnvelope;
/**
 * Channel fields the voice playback update reads.
 *
 * @behavior The update reads the slot, handle, frame, finished level, pan, attenuation, position and distance mode of
 *    the voice through this layout, which covers a whole Voice record.
 */
struct ViewChannelUpdateVoicePlayback {
    s32 slot; /* slot of the context handle table */
    s32 handle; /* play id, -1 once stopped */
    s32 primaryKey; /* -1 marks a free record */
    s32 secondaryKey; /* serial of the voice */
    s32 frame; /* frame the voice was started in */
    s32 delayFrames; /* frames left before a queued sound starts */
    s32 finished; /* left level, zero once a ramp ends silent */
    s32 right; /* right level */
    s16 fxMix; /* effect send */
    u16 unusedAfterFxMix; /* alignment half no code reads */
    f32 pitchRatio; /* playback pitch ratio */
    s16 pan; /* 0x28, 64 is center */
    f32 attenuation; /* 0x2C */
    f32 baseAttenuation; /* attenuation at start */
    f32 pitchFactor; /* second pitch factor */
    s16 voicePriority; /* voice priority */
    s16 channel; /* exclusive key of the sound group */
    s16 variant; /* sound variant */
    u16 unusedAfterVariant; /* high half no code reads */
    s32 ownerSerial; /* handle of a queued voice, -1 otherwise */
    Triple position; /* world position of the sound */
    struct Triple *tracked; /* followed position, 0 for none */
    s8 distanceMode; /* 0x54 */
    s32 pitchRateOne; /* first pitch motion rate */
    s32 pitchRateTwo; /* second pitch motion rate */
    VoicePitchSweep pitchSweep; /* 0x60 */
    u16 volumeInitial; /* 0x74 */
    u16 unusedAfterVolumeInitial; /* half no code reads */
    u16 volumeTarget; /* 0x78 */
    u16 unusedAfterVolumeTarget; /* half no code reads */
    s16 volumeDelay; /* 0x7C */
    f32 volume; /* 0x80 */
    f32 volumeStep; /* 0x84 */
    s32 sweeping; /* 0x88 */
    SoundEnvelope envelope; /* 0x8C */
    f32 value; /* 0x98 */
    f32 step; /* 0x9C */
    s32 hold; /* frames left before the voice starts */
    s32 flags; /* state and sound flags */
    s32 trackId; /* sound id */
    s32 done; /* nonzero releases the voice */
    struct GameAudioContext *context; /* owning audio context */
    s32 clearedAfterContext; /* owner key */
    f32 volumeAlpha; /* volume scale given when the sound started */
    s32 followTrack; /* nonzero stops the voice when the track changes */
    s32 fixed; /* 0xC0 */
    s32 attenuate; /* 0xC4 */
    f32 volumeScale; /* 0xC8 */
};
/**
 * Sound emitter fields.
 *
 * @behavior Spatial sound reads the emitter's level, position, distance, last distance, id, scene and reset flag
 *    through this layout, which covers a whole Voice record.
 */
struct Emitter {
    s32 slot; /* slot of the context handle table */
    s32 handle; /* play id */
    s32 primaryKey; /* -1 marks a free record */
    s32 secondaryKey; /* serial of the voice */
    s32 frame; /* frame the voice was started in */
    s32 delayFrames; /* frames left before a queued sound starts */
    s32 left; /* left level */
    s32 right; /* right level */
    s16 fxMix; /* effect send before the context offset */
    u16 unusedAfterFxMix; /* alignment half no code reads */
    f32 pitchRatio; /* playback pitch ratio */
    s16 pan; /* 0 left, 64 center, 127 right */
    u16 unusedAfterPan; /* alignment half no code reads */
    f32 attenuation; /* distance attenuation */
    f32 baseAttenuation; /* attenuation at start */
    f32 level; /* 0x34, distance pitch factor */
    s16 priority; /* voice priority, higher survives stealing */
    s16 channel; /* exclusive key of the sound group */
    s16 variant; /* sound variant */
    u16 unusedAfterVariant; /* high half no code reads */
    s32 ownerSerial; /* handle of a queued voice, -1 otherwise */
    f32 x; /* 0x44, sound position */
    f32 y; /* sound position, y */
    f32 z; /* sound position, z */
    s32 tracked; /* address of a followed position, 0 for none */
    s8 distanceMode; /* attenuation curve, 0 to 2 */
    f32 distance; /* 0x58, squared listener distance */
    f32 lastDistance; /* squared listener distance of the previous update */
    VoicePitchSweep pitchSweep; /* pitch ramp */
    VoiceGainSweep gainSweep; /* volume ramp */
    VoicePanSweep panSweep; /* pan ramp */
    s32 pending; /* frames left before the voice starts */
    s32 flags; /* state and sound flags */
    s32 id; /* 0xA8, sound id */
    s32 releasePending; /* nonzero releases the voice */
    void *scene; /* audio context */
    s32 ownerKey; /* owner key of the sound */
    f32 volumeAlpha; /* volume scale given when the sound started */
    s32 followTrack; /* nonzero stops the voice when the track changes */
    s32 reset; /* 0xC0, nonzero restores the initial factor */
};
/**
 * Channel fields the voice pitch update reads.
 *
 * @behavior The pitch update reads the slot, motion, angles, pitch, pitch step, flags, context and scale of the voice
 *    through this layout.
 */
struct ViewChannelUpdateVoicePitch {
    s32 slot; /* slot of the context handle table */
    s32 handle; /* play id */
    s32 primaryKey; /* -1 marks a free record */
    s32 secondaryKey; /* serial of the voice */
    VoicePitchMotion motion; /* 0x10, pitch ratio and factor */
    VoicePitchAngles angles; /* 0x60, pitch ramp presets */
    f32 pitch; /* current ramp pitch */
    f32 pitchStep; /* change per frame */
    VoiceGainSweep gainSweep; /* 0x74, volume ramp */
    VoicePanSweep panSweep; /* 0x88, pan ramp */
    s32 pending; /* frames left before the voice starts */
    s32 flags; /* 0xA4 */
    s32 soundId; /* sound id */
    s32 releasePending; /* nonzero releases the voice */
    struct VoicePitchChannelContext *context; /* 0xB0 */
    s32 ownerKey; /* owner key of the sound */
    f32 scale; /* 0xB8 */
};
/**
 * Channel fields the voice pan update reads.
 *
 * @behavior The pan update reads the index, volume parameters, position, target, delay, value, step, flags and owner
 *    of the voice through this layout.
 */
struct VoiceChannelUpdateVoicePan {
    s32 index; /* slot of the context handle table */
    s32 handle; /* play id */
    s32 primaryKey; /* -1 marks a free record */
    s32 secondaryKey; /* serial of the voice */
    VoiceVolumeParameters params; /* 0x10, holds the pan */
    char position[68]; /* 0x44, sound position and the fields up to the sweep */
    s32 sweeping; /* 0x88 */
    u16 panKey; /* packed first pan of the envelope */
    u16 panStart; /* packed pan the sweep starts from */
    u16 target; /* 0x90, packed end pan */
    u16 frames; /* frames of the sweep */
    s16 delay; /* 0x94 */
    f32 value; /* 0x98 */
    f32 step; /* change per frame */
    s32 pending; /* frames left before the voice starts */
    s32 flags; /* 0xA4 */
    s32 soundId; /* sound id */
    s32 releasePending; /* nonzero releases the voice */
    struct GameAudioContext *owner; /* 0xB0 */
    s32 ownerKey; /* owner key of the sound */
    f32 volumeAlpha; /* volume scale given when the sound started */
    s32 followTrack; /* nonzero stops the voice when the track changes */
    s32 fixed; /* 0xC0 */
};
#endif
