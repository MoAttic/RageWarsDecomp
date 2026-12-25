#include "Game/soundinfo.h"

/* SOUNDINFO.CPP */

/**
 * Returns the sound index that the descriptor plays.
 *
 * @behavior Reads the group field. Reads the descriptor only; no side effects.
 * @param soundDescriptor SoundDescriptor to read; MUST be non-null.
 * @return The signed 16 bit group value, used by the voice player as the index into the sound bank's first instrument.
 */
short SoundInfo_GetGroup(void *soundDescriptor) {
    return ((SoundDescriptor *)soundDescriptor)->group;
}

/**
 * Returns the descriptor's sample field.
 *
 * @behavior Reads the sample field. Reads the descriptor only; no side effects.
 * @param desc SoundDescriptor to read; MUST be non-null.
 * @return The signed 16 bit sample value.
 */
short SoundInfo_GetSample(void *desc) {
    return ((SoundDescriptor *)desc)->sample;
}

/**
 * Returns the descriptor's playback priority.
 *
 * @behavior Reads the priority field. Reads the descriptor only; no side effects.
 * @param object SoundDescriptor to read; MUST be non-null.
 * @return The priority, a signed byte sign-extended.
 */
int SoundInfo_GetPriority(void *object) {
    return ((SoundDescriptor *)object)->priority;
}

/**
 * Returns the descriptor's play chance in percent.
 *
 * @behavior Reads the mode field. Reads the descriptor only; no side effects.
 * @param note SoundDescriptor to read; MUST be non-null.
 * @return The mode byte sign-extended. The voice player always plays the sound at 100 and otherwise plays it only when a random roll of 0 to 99 is below this value.
 */
int SoundInfo_GetMode(SoundDescriptor *note) {
    return note->mode;
}

/**
 * Returns the descriptor's pitch preset id.
 *
 * @behavior Reads the pitchPresetId field. Reads the descriptor only; no side effects.
 * @param object SoundDescriptor to read; MUST be non-null.
 * @return The signed 16 bit preset id, sign-extended.
 */
int SoundInfo_GetPitchPresetId(char *object) {
    return ((SoundDescriptor *)object)->pitchPresetId;
}

/**
 * Returns the descriptor's preset index.
 *
 * @behavior Reads the preset field. Reads the descriptor only; no side effects.
 * @param soundDescriptor SoundDescriptor to read; MUST be non-null.
 * @return The index of the audio metadata section four entry that seeds the voice pitch angles, or -1 for none.
 */
short SoundInfo_GetPreset(void *soundDescriptor) {
    return ((SoundDescriptor *)soundDescriptor)->preset;
}

/**
 * Returns the pan mode held in the top two bits of the descriptor flags.
 *
 * @behavior Reads the flags halfword and shifts it right by 14 bits. Reads the descriptor only; no side effects.
 * @param soundDescriptor SoundDescriptor to read; MUST be non-null.
 * @return The pan mode, 0 to 3.
 */
unsigned int SoundInfo_GetPan(void *soundDescriptor) {
    return ((SoundDescriptor *)soundDescriptor)->flags >> 14;
}

/**
 * Returns the descriptor's pitch offset.
 *
 * @behavior Reads the pitch field. Reads the descriptor only; no side effects.
 * @param desc SoundDescriptor to read; MUST be non-null.
 * @return The signed byte pitch offset.
 */
signed char SoundInfo_GetPitch(void *desc) {
    return ((SoundDescriptor *)desc)->pitch;
}

/**
 * Returns the descriptor's envelope flag byte.
 *
 * @behavior Reads the envelopeFlag field. Reads the descriptor only; no side effects.
 * @param object SoundDescriptor to read; MUST be non-null.
 * @return The signed envelope flag byte.
 */
signed char SoundInfo_GetEnvelopeFlag(void *object) {
    return ((SoundDescriptor *)object)->envelopeFlag;
}

/**
 * Returns the descriptor's base value for the voice pitch heading.
 *
 * @behavior Reads the yaw field. Reads the descriptor only; no side effects.
 * @param object SoundDescriptor to read; MUST be non-null.
 * @return The signed 16 bit yaw value, sign-extended.
 */
int SoundInfo_GetYaw(void *object) {
    return ((SoundDescriptor *)object)->yaw;
}

/**
 * Returns the descriptor's sound flags without the pan bits.
 *
 * @behavior Reads the flags halfword and masks it to its low 14 bits. Reads the descriptor only; no side effects.
 * @param soundDescriptor SoundDescriptor to read; MUST be non-null.
 * @return The flag bits, 0 to 0x3FFF.
 */
unsigned short SoundInfo_GetFlags(void *soundDescriptor) {
    return ((SoundDescriptor *)soundDescriptor)->flags & 0x3FFF;
}

/**
 * Returns the first bound of the descriptor's random pitch offset.
 *
 * @behavior Reads the x field. Reads the descriptor only; no side effects.
 * @param controller SoundDescriptor to read; MUST be non-null.
 * @return The signed 16 bit x value.
 */
short SoundInfo_GetX(SoundDescriptor *controller) {
    return controller->x;
}

/**
 * Returns the second bound of the descriptor's random pitch offset.
 *
 * @behavior Reads the y field. Reads the descriptor only; no side effects.
 * @param object SoundDescriptor to read; MUST be non-null.
 * @return The signed 16 bit y value, sign-extended.
 */
int SoundInfo_GetY(SoundDescriptor *object) {
    return object->y;
}

/**
 * Returns the descriptor's reserved halfword.
 *
 * @behavior Reads the reservedHalf field. Reads the descriptor only; no side effects.
 * @param soundDescriptor SoundDescriptor to read; MUST be non-null.
 * @return The signed 16 bit value, sign-extended.
 */
int SoundInfo_GetReservedHalf(void *soundDescriptor) {
    return ((SoundDescriptor *)soundDescriptor)->envelopePresetId;
}

#if defined(VERSION_US)
/* Padding up to the next 16-byte object boundary; nothing reads it. */
unsigned int g_soundinfoZeroTail[1] = {
    0x00000000,
};
#endif
