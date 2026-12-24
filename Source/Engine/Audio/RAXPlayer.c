#include "Common/lldivresult.h"
#include "Engine/Audio/decoder.h"
#include "Texture/sound_updateaudiocontext.h"
#include "Render/rangenode.h"
#include "Common/audio_loaddecodedsamples.h"
#include "Engine/Audio/RAXPlayer.h"
#include "Common/self.h"
#include "Engine/defs.h"
#include "Data/Engine/Audio/audio_tables.h"
#include "Engine/session.h"
#include "Common/audio_context.h"

/* AUDIO.CPP */

/**
 * Advances the dialog player's state machine by one frame, starting the requested song or waiting for the current
 * one to stop.
 *
 * @behavior Under the bank's context lock: state 1 resets the dialog decode stream record, loads the song's header
 *    and sequence, opens the compressed stream at 22050 Hz (its result becomes the default sample's decay time), sets
 *    pitch, volume, pan, priority and effect mix, plays the sound, clears the pending group and enters state 3. State
 *    2 waits for the sound to stop, clears the remaining decode frames and enters state 1 when a group is pending,
 *    else state 0. States 0 and 3 change nothing.
 * @param player Dialog player initialized by Audio_InitializeDialogPlayer.
 */
void Audio_UpdateDialogPlayer(DialogPlaybackPlayer *player) {

    s32 rate;
    char *channel;
    s32 index;
    SongHeader *header;
    void *sequence;

    Sound_AcquireContextLock(player->bank);
    channel = Audio_GetSoundPlayer(player->bank);
    switch (player->state) {
    case 0:
        break;
    case 3:
        Audio_GetDecodeFramesRemaining();
        break;
    case 2:
        alSndpSetSound(channel, player->soundId);
        if (alSndpGetState(channel) == 0) {
            Audio_ClearDecodeFramesRemaining();
            if (player->group >= 0) {
                player->state = 1;
            } else {
                player->state = 0;
            }
        }
        break;
    case 1:
        ((s32 *)&g_dialogDecodeStreamRecord->head)[0] = 0;
        ((u8 *)&g_dialogDecodeStreamRecord->head)[4] = 2;
        ((s32 *)&g_dialogDecodeStreamRecord->head)[2] = 0;
        index = player->song * 2;
        header = SetN64_GetPackSection(player->bank->sequenceIndex, index);
        player->tempoScale = header->tempo * 0.01f;
        player->volume = header->volume;
        sequence = SetN64_GetPackSection(player->bank->sequenceIndex, index | 1);
        ((void **)&g_dialogDecodeStreamRecord->head)[-1] = sequence;
        g_dialogDefaultSample.envelope->decayTime = Audio_InitDecodeStream(sequence, 22050, &rate);
        player->state = 3;
        alSndpSetSound(channel, player->soundId);
        alSndpSetPitch(channel, rate * 4.5351473e-05f);
        alSndpSetVol(channel, (s16)(player->speed * player->tempoScale));
        alSndpSetPan(channel, player->pan);
        alSndpSetPriority(channel, player->soundId, 0x7F);
        alSndpSetFXMix(channel, (u8)(u32)player->volume);
        alSndpPlay(channel);
        player->group = -1;
        break;
    }
    Sound_ReleaseContextLock(player->bank);
}

/* RAXPLAYER.CPP */

/**
 * Picks one entry of a group at random with near-equal weight.
 *
 * @behavior Looks up the group's index range in the bank's sorted group table. A range of one entry is returned
 *    without drawing; a wider one draws Graphu64_NextRandom, advancing the primary random seed, and walks the range
 *    in steps of 100.
 * @param bank Bank that holds the sorted group table and its count.
 * @param group Group key to look up.
 * @return Index of the picked entry, or -1 when the group has no entry.
 * @bug The first walk tests roll <= total, so the first entry wins one draw in (100 * entries) more than its share
 *    and the last one draw fewer.
 */
static inline s32 pick(BankAudioStartDialogGroup *bank, s32 group) {
    s32 first;
    s32 last;
    s32 i;
    s32 total;
    s32 roll;

    total = 0;
    if (Defs_FindSortedGroupRange(bank->table, bank->count, group, &first, &last) == 0) {
        return -1;
    }
    if (first != last) {
        for (i = first; i <= last; i++) {
            total += 100;
        }
        roll = Graphu64_NextRandom() % total;
        total = 0;
        for (i = first; i < last; i++) {
            total += 100;
            if (roll <= total) {
                return i;
            }
        }
        return i;
    }
    return first;
}

