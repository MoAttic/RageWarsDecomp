#include "Common/triple.h"

/* sndpallocate.c */
/**
 * Claims the first free sound state of a player for a sound and gives it the default settings.
 * @behavior The state starts stopped at priority 5, unit pitch, centre pan and no effect mix.
 * @param sndp the sound player
 * @param sound the sound to play
 * @return the index of the claimed state, or -1 if every state is in use
 */
ALSndId alSndpAllocate(ALSndPlayer *sndp, ALSound *sound) {
    s32 maxSounds = sndp->maxSounds;
    ALSoundState *states = sndp->sndState;

    if (maxSounds > 0) {
        s16 i = 0;
        s16 priority = AL_DEFAULT_PRIORITY;
        f32 pitch = g_soundPlayerSlotInitialValue;
        u8 pan = AL_PAN_CENTER;
        do {
        s16 index = i;
        ALSoundState *state = (ALSoundState *)(index * sizeof(*states) + (u32)states);
        if (state->sound == 0) {
            state->sound = sound;
            state->priority = priority;
            state->state = AL_STOPPED;
            state->pitch = pitch;
            state->pan = pan;
            state->fxMix = AL_DEFAULT_FXMIX;
            state->vol = ((sound->sampleVolume * 0x7FFF) / 127);
            return index;
        }
        i++;
        } while ((s16)i < sndp->maxSounds);
    }
    return -1;
}

/* ROM-grounded data: src/g_alSndpAllocateConstantWords_Sndplayer.c */
const float g_alSndpAllocateConstantWords[1] = {
    1.0f,
};

#if defined(VERSION_EU_X)
unsigned int k_sndpAllocatePackedHalfwords[3] = {
    0xFFFF0000, 0x06A503E8, 0x06A601F4,
};
#endif

#if defined(VERSION_EU)
extern char g_Playerai_ApplyLinkedProjectileStatusAddressEu[];
void *k_sndpAllocateProjectileStatusCaseAddresses[3] = {
    (void *)(g_Playerai_ApplyLinkedProjectileStatusAddressEu + 2276), (void *)(g_Playerai_ApplyLinkedProjectileStatusAddressEu + 2344), (void *)(g_Playerai_ApplyLinkedProjectileStatusAddressEu + 2276),
};
#endif

#if defined(VERSION_DE)
extern char Seqplayer_ProcessSequenceEvents_Address[];
void *k_sndpAllocateSequenceEventCaseAddresses[3] = {
    (void *)(Seqplayer_ProcessSequenceEvents_Address + 9140), (void *)(Seqplayer_ProcessSequenceEvents_Address + 9252), (void *)(Seqplayer_ProcessSequenceEvents_Address + 9484),
};
#endif

/* SNDPLAYER.CPP */
#if defined(VERSION_US)
char s_SndplayerCCameraPoolText[12] =
    "\015CCameraPool";
#endif
