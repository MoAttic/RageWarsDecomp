#ifndef AUDIO_EXTERNS_H
#define AUDIO_EXTERNS_H
#include "types.h"
#include "Common/audio_voice_slots.h"
#include "Common/audio_context.h"
#include "Common/runtime_declarations.h"
#include "Engine/Audio/RAXPlayer.h"
/**
 * Releases a sound slot: marks it active and clears its flag, then when its key differs from the owner's key stops the owner's sound for that slot's sample and marks the slot state -1.
 * @param slot Sound slot to release.
 */
static __inline__ void release(struct Voice *slot) {
    struct GameAudioContext *owner = slot->context;
    void *sound;

    slot->releasePending = 1;
    slot->flag = 0;
    if (slot->key != owner->frame) {
        sound = owner->list;
        alSndpSetSound(sound, owner->handles[slot->soundHandleIndex]);
        if (alSndpGetState(sound) != 0) {
            alSndpStop(sound);
        }
        slot->sound = -1;
    }
}
#endif