/**
 * Stops a dialog that is starting or playing so the update can start the pending one.
 *
 * @behavior Unless the state is 0 or 2, sets state 2 and stops the player's sound.
 * @param player Dialog player to stop.
 */
static inline void restart(DialogGroupPlayer *player) {

    char *channel;

    if (player->state != 2 && player->state != 0) {
        player->state = 2;
        channel = Audio_GetSoundPlayer(player->bank);
        alSndpSetSound(channel, player->soundId);
        alSndpStop(channel);
    }
}

/**
 * Requests a random song of a dialog group on the dialog player.
 *
 * @behavior Picks a song of the group and returns -1, changing nothing, when there is none. Otherwise under the
 *    context lock it stores the group and song, takes the next request number, picks once more and discards the
 *    result (advancing the random seed), sets the speed field to scale times the dialog timing constant and the
 *    volume field to 64, then stops a player in state 1 or 3 for restart or else sets state 1.
 * @param player Dialog player.
 * @param group Dialog group key; only the low 16 bits are used for the lookup.
 * @param scale Volume scale; multiplied by the dialog timing constant into the speed field, which the update uses
 *    for the sound volume.
 * @param pan Not read; the volume field, which the update passes as the pan, is always set to 64.
 * @return The new request number, or -1 when the group has no song.
 */
s32 Audio_StartDialogGroup(DialogGroupPlayer *player, s32 group, f32 scale, int pan) {
    s32 song;
    s32 request;

    song = pick(player->bank, (s16)group);
    if (song == -1) {
        return -1;
    }
    Audio_GetSoundPlayer(player->bank);
    Sound_AcquireContextLock(player->bank);
    player->group = group;
    player->song = song;
    request = ++player->request;
    pick(player->bank, (s16)player->group);
    player->speed = scale * *(&g_dialogPlaybackTimingConstants + 1);
    player->pan = 64;
    if (player->state == 3 || player->state == 1) {
        restart(player);
    } else {
        player->state = 1;
    }
    Sound_ReleaseContextLock(player->bank);
    return request;
}

/**
 * Prepares an idle dialog player and reserves its sound on the sound player.
 *
 * @behavior Stores the resource, sets request and group to -1, state and speed to 0 and volume to 64, and
 *    allocates a sound for g_dialogDefaultSample on the resource's sound player. The song field is not written.
 * @param record Dialog player record to initialize.
 * @param resource Address of the audio context that owns the sound player.
 */
void Audio_InitializeDialogPlayer(struct DialogPlayerState *record, s32 resource) {
    record->resource = resource;
    record->request = -1;
    record->group = -1;
    record->state = 0;
    record->speed = 0;
    record->volume = 64;
    record->soundId = alSndpAllocate(Audio_GetSoundPlayer(record->resource), &g_dialogDefaultSample);
}

/**
 * Stops the dialog player's sound under the audio context lock.
 *
 * @behavior Takes the lock; unless the state is 0 or 2 it sets state 2 and stops the sound; releases the lock. A
 *    pending group is kept, so the update MAY start it again once the sound has stopped.
 * @param dialogPlayer Dialog player.
 */
void Audio_StopDialogPlayer(void *dialogPlayer) {

    DialogGroupPlayer *player = dialogPlayer;
    void *soundPlayer;
    s32 state;

    Sound_AcquireContextLock((s32 *)player->bank);
    state = player->state;
    if (state != 2 && state != 0) {
        player->state = 2;
        soundPlayer = Audio_GetSoundPlayer(player->bank);
        alSndpSetSound(soundPlayer, player->soundId);
        alSndpStop(soundPlayer);
    }
    Sound_ReleaseContextLock((s32 *)player->bank);
}

/**
 * Picks a random entry of a sequence group while trying not to repeat a given one.
 *
 * @behavior Looks up the id's index range in the context's sorted sequence table. A single entry is returned as
 *    is. A wider range draws Graphu64_NextRandom, advancing the primary random seed; when the drawn entry equals a
 *    non-zero avoid it moves to the next entry, or to the previous one from the last.
 * @param dialogPlayer Pointer to a field that holds the audio context with the sequence table.
 * @param id Sequence group key.
 * @param avoid Entry index to avoid; 0 disables the check.
 * @return The chosen entry index, or -1 when the id has no entry.
 * @bug The draw test total >= draw favours the first entry by one draw and disfavours the last. A one-entry group
 *    returns that entry even when it equals avoid.
 */
