#include "Game/soundinfo.h"

/* SOUNDINFO.CPP */

/**
 * Returns the sound group of a descriptor.
 *
 * @behavior Reads the group field.
 * @param soundDescriptor Sound descriptor.
 * @return The group.
 */
short SoundInfo_GetGroup(void *soundDescriptor) {
    return ((SoundDescriptor *)soundDescriptor)->group;
}

/**
 * Returns the sample id of a descriptor.
 *
 * @behavior Reads the sample field.
 * @param desc Sound descriptor.
 * @return The sample id.
 */
short SoundInfo_GetSample(void *desc) {
    return ((SoundDescriptor *)desc)->sample;
}

/**
 * Return the sound's playback priority.
 *
 * @behavior Reads the priority field.
 * @param object Sound descriptor.
 * @return The priority.
 */
int SoundInfo_GetPriority(void *object) {
    return ((SoundDescriptor *)object)->priority;
}

/**
 * Return the sound's playback mode.
 *
 * @behavior Reads the mode field.
 * @param note Sound descriptor.
 * @return The mode.
 */
int SoundInfo_GetMode(SoundDescriptor *note) {
    return note->mode;
}

/**
 * Return the pitch preset id of the sound.
 *
 * @behavior Reads the pitch preset field.
 * @param object Sound descriptor.
 * @return The preset id.
 */
int SoundInfo_GetPitchPresetId(char *object) {
    return ((SoundDescriptor *)object)->pitchPresetId;
}

/**
 * Returns the preset of a descriptor.
 *
 * @behavior Reads the preset field.
 * @param soundDescriptor Sound descriptor.
 * @return The preset.
 */
short SoundInfo_GetPreset(void *soundDescriptor) {
    return ((SoundDescriptor *)soundDescriptor)->preset;
}

/**
 * Return the stereo pan, stored in the top two bits of the flags halfword.
 *
 * @behavior Returns the flag word shifted right by 14 bits.
 * @param soundDescriptor Sound descriptor.
 * @return The pan mode.
 */
unsigned int SoundInfo_GetPan(void *soundDescriptor) {
    return ((SoundDescriptor *)soundDescriptor)->flags >> 14;
}

/**
 * Returns the pitch of a descriptor.
 *
 * @behavior Reads the pitch field.
 * @param desc Sound descriptor.
 * @return The pitch.
 */
signed char SoundInfo_GetPitch(void *desc) {
    return ((SoundDescriptor *)desc)->pitch;
}

/**
 * Return the envelope flag byte of the sound.
 *
 * @behavior Reads the envelope flag field.
 * @param object Sound descriptor.
 * @return The envelope flag.
 */
signed char SoundInfo_GetEnvelopeFlag(void *object) {
    return ((SoundDescriptor *)object)->envelopeFlag;
}

/**
 * Return the sound's yaw.
 *
 * @behavior Reads the yaw field.
 * @param object Sound descriptor.
 * @return The yaw.
 */
int SoundInfo_GetYaw(void *object) {
    return ((SoundDescriptor *)object)->yaw;
}

/**
 * Returns the flags of a descriptor.
 *
 * @behavior Returns the flag word masked to its low 14 bits.
 * @param soundDescriptor Sound descriptor.
 * @return The flags.
 */
unsigned short SoundInfo_GetFlags(void *soundDescriptor) {
    return ((SoundDescriptor *)soundDescriptor)->flags & 0x3FFF;
}

/**
 * Returns the x field of a descriptor.
 *
 * @behavior Reads the x field.
 * @param controller Sound descriptor.
 * @return The x value.
 */
short SoundInfo_GetX(SoundDescriptor *controller) {
    return controller->x;
}

/**
 * Return the sound's Y position.
 *
 * @behavior Reads the y field.
 * @param object Sound descriptor.
 * @return The y value.
 */
int SoundInfo_GetY(SoundDescriptor *object) {
    return object->y;
}

/**
 * Return the reserved halfword of the sound descriptor.
 *
 * @behavior Reads the reserved half word field.
 * @param soundDescriptor Sound descriptor.
 * @return The reserved value.
 */
int SoundInfo_GetReservedHalf(void *soundDescriptor) {
    return ((SoundDescriptor *)soundDescriptor)->reservedHalf;
}

#if defined(VERSION_US)
/* Padding up to the next 16-byte object boundary; nothing reads it. */
unsigned int g_soundinfoZeroTail[1] = {
    0x00000000,
};
#endif
