#ifndef ENGINE_AUDIO_CHANNEL_LAYOUTS_H
#define ENGINE_AUDIO_CHANNEL_LAYOUTS_H
#include "types.h"

/**
 * Sound bank state of the sound engine.
 *
 * @behavior Holds the sound bank, the 88-byte voice pool, the 16 slot numbers, the allocated count and the current slot.
 */
typedef struct SoundBankState {
    ALBank *bank;
    char pad4[4];
    char pool[88];
    s16 slots[16];
    u16 allocated;
    char pad82[4];
    s16 current;
} SoundBankState;
/**
 * Sound engine record.
 *
 * @behavior Holds the sound bank state, the effect and serial counters, the priority table, and the listener and gain fields the voices read.
 */
typedef struct SoundEngine {
    char pad0[0x7C];
    SoundBankState state;
    s32 effect;
    s32 serial;
    char pad10C[0x2B8C - 0x10C];
    s16 priorityTable;
    char pad2B8E[2];
    s32 f2B90;
    char pad2B94[0x2BAC - 0x2B94];
    s32 f2BAC;
    char pad2BB0[0x2BBC - 0x2BB0];
    f32 f2BBC;
} SoundEngine;
/**
 * Playback parameters of a sound voice.
 *
 * @behavior Holds the effect, the reach and its copy, the pitch offset, the pan, the gain, the priority, the note and its variant, and the mode byte.
 */
typedef struct SoundVoiceParameters {
    s32 effect;
    char pad4[4];
    s32 reach;
    s32 reachCopy;
    s16 pitchOffset;
    char pad12[2];
    s32 zero24;
    s16 pan;
    char pad1A[0xA];
    f32 gain;
    s16 priority;
    s16 note;
    s16 variant;
    char pad2E[0x12];
    s32 zero50;
    u8 mode;
} SoundVoiceParameters;
/**
 * One sound voice.
 *
 * @behavior Holds the user data, the slot and serial number of the voice, its playback parameters, the note length and the voice state words.
 */
typedef struct SoundVoice {
    char pad0[4];
    s32 userData;
    s32 slot;
    s32 serial;
    SoundVoiceParameters parameters;
    char pad58[0x48];
    s32 noteLength;
    s32 noteWord;
    s32 f_A8;
    s32 zeroAC;
    char padB0[4];
    s32 f_B4;
    f32 f_B8;
    s32 flagBC;
    s32 f_C0;
    s32 flagC4;
    char padC8[4];
} SoundVoice;
/**
 * Envelope block of a voice.
 *
 * @behavior Holds the key, the start and end values and the duration of the envelope.
 */
typedef struct {
    u16 key;
    u16 start;
    u16 end;
    s16 duration;
    u16 reserved[2];
} VoiceEnvelopeBlock;
typedef struct VoicePanEnvelopeState VoicePanEnvelopeState;
typedef struct SoundPanEnvelopeDescriptor SoundPanEnvelopeDescriptor;
typedef struct VoicePanContextView VoicePanContextView;
/**
 * Pan envelope state of a voice.
 *
 * @behavior Holds the current pan, the position, the sweeping flag, the pan envelope with its value and step, the track id, the pan context and the fixed pan.
 */
struct VoicePanEnvelopeState {
    char pad0[0x28];
    s16 pan;
    char pad28[0x44 - 0x28 - sizeof(s16)];
    char position;
    char pad44[0x88 - 0x44 - sizeof(char)];
    s32 sweeping;
    char pad88[0x8C - 0x88 - sizeof(s32)];
    VoiceEnvelopeBlock envelope;
    char pad8C[0x98 - 0x8C - sizeof(VoiceEnvelopeBlock)];
    f32 envelopeValue;
    char pad98[0x9C - 0x98 - sizeof(f32)];
    f32 envelopeStep;
    char pad9C[0xA8 - 0x9C - sizeof(f32)];
    s32 trackId;
    char padA8[0xB0 - 0xA8 - sizeof(s32)];
    VoicePanContextView *context;
    char padB0[0xC0 - 0xB0 - sizeof(void*)];
    s32 fixedPan;
};
/**
 * Descriptor of a sound that names its pan envelope.
 *
 * @behavior Holds the index of the pan envelope at offset 0xC.
 */
struct SoundPanEnvelopeDescriptor {
    char pad0[0xC];
    s16 panEnvelopeIndex;
};
/**
 * Sound engine fields the pan code reads.
 *
 * @behavior Holds the random pan byte and the address of the listener camera.
 */
struct VoicePanContextView {
    char pad0[0x2B94];
    s8 randomPan;
    char pad2B94[0x2B98 - 0x2B94 - sizeof(s8)];
    s32 listenerCameraAddress;
};
#endif