s32 Audio_ChooseSequenceVariant(void **dialogPlayer, s16 id, s16 avoid) {
    s32 first;
    s32 last;
    s32 total;
    s32 entry;
    s32 draw;
    GameAudioContext *table;
    s32 result;

    total = 0;
    table = *dialogPlayer;
    if (Defs_FindSortedGroupRange((u32 *)table->sequenceData, table->sequenceCount, id, &first, &last) == 0) {
        return -1;
    }
    result = first;
    if (result != last) {
        for (entry = first; entry <= last; entry++) {
            total += 100;
        }
        draw = Graphu64_NextRandom() % total;
        total = 0;
        for (entry = first; entry < last; entry++) {
            total += 100;
            if (total >= draw) {
                break;
            }
        }
        if (avoid != 0 && entry == avoid) {
            if (entry == last) {
                entry--;
            } else {
                entry++;
            }
        }
        result = entry;
    }
    return result;
}

/**
 * Loads the volume scale and effect mix of a dialog song into the player.
 *
 * @behavior Reads the song header from the bank's sequence pack and stores its tempo field times
 *    g_dialogTempoScale in tempoScale and its volume field in volume. The sequence section is also looked up and the
 *    result discarded.
 * @param dialogPlayer Dialog player with the extended playback fields.
 * @param songIndex Song index; its header is pack section songIndex * 2 and its sequence section songIndex * 2 +
 *    1.
 */
void Audio_LoadDialogMetadata(void *dialogPlayer, s32 songIndex) {
    DialogPlaybackPlayer *player = dialogPlayer;
    f64 tempoValue;
    s32 tempo;
    SongHeader *song;

    song = SetN64_GetPackSection(player->bank->sequenceIndex, songIndex * 2);
    tempo = song->tempo;
    tempoValue = (f64) tempo;
    if (tempo < 0) {
        tempoValue += g_dialogUnsignedTimeCorrection;
    }
    player->tempoScale = (f32) tempoValue * g_dialogTempoScale;
    player->volume = (f32) song->volume;
    SetN64_GetPackSection(player->bank->sequenceIndex, (songIndex * 2) | 1);
}

/**
 * Stops the dialog player's sound for a caller that already holds the audio context lock.
 *
 * @behavior Unless the state is 0 or 2 it sets state 2 and stops the sound.
 * @param dialogPlayer Dialog player.
 * @invariant The caller MUST hold the context lock or otherwise exclude the audio thread.
 */
void Audio_StopDialogPlayerUnlocked(void *dialogPlayer) {

    DialogGroupPlayer *player = dialogPlayer;
    void *soundPlayer;
    s32 state;

    state = player->state;
    if (state != 2 && state != 0) {
        player->state = 2;
        soundPlayer = Audio_GetSoundPlayer(player->bank);
        alSndpSetSound(soundPlayer, player->soundId);
        alSndpStop(soundPlayer);
    }
}

const float g_audio_LoadDialogMetadataConstant[3] = {
    3.0e+01f, 0.0f, 0.01f,
};


/* AUDIO_UPDATEDIALOGPLAYER.CPP */

const float g_audio_StartDialogGroupConstant[1] = {
    32767.0f,
};

/* G_AUDIOPITCHRATIOCURVE.CPP */


#if defined(VERSION_EU)
unsigned short k_GAudiopitchratiocurveEncodedHalfwords[12] = {
    0x800C, 0xC700, 0x800C, 0xC710, 0x8011, 0x8060, 0x403F, 0x0000, 0x2054, 0x5520, 0x4D45, 0x204D,
};
#endif




/* CONTROL_RESTOREACTORSNAPSHOT.CPP */

/* NAVIGATION_CONSTANT_STORAGE_RETAINED_WORDS_EU_EU_X_US.CPP */

#if defined(VERSION_US)
extern struct {
    u8 retainedHeadTagWords[12];
} g_navigationConstantStorageRetainedWordsEuEuXUs __attribute__((aligned(4)));
#endif

/* S_BINARIESTEXT.CPP */

