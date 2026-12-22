#ifndef AUDIO_EXTERNS_H
#define AUDIO_EXTERNS_H
#include "types.h"
#include "Common/audio_voice_slots.h"
#include "Common/runtime_declarations.h"
#include "Engine/Audio/RAXPlayer.h"
struct AudioSoundPlayerOwnerView;
struct SlotCC;
/**
 * Releases a sound slot: marks it active and clears its flag, then when its key differs from the owner's key stops the owner's sound for that slot's sample and marks the slot state -1.
 * @param slot Sound slot to release.
 */
static __inline__ void release(struct SlotCC *slot) {
    struct AudioSoundPlayerOwnerView *owner = slot->owner;
    void *sound;

    slot->active = 1;
    slot->flag = 0;
    if (slot->key != owner->key) {
        sound = owner->sound;
        alSndpSetSound(sound, owner->samples[slot->index]);
        if (alSndpGetState(sound) != 0) {
            alSndpStop(sound);
        }
        slot->state = -1;
    }
}
#endif
