#include "Engine/session.h"
#include "Engine/Audio/channel_layouts.h"
#include "Engine/Audio/channel.h"
#include "LIBC.H"
#include "Texture/cartridge_dma_and_audio_timing_views.h"
#include "Engine/defs.h"
#include "Common/self.h"
#include "Audio/audio_updatemusicfade.h"
#include "Channel/channel_startnotevoice.h"
#include "Engine/Audio/RAXPlayer.h"
#include "Engine/Cache/loader.h"
#include "Gsky/sky_postscaledscreenmessage.h"
#include "Sound/sound.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Texture/sound_updateaudiocontext.h"
#include "Engine/Audio/RAXPlayer.h"
#include "Fade/fade.h"
#include "Render/setn64_updatefadetransition.h"
#include "Engine/Audio/audioworld.h"
#include "Engine/Audio/sequencer.h"
#include "Sequencer/audio_loadmusicsequence.h"
#include "Voice/voice.h"
#include "Common/soundinfo.h"
#include "Common/externs.h"
#include "Engine/lists.h"

/* SOUND.CPP */

/**
 * Waits for the frame's sample reads and frees old sample windows.
 *
 * @behavior Receives one completion per pending DMA read, moves every used window last touched more than one frame ago to the free list, clears the pending count and advances the audio frame index.
 * @note AUDIOMGR passes its frame task; the function takes and reads no argument.
 */
void Sound_RetireCompletedSampleWindows(void) {
    u32 i;
    s32 value;
    Window *node;
    Window *next;

    value = 0;
    for (i = 0; i < g_audioDmaPendingReadCount; i++) {
        osRecvMesg(&g_audioDmaCompletionQueue, &value, 1);
    }

    node = g_audioDmaUsedWindowHead[0];
    if (node != 0) {
        do {
            next = node->next;
            if (node->frame + 1 < g_audioTaskFrameIndex) {
                if (g_audioDmaUsedWindowHead[0] == node) {
                    g_audioDmaUsedWindowHead[0] = next;
                }
                alUnlink((ListLink *)node);
                if (g_audioDmaUsedWindowHead[1] != 0) {
                    alLink(node, (void **)g_audioDmaUsedWindowHead[1]);
                } else {
                    g_audioDmaUsedWindowHead[1] = node;
                    node->next = 0;
                    node->prev = 0;
                }
            }
            node = next;
        } while (node != 0);
    }

    g_audioDmaPendingReadCount = 0;
    g_audioTaskFrameIndex++;
}

/**
 * Returns the physical address of a RAM copy of an audio block.
 *
 * @behavior Finds the cache entry keyed by the block address, or takes the last idle one, or allocates a 144-byte one from the audio heap. Copies the block on a miss or a size change and sets the entry countdown to 3. Only the size-change copy is written back from the data cache.
 * @param block Source block, also the cache key.
 * @param size Block size in bytes; MUST NOT exceed 128.
 * @return Physical address of the copy.
 * @hazard The entry holds 128 data bytes and size is not checked; a miss leaves the copy without a data cache writeback.
 */
u32 Sound_GetCachedAudioBlockAddress(void *block, s32 size) {
    CacheEntry *entry;
    CacheEntry *reusableEntry;

    reusableEntry = 0;
    for (entry = g_audioCacheCountdownHead; entry != 0; entry = entry->next) {
        if (entry->key == block) {
            entry->state = 3;
            if (entry->size != size) {
                entry->size = size;
                Libc_CopyBytes(entry->data, block, size);
                osWritebackDCache(entry->data, size);
            }
            return osVirtualToPhysical(entry->data);
        }
        if (entry->state == 0) {
            reusableEntry = entry;
        }
    }
    if (reusableEntry == 0) {
        reusableEntry = (CacheEntry *)alHeapDBAlloc(0, 0, g_audioHeap, 1, 144);
        reusableEntry->next = g_audioCacheCountdownHead;
        g_audioCacheCountdownHead = reusableEntry;
        g_audioCacheEntryAllocCount++;
    }
    reusableEntry->key = block;
    reusableEntry->state = 3;
    reusableEntry->size = size;
    Libc_CopyBytes(reusableEntry->data, block, size);
    return osVirtualToPhysical(reusableEntry->data);
}

/**
 * Returns the physical address of sample data in a 768-byte DMA window.
 *
 * @behavior Adds the sample ROM base to the offset. A used window covering the range is stamped with the frame and reused. Otherwise the first free window is linked in address order, a 768-byte cartridge read from the even address is queued and the pending count rises.
 * @param offset Offset in the sample ROM data.
 * @param length Bytes needed.
 * @return Physical address of the data; a new window's read may still be pending.
 * @hazard The free window list is not checked for empty.
 */
u32 Sound_GetSampleDmaWindowAddress(s32 offset, s32 length) {
    Window *window;
    Window *after;
    Window **pool;
    u32 address;
    s32 end;
    s32 top;
    s32 odd;
    s32 word;

    after = 0;
    address = offset + g_audioSampleRomBase;
    end = address + length;
    for (window = g_audioDmaState.firstUsed; window != 0; window = window->next) {
        top = window->base + 0x300;
        word = window->base;
        if (address < word) {
            break;
        }
        after = window;
        if (top >= end) {
            window->frame = g_audioTaskFrameIndex;
            return osVirtualToPhysical(window->buffer + address - window->base);
        }
    }
    pool = &g_audioDmaState.firstFree;
    window = *pool;
    *pool = window->next;
    alUnlink((ListLink *)window);
    if (after != 0) {
        alLink(window, after);
    } else if (pool[-1] != 0) {
        after = pool[-1];
        pool[-1] = window;
        window->next = after;
        window->prev = 0;
        after->prev = window;
    } else {
        pool[-1] = window;
        window->next = 0;
        window->prev = 0;
    }
    odd = address & 1;
    address -= odd;
    window->base = address;
    window->frame = g_audioTaskFrameIndex;
    word = window->buffer;
    g_audioDmaPendingReadCount++;
    Cartridge_SubmitReadChunks(&g_cartridgeReadWorker, address, 768, word, &g_audioDmaCompletionQueue, 0, 1);
    return osVirtualToPhysical(word) + odd;
}

/**
 * Header of the loaded sound bank region.
 *
 * @behavior Gives the sequence table address and the bank file pointer.
 */
typedef struct AudioBankHeader {
    /** First word of the region. @behavior Its content is unknown; no code reads or writes it. */
    s32 pad0;
    /** Address of the sequence table. @behavior Sound_InitializeContext MUST hand it to the music track. */
    s32 table;
    /** Third word of the region. @behavior Its content is unknown; no code reads or writes it. */
    s32 pad8;
    /** Relocated bank file. @behavior The context font MUST be its first bank. */
    ALBankFile *bankFile;
} AudioBankHeader;

void *Vhandler_AllocateVirtualRegion(s32 byteCount, s32 arg1_unused, s32 allocationMode);

/**
 * Enters a queue lock.
 *
 * @behavior Raises the lock count with interrupts masked and, unless it became 1, blocks on the lock queue.
 * @param lock Lock to enter.
 */
static inline void LockEnter(MenuRules *lock) {
    u32 mask = __osDisableInt();
    if (++lock->locked != 1) {
        __osRestoreInt(mask);
        osRecvMesg(lock, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
}

/**
 * Leaves a queue lock.
 *
 * @behavior Lowers the lock count with interrupts masked and, unless it reached 0, posts to the lock queue.
 * @param lock Lock to leave.
 */
static inline void LockLeave(MenuRules *lock) {
    u32 mask = __osDisableInt();
    if (--lock->locked != 0) {
        __osRestoreInt(mask);
        osSendMesg(lock, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
}

/**
 * Initializes the audio context, the audio library and its worker.
 *
 * @behavior Creates and takes the context lock, sets up the audio heap and a 37-voice synthesizer, loads the bank and sound tables, sorts instrument 0 sounds by address, creates the players and pools, clears the handles, seeds volumes and pan mode from g_gameSettings and sets g_audioContextInitialized.
 * @param ctx Audio context to initialize.
 */
void Sound_InitializeContext(GameAudioContext *ctx) {
    ALSynConfig config;
    AudioInitializeTiming timing;
    AudioBankHeader *loaded;
    ALInstrument *instrument;
    ALSound *swap;
    s32 size;
    s32 j, i;
    s32 n;

    Mutex_InitializeQueueLock(&ctx->lock);
    LockEnter(&ctx->lock);
    ctx->soundState = 0;
    alHeapInit(ctx->frames, g_audioContextHeapBuffer, g_audioContextHeapBytes);
    config.maxVVoices = 37;
    config.maxPVoices = 37;
    config.maxUpdates = 256;
    config.fxType = 6;
    config.params = &g_audioFxConfigParams;
    timing.frequency = 22050;
    timing.frameTime = 1;
    config.dmaproc = 0;
    config.heap = ctx->frames;
    timing.samples = 2048;
    Audiomgr_InitializeAudioWorker(&config, g_audioWorkerThreadPriority, &timing);
    g_audioSampleRomBase = Defs_ReadResourceWord(8);
    size = Defs_ReadResourceWord(4) - Defs_ReadResourceWord(0);
    loaded = Vhandler_AllocateVirtualRegion(size, 0, Defs_ReadResourceWord(0));
    ((Track *)ctx->musicTrack)->sequenceTable = (struct IntPair *)loaded->table;
    ctx->resource = loaded->bankFile;
    ctx->font = ctx->resource->bankArray[0];
    Sound_LoadSoundAndSequenceTables(ctx);
    Audio_InitializeMusicPlayer((struct AudioStateD844 *)ctx->musicTrack, (struct AudioRootD844 *)ctx);
    instrument = ctx->font->instArray[0];
    for (i = 0; i < instrument->soundCount; i++) {
        for (j = i + 1; j < instrument->soundCount; j++) {
            if ((u32)instrument->soundArray[j] < (u32)instrument->soundArray[i]) {
                swap = instrument->soundArray[i];
                instrument->soundArray[i] = instrument->soundArray[j];
                instrument->soundArray[j] = swap;
            }
        }
    }
    ctx->maximumSoundCount = 17;
    ctx->eventCount = 192;
    ctx->soundHeap = ctx->frames;
    alSndpNew(ctx->list, &ctx->maximumSoundCount);
    {
        s16 noHandle = -1;

        for (n = 15; n >= 0; n--) {
            ctx->handles[n] = noHandle;
        }
    }
    ctx->selectedHandle = -1;
    ctx->selectedSound = -1;
    ctx->soundCounter = 0;
    ctx->frame = 0;
    ctx->selectedEntry = 0;
    ctx->randomPan = 64;
    ctx->listenerCamera = 0;
    ctx->dialogEnabled = 0;
    ctx->effectMixOffset = 0;
    AudioWorld_InitializePendingSoundPool(&ctx->pendingSounds, ctx);
    Audio_InitializeVoicePool((s32 *)&ctx->pool, (s32)ctx);
    ctx->red = g_gameSettings.volume[1] * g_soundContextVolumePercentScale;
    ctx->green = g_gameSettings.volume[0] * g_soundContextVolumePercentScale;
    ctx->blue = g_gameSettings.volume[2] * g_soundContextVolumePercentScale;
    ctx->voiceMixValue = 0;
    ctx->spatialPanMode = g_gameSettings.stereo;
    ctx->spatialAudioEnabled = 1;
    ctx->alpha = g_soundContextInitialPlaybackScale;
    Audio_InitializeDialogPlayer(ctx->dialog, ctx);
    g_audioContextInitialized = 1;
    LockLeave(&ctx->lock);
}

/**
 * Loads the sound and sequence pack and records its tables in the context.
 *
 * @behavior Allocates the pack from the ROM resource range and stores the pointers and counts of the instrument, weight, metadata and sequence tables.
 * @param ctx Audio context to fill.
 */
void Sound_LoadSoundAndSequenceTables(GameAudioContext *ctx) {
    s32 total;
    s32 *index;
    s32 *rest;
    s32 *tables;
    s32 *names;
    s32 *refs;
    s32 *sounds;
    s32 *seq;
    s32 *group;
    void *section;

    total = Defs_ReadResourceWord(20) - Defs_ReadResourceWord(16);
    ctx->soundData = Vhandler_AllocateVirtualRegion(total, 0, Defs_ReadResourceWord(16));
    section = SetN64_GetPackSection(ctx->soundData, 0);
    SetN64_GetPackSection(ctx->soundData, 1);
    tables = SetN64_GetPackSection(section, 0);
    names = SetN64_GetPackSection(section, 1);
    index = SetN64_GetPackSection(section, 2);
    ctx->instrumentIndex = index;
    ctx->instrumentCount = *index;
    ctx->instrumentData = tables + 2;
    ctx->envelopeData = names + 2;
    rest = SetN64_GetPackSection(section, 3);
    refs = SetN64_GetPackSection(section, 4);
    sounds = SetN64_GetPackSection(section, 5);
    ctx->metadataSectionThreeCount = rest[1];
    ctx->metadataSectionThree = (AudioMetadataRecord *)(rest + 2);
    ctx->metadataSectionFourCount = refs[1];
    ctx->metadataSectionFour = (AudioMetadataRecord *)(refs + 2);
    ctx->metadataSectionFiveCount = sounds[1];
    ctx->metadataSectionFive = (AudioMetadataRecord *)(sounds + 2);
    group = SetN64_GetPackSection(ctx->soundData, 1);
    seq = SetN64_GetPackSection(group, 0);
    ctx->sequenceData = seq + 2;
    ctx->sequenceCount = seq[1];
    ctx->sequenceIndex = SetN64_GetPackSection(group, 1);
}

/**
 * Finds the voice with a handle.
 *
 * @behavior Scans the 17 voices for a matching secondaryKey; writes nothing.
 * @param context Audio context.
 * @param id Voice handle.
 * @return The voice index, or -1.
 */
static inline s32 findVoiceById(GameAudioContext *context, s32 id) {
    s32 i;
    Voice *voice = context->pool.voices;
    for (i = 0; i < 17; i++, voice++) {
        if (voice->secondaryKey == id) {
            return i;
        }
    }
    return -1;
}

/**
 * Pushes a voice's pitch, mix, pan and volume to the sound player and starts it.
 *
 * @behavior Slot 16 is queued as a spatial voice. A voice with zero volume and without flag 4 gets flag 8. A voice not already sounding takes pitch, FX mix plus the context offset, pan and gain (dialog or sfx volume, halved for scaled voices during dialog) and is played unless pending. Clears selectedHandle on the success paths.
 * @param context Audio context.
 * @param id Voice handle.
 * @param updateFlags Unused.
 * @param position Position, used only for slot 16.
 * @return -1 for id -1, an unknown id or slot 16, otherwise 0.
 */
s32 Sound_UpdateSoundSlot(GameAudioContext *context, s32 id, s32 updateFlags, CVector3 *position) {
    s16 index;
    AudioVolumeMix *mix;
    ALSndPlayer *player;
    f32 gain;
    if (id == -1) {
        return -1;
    }
    index = findVoiceById(context, id);
    if (index == -1) {
        if (id != 0) {
            mix = 0;
        }
        return -1;
    }
    if (index == 16) {
        AudioWorld_StartSpatialVoice(&context->pendingSounds, index, id, position);
        return -1;
    }
    mix = (AudioVolumeMix *)&context->pool.voices[index].key;
    player = context->list;
    if (mix->left == 0 && !(context->pool.voices[index].flags & 4)) {
        context->pool.voices[index].flags |= 8;
        context->selectedHandle = -1;
        return 0;
    }
    if (!Audio_GetVoiceSoundState(&context->pool, index)) {
        alSndpSetPitch(player, mix->pitch);
        alSndpSetFXMix(player, (mix->fxMix + context->effectMixOffset < 128) ? (u8)mix->fxMix + (u8)context->effectMixOffset : 127);
        alSndpSetPan(player, mix->pan);
        if (context->pool.voices[index].flags & 0x200) {
            gain = context->blue;
        } else {
            gain = context->red;
            if (context->pool.voices[index].musicGainScalingEnabled && context->dialogEnabled) {
                gain *= 0.5f;
            }
        }
        alSndpSetVol(player, (s16)(s32)((f32)mix->left * gain * mix->attenuation));
        if (!context->pool.voices[index].pending) {
            Audio_PlayVoiceSound(&context->pool, index);
        }
    }
    context->selectedHandle = -1;
    return 0;
}

/**
 * Stops every sound of one play identifier.
 *
 * @behavior Under the context lock recycles the pending sounds with the identifier, then for each of 17 voices with it resets slot 16, or cancels a pending start and stops the voice.
 * @param context Audio context.
 * @param id Play identifier; -1 does nothing.
 * @return Number of matching voices.
 */
s32 Sound_StopSoundsByIdentifier(void *context, s32 id) {
    void *contextLock;
    void *channelSet;
    s32 lockClaimCount;
    u32 mask;
    u32 releaseInterruptMask;
    s32 found;
    s32 i;
    Voice *voice;

    found = 0;
    if (id == -1) {
        return found;
    }
    contextLock = &((GameAudioContext *)(context))->lock;
    mask = __osDisableInt();
    lockClaimCount = ((MenuRules *)(contextLock))->locked + 1;
    ((MenuRules *)(contextLock))->locked = lockClaimCount;
    if (lockClaimCount != 1) {
        __osRestoreInt(mask);
        osRecvMesg(contextLock, 0, 1);
        channelSet = &((GameAudioContext *)(context))->pendingSounds;
    } else {
        __osRestoreInt(mask);
        channelSet = &((GameAudioContext *)(context))->pendingSounds;
    }
    AudioWorld_RecyclePendingSoundsByIdentifier(channelSet, id);
    for (i = 0; i < 17; i++) {
        if (((GameAudioContext *)context)->pool.voices[i].sound == id) {
            found++;
            voice = &((GameAudioContext *)context)->pool.voices[i];
            if (i == 16) {
                voice->sound = -1;
                voice->priority = 0;
                voice->channel = -1;
                voice->secondaryKey = -1;
                voice->primaryKey = -1;
            } else {
                if (voice->pending > 0) {
                    voice->pending = 0;
                    voice->flags &= ~0x10;
                }
                if (((SoundBankState *)&((GameAudioContext *)context)->font)->slots[i] != -1) {
                    Audio_StopVoiceSlot(&((GameAudioContext *)(context))->pool, i);
                }
            }
        }
    }
    contextLock = &((GameAudioContext *)(context))->lock;
    releaseInterruptMask = __osDisableInt();
    lockClaimCount = ((MenuRules *)(contextLock))->locked - 1;
    ((MenuRules *)(contextLock))->locked = lockClaimCount;
    if (lockClaimCount != 0) {
        __osRestoreInt(releaseInterruptMask);
        osSendMesg(contextLock, 0, 1);
    } else {
        __osRestoreInt(releaseInterruptMask);
    }
    return found;
}

/**
 * Starts one voice record of a sound.
 *
 * @behavior Selects the nearest camera. Flag 1 skips a sound already playing or out of range; flag 0x1000 skips a repeated sound and owner pair; a record with priority is queued. Otherwise flag 0x40 releases an exclusive match, a voice is started, set up and updated under the context lock.
 * @param context Audio context.
 * @param soundRecord Voice record.
 * @param position Sound position.
 * @param playbackValue Instrument index given to the voice.
 * @param voiceUserData Play identifier stored on the voice.
 * @param extra Voice flags.
 * @param trackedPosition Spatial mode.
 * @return The queued handle for a prioritized record, 0 when a voice started, or -1.
 * @note The caller sets selectedSound and selectedOwner beforehand.
 */
s32 Sound_StartSoundRecord(void *context, SoundVoiceGroupRecord *soundRecord, CVector3 *position, s32 playbackValue,
    s32 voiceUserData, s32 extra, s32 trackedPosition) {
    void *node;

    ((GameAudioContext *)(context))->listenerCamera = Gsky_FindNearestCamera(&g_frontendScreenStatus, position);
    if (soundRecord->flags & 1) {
        if (Audio_HasVoiceWithKey(&((GameAudioContext *)(context))->pool, ((GameAudioContext *)(context))->selectedSound) != 0) {
            return -1;
        }
        if (Audio_ComputeDistanceAttenuation(position, &((GameAudioContext *)context)->listenerCamera->position) == 0.0f) {
            return -1;
        }
    }
    if ((soundRecord->flags & 0x1000) && ((GameAudioContext *)(context))->selectedOwner != -1) {
        if (Audio_FindVoiceByKeyPair(&((GameAudioContext *)(context))->pool, ((GameAudioContext *)(context))->selectedSound,
            ((GameAudioContext *)(context))->selectedOwner) != -1) {
            return -1;
        }
    }
    if (soundRecord->priority != 0) {
        return AudioWorld_QueuePrioritizedSound(&((GameAudioContext *)(context))->pendingSounds, soundRecord, position, playbackValue, extra);
    }
    if (soundRecord->flags & 0x40) {
        Audio_ReleaseMatchingExclusiveVoice(&((GameAudioContext *)(context))->pool, ((GameAudioContext *)(context))->selectedSound, soundRecord->exclusiveKey);
    }
    node = Channel_StartNoteVoice(&((GameAudioContext *)(context))->pool, soundRecord, playbackValue, voiceUserData);
    if (node == 0) {
        return -1;
    }
    Audio_SetVoicePositionTracking(node, position, trackedPosition);
    Audio_SetVoiceTrackId(node, ((GameAudioContext *)(context))->selectedSound);
    Audio_InitializeVoiceParameters(node, soundRecord, extra);

    {
        char *queue = &((GameAudioContext *)(context))->lock;
        u32 token = __osDisableInt();
        s32 count = ((MenuRules *)(queue))->locked + 1;
        ((MenuRules *)(queue))->locked = count;
        if (count != 1) {
            __osRestoreInt(token);
            osRecvMesg(queue, 0, 1);
        } else {
            __osRestoreInt(token);
        }
    }
    Sound_UpdateSoundSlot(context, ((struct Draw *)(node))->model, 0, position);
    {
        char *queue = &((GameAudioContext *)(context))->lock;
        u32 token = __osDisableInt();
        s32 count = ((MenuRules *)(queue))->locked - 1;
        ((MenuRules *)(queue))->locked = count;
        if (count != 0) {
            __osRestoreInt(token);
            osSendMesg(queue, 0, 1);
        } else {
            __osRestoreInt(token);
        }
    }
    return 0;
}

/**
 * Enters the sound lock.
 *
 * @behavior Raises the lock count with interrupts masked and, unless it became 1, blocks on the lock queue.
 * @param lock Lock to enter.
 */
static inline void soundAcquireLock(MenuRules *lock) {
    u32 mask = __osDisableInt();
    s32 held = lock->locked + 1;
    lock->locked = held;
    if (held != 1) {
        __osRestoreInt(mask);
        osRecvMesg((OSMesgQueue *)lock, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
}

/**
 * Leaves the sound lock.
 *
 * @behavior Lowers the lock count with interrupts masked and, unless it reached 0, posts to the lock queue.
 * @param lock Lock to leave.
 */
static inline void soundReleaseLock(MenuRules *lock) {
    u32 mask = __osDisableInt();
    s32 held = lock->locked - 1;
    lock->locked = held;
    if (held != 0) {
        __osRestoreInt(mask);
        osSendMesg((OSMesgQueue *)lock, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
}

/**
 * Header of a variant's voice records.
 *
 * @behavior Holds the record stride and count; the records follow it.
 */
typedef struct SoundVoiceGroup {
    s32 stride; /* bytes from one record to the next */
    u32 count; /* records that follow the header */
} SoundVoiceGroup;

/**
 * Finds a voice record of a group; the records follow the header one stride apart.
 *
 * @behavior Computes an address only.
 * @param group Voice group header.
 * @param index Record number, not range checked.
 * @return Address of the record.
 */
static inline SoundVoiceGroupRecord *voiceGroupRecord(SoundVoiceGroup *group, u32 index) {
    return (SoundVoiceGroupRecord *)((u8 *)(group + 1) + index * group->stride);
}

/**
 * Picks a variant of a sound at random by weight.
 *
 * @behavior Finds the inclusive entry range of the sound. One entry is returned as is; otherwise draws over ten times the weights and, with avoidPrevious, steps off the last pick. Advances the random generator.
 * @param context Audio context.
 * @param sound Sound id.
 * @param avoidPrevious Nonzero to avoid lastInstrument.
 * @return The entry index, or -1 when the sound has none.
 */
static inline s32 selectSoundVariant(GameAudioContext *context, s32 sound, s16 avoidPrevious) {
    s32 first;
    s32 last;
    s32 total;
    s32 index;
    s32 i;
    s32 threshold;
    total = 0;
    if (context->instrumentCount != 0) {
        if (!Defs_FindSortedGroupRange((u32 *)context->instrumentData, context->instrumentCount, (s16)sound, &first, &last)) {
            return -1;
        }
        index = first;
        if (index != last) {
            for (i = first; i <= last; i++) {
                total += context->envelopeData[i] * 10;
            }
            threshold = Graphu64_NextRandom() % total;
            total = 0;
            for (index = first; index < last; index++) {
                total += context->envelopeData[index] * 10;
                if (total >= threshold) {
                    break;
                }
            }
            if (avoidPrevious && index == context->lastInstrument) {
                if (index == last) {
                    index--;
                } else {
                    index++;
                }
            }
        }
        return index;
    }
    return -1;
}

/**
 * Tells whether a new voice of a sound may not start.
 *
 * @behavior Counts voices of an id below 256; writes nothing.
 * @param context Audio context.
 * @param sound Sound id.
 * @return 1 while selectedHandle is set or six voices already play the id, otherwise 0.
 */
static inline s32 soundVoiceLimitReached(GameAudioContext *context, s32 sound) {
    s32 count;
    s32 i;
    if (context->selectedHandle != -1) {
        return 1;
    }
    count = 0;
    if (sound < 256) {
        for (i = 0; i < 17; i++) {
            if (context->pool.voices[i].soundId == sound) {
                count++;
            }
        }
        if (count >= 6) {
            return 1;
        }
    }
    return 0;
}

/**
 * Plays a sound id at a position.
 *
 * @behavior Unless the voice limit is reached, picks a weighted variant (ids below 256 avoid the last one and draw a random pan), records the entry, sound and owner, takes a play id under the lock, starts every record of the variant and resets selectedOwner.
 * @param context Audio context.
 * @param sound Sound id.
 * @param position Sound position.
 * @param spatialMode Spatial mode of the voices.
 * @param owner Owner key, or -1.
 * @return The play id, or -1 when limited, unknown or without records.
 * @note lastInstrument is passed as the avoid flag, so a last pick of 0 disables avoidance.
 */
s32 Sound_PlaySoundAtPosition(GameAudioContext *context, s32 sound, CVector3 position, s32 spatialMode, s32 owner) {
    SoundVoiceGroup *group;
    u32 count;
    u32 i;
    s32 index;
    s32 playId;

    if (soundVoiceLimitReached(context, sound)) {
        return -1;
    }
    if (sound < 256) {
        index = selectSoundVariant(context, sound, context->lastInstrument);
        context->randomPan = (s32)Graphu64_RandomFloat(127.0f);
    } else {
        index = selectSoundVariant(context, sound, 0);
    }
    if (index != -1) {
        context->selectedEntry = SetN64_GetPackSection(SetN64_GetPackSection(context->instrumentIndex, (s16)index), 0);
        context->selectedSound = sound;
        context->selectedOwner = owner;
        group = SetN64_GetPackSection(SetN64_GetPackSection(context->instrumentIndex, (s16)index), 1);
        count = group->count;
        if (count != 0) {
            soundAcquireLock(&context->lock);
            playId = ++context->playIdCounter;
            soundReleaseLock(&context->lock);
            if (sound < 256) {
                context->lastInstrument = index;
            }
        } else {
            playId = -1;
        }
        for (i = 0; i < count; i++) {
            Sound_StartSoundRecord(context, voiceGroupRecord(group, i), &position, index,
                playId, 0, spatialMode);
        }
        context->selectedOwner = -1;
        return playId;
    }
    return -1;
}

/**
 * Plays one instrument entry at a position.
 *
 * @behavior Selects the entry as sound 256 with no owner, takes a play id under the lock when it has records and starts each of them.
 * @param self Audio context.
 * @param index Entry index below instrumentCount.
 * @param position Sound position.
 * @param voiceParameter Spatial mode of the voices.
 * @return The play id, or -1 for an index past the count or an entry without records.
 */
s32 Sound_PlayInstrumentAtPosition(GameAudioContext *self, s32 index, CVector3 position, s32 voiceParameter) {
    SoundVoiceGroup *group;
    u32 count;
    u32 i;
    s32 playId;
    if (index >= self->instrumentCount) {
        return -1;
    }
    self->selectedEntry = SetN64_GetPackSection(SetN64_GetPackSection(self->instrumentIndex, (s16)index), 0);
    self->selectedSound = 256;
    self->selectedOwner = -1;
    group = SetN64_GetPackSection(SetN64_GetPackSection(self->instrumentIndex, (s16)index), 1);
    count = group->count;
    if (count != 0) {
        soundAcquireLock(&self->lock);
        playId = ++self->playIdCounter;
        soundReleaseLock(&self->lock);
    } else {
        playId = -1;
    }
    for (i = 0; i < count; i++) {
        Sound_StartSoundRecord(self, voiceGroupRecord(group, i), &position, index, playId, 0, voiceParameter);
    }
    return playId;
}

/* SOUND_UPDATEAUDIOCONTEXT.CPP */

/**
 * Runs one frame of audio maintenance.
 *
 * @behavior Copies the volume settings and pan mode into the context, updates the voice pool under the lock, dispatches pending sounds, updates the dialog player, music fade and playback, and replays the track sound every fourth frame when enabled.
 * @param context Audio context.
 * @return The frame counter after the increment.
 */
s32 Sound_UpdateAudioContext(void *context) {
    GameAudioContext *audio = context;
    u8 *bytes = &g_gameSettings.volume[1];
    u32 mask;
    s32 count;
    u32 unlockMask;
    MenuRules *lock;

    f32 gainScale = g_audioContextGainScaleConstants[0];

    audio->red = (f32)bytes[0] * gainScale;
    audio->green = (f32)bytes[-1] * gainScale;
    audio->blue = (f32)bytes[1] * gainScale;
    audio->spatialPanMode = bytes[-2];

    lock = &audio->lock;
    mask = __osDisableInt();
    count = lock->locked + 1;
    lock->locked = count;
    if (count != 1) {
        __osRestoreInt(mask);
        osRecvMesg((OSMesgQueue *)lock, 0, 1);
    } else {
        __osRestoreInt(mask);
    }

    Audio_UpdateVoicePool((void **)&audio->pool);

    lock = &audio->lock;
    unlockMask = __osDisableInt();
    count = lock->locked - 1;
    lock->locked = count;
    if (count != 0) {
        __osRestoreInt(unlockMask);
        osSendMesg((OSMesgQueue *)lock, 0, 1);
    } else {
        __osRestoreInt(unlockMask);
    }

    AudioWorld_DispatchPendingSounds((char *)&audio->pendingSounds);
    Audio_UpdateDialogPlayer((char *)&audio->dialog);
    Audio_UpdateMusicFade(audio->musicTrack);
    Audio_UpdateMusicPlayback((Track *)audio->musicTrack);

    if (g_audioContextInitialized != 0 &&
        audio->spatialAudioEnabled != 0 &&
        SetN64_IsModeThirteen() != 0 &&
        audio->track > 0) {
        CVector3 zero;
        void *result;
        CVector3 *vec;

        zero.z = 0.0f;
        zero.y = 0.0f;
        zero.x = 0.0f;
        result = Gsky_FindNearestCamera(&g_frontendScreenStatus, &zero);
        vec = &((GameplayCamera *)(result))->position;
        if ((audio->frame & 3) == 0) {
            Sound_PlaySoundAtPosition(audio, audio->track, *vec, 0, -1);
        }
    }
    return ++audio->frame;
}

/**
 * Tests whether a sound id is playing or waiting to play.
 *
 * @behavior Under the context lock checks the voices, then the pending list.
 * @param context Audio context.
 * @param queryValue Sound id.
 * @return 1 when found, otherwise 0.
 */
s32 Sound_HasActiveOrPendingSound(struct GameAudioContext *context, s32 queryValue) {
    {
        MenuRules *contextLock;
        s32 lockClaimCount;
        u32 mask;

        contextLock = &context->lock;
        mask = __osDisableInt();
        lockClaimCount = contextLock->locked + 1;
        contextLock->locked = lockClaimCount;
        if (lockClaimCount != 1) {
            __osRestoreInt(mask);
            osRecvMesg(contextLock, 0, 1);
        } else {
            __osRestoreInt(mask);
        }
    }
    if (Audio_HasVoiceOrReservedSlotWithKey(&context->pool, queryValue) != 0) {
        MenuRules *contextLock;
        s32 lockClaimCount;
        u32 releaseInterruptMask;

        contextLock = &context->lock;
        releaseInterruptMask = __osDisableInt();
        lockClaimCount = contextLock->locked - 1;
        contextLock->locked = lockClaimCount;
        if (lockClaimCount != 0) {
            __osRestoreInt(releaseInterruptMask);
            osSendMesg(contextLock, 0, 1);
        } else {
            __osRestoreInt(releaseInterruptMask);
        }
        return 1;
    }
    if (AudioWorld_HasPendingSoundWithKey(&context->pendingSounds, queryValue) != 0) {
        MenuRules *contextLock;
        s32 lockClaimCount;
        u32 releaseInterruptMask;

        contextLock = &context->lock;
        releaseInterruptMask = __osDisableInt();
        lockClaimCount = contextLock->locked - 1;
        contextLock->locked = lockClaimCount;
        if (lockClaimCount != 0) {
            __osRestoreInt(releaseInterruptMask);
            osSendMesg(contextLock, 0, 1);
        } else {
            __osRestoreInt(releaseInterruptMask);
        }
        return 1;
    }
    {
        MenuRules *contextLock;
        s32 lockClaimCount;
        u32 releaseInterruptMask;

        contextLock = &context->lock;
        releaseInterruptMask = __osDisableInt();
        lockClaimCount = contextLock->locked - 1;
        contextLock->locked = lockClaimCount;
        if (lockClaimCount != 0) {
            __osRestoreInt(releaseInterruptMask);
            osSendMesg(contextLock, 0, 1);
        } else {
            __osRestoreInt(releaseInterruptMask);
        }
    }
    return 0;
}

/**
 * Takes the audio context lock.
 *
 * @behavior Raises the lock count with interrupts masked and, unless it became 1, blocks on the lock queue.
 * @param engine Audio context.
 */
void Sound_AcquireContextLock(s32 *engine) {
    MenuRules *menuRules;
    s32 claimCount;
    u32 mask;

    menuRules = &((struct GameAudioContext *)(engine))->lock;
    mask = __osDisableInt();
    claimCount = menuRules->locked + 1;
    menuRules->locked = claimCount;
    if (claimCount != 1) {
        __osRestoreInt(mask);
        osRecvMesg(menuRules, 0, 1);
        return;
    }
    __osRestoreInt(mask);
}

/**
 * Releases the audio context lock.
 *
 * @behavior Lowers the lock count with interrupts masked and, unless it reached 0, posts to the lock queue.
 * @param engine Audio context.
 */
void Sound_ReleaseContextLock(s32 *engine) {
    MenuRules *menuRules;
    s32 remainingClaims;
    u32 mask;

    menuRules = &((struct GameAudioContext *)(engine))->lock;
    mask = __osDisableInt();
    remainingClaims = menuRules->locked - 1;
    menuRules->locked = remainingClaims;
    if (remainingClaims != 0) {
        __osRestoreInt(mask);
        osSendMesg(menuRules, 0, 1);
        return;
    }
    __osRestoreInt(mask);
}

/* AUDIO_CHOOSEWEIGHTEDSOUNDVARIANT.CPP */

/**
 * Stops the voices and pending sounds of a sound id.
 *
 * @behavior Under the context lock stops matching voices and recycles matching pending sounds.
 * @param context Audio context.
 * @param matchValue Sound id.
 */
void Audio_StopAudioByKey(GameAudioContext *context, s32 matchValue) {
    {
        s32 *contextLock;
        s32 lockClaimCount;
        u32 mask;

        contextLock = &context->lock;
        mask = __osDisableInt();
        lockClaimCount = ((MenuRules *)(contextLock))->locked + 1;
        ((MenuRules *)(contextLock))->locked = lockClaimCount;
        if (lockClaimCount != 1) {
            __osRestoreInt(mask);
            osRecvMesg(contextLock, 0, 1);
        } else {
            __osRestoreInt(mask);
        }
    }
    Audio_StopVoicesByKey(&context->pool, matchValue);
    AudioWorld_RecyclePendingSoundsByKey(&context->pendingSounds, matchValue);
    {
        s32 *contextLock;
        s32 lockClaimCount;
        u32 releaseInterruptMask;

        contextLock = &context->lock;
        releaseInterruptMask = __osDisableInt();
        lockClaimCount = ((MenuRules *)(contextLock))->locked - 1;
        ((MenuRules *)(contextLock))->locked = lockClaimCount;
        if (lockClaimCount != 0) {
            __osRestoreInt(releaseInterruptMask);
            osSendMesg(contextLock, 0, 1);
        } else {
            __osRestoreInt(releaseInterruptMask);
        }
    }
}

/**
 * Stops the voices and pending sounds of an owner key.
 *
 * @behavior Under the context lock stops matching voices and recycles matching pending sounds.
 * @param context Audio context.
 * @param matchValue Owner key.
 */
void Audio_StopAudioBySecondaryValue(GameAudioContext *context, s32 matchValue) {
    void *contextLock;
    void *record;
    s32 lockClaimCount;
    u32 mask;
    u32 releaseInterruptMask;

    contextLock = &context->lock;
    mask = __osDisableInt();
    lockClaimCount = ((MenuRules *)(contextLock))->locked + 1;
    ((MenuRules *)(contextLock))->locked = lockClaimCount;
    if (lockClaimCount != 1) {
        __osRestoreInt(mask);
        osRecvMesg(contextLock, 0, 1);
        record = &context->pool;
    } else {
        __osRestoreInt(mask);
        record = &context->pool;
    }
    Audio_StopVoicesBySecondaryValue(record, matchValue);
    AudioWorld_RecyclePendingSoundsByTrack((struct AudioPendingSoundListOwner *)&context->pendingSounds, matchValue);
    contextLock = &context->lock;
    releaseInterruptMask = __osDisableInt();
    lockClaimCount = ((MenuRules *)(contextLock))->locked - 1;
    ((MenuRules *)(contextLock))->locked = lockClaimCount;
    if (lockClaimCount != 0) {
        __osRestoreInt(releaseInterruptMask);
        osSendMesg(contextLock, 0, 1);
        return;
    }
    __osRestoreInt(releaseInterruptMask);
}

/**
 * Stops the voices and pending sounds whose flags match a mask.
 *
 * @behavior Under the context lock stops and recycles every entry whose flags intersect the mask.
 * @param context Audio context.
 * @param matchMask Flag mask.
 */
void Audio_StopAudioByMask(GameAudioContext *context, s32 matchMask) {
    void *contextLock;
    void *record;
    s32 lockClaimCount;
    u32 mask;
    u32 releaseInterruptMask;

    contextLock = &context->lock;
    mask = __osDisableInt();
    lockClaimCount = ((MenuRules *)(contextLock))->locked + 1;
    ((MenuRules *)(contextLock))->locked = lockClaimCount;
    if (lockClaimCount != 1) {
        __osRestoreInt(mask);
        osRecvMesg(contextLock, 0, 1);
        record = &context->pool;
    } else {
        __osRestoreInt(mask);
        record = &context->pool;
    }
    Audio_StopVoicesByFlags(record, matchMask);
    AudioWorld_RecyclePendingSoundsByFlags(&context->pendingSounds, matchMask);
    contextLock = &context->lock;
    releaseInterruptMask = __osDisableInt();
    lockClaimCount = ((MenuRules *)(contextLock))->locked - 1;
    ((MenuRules *)(contextLock))->locked = lockClaimCount;
    if (lockClaimCount != 0) {
        __osRestoreInt(releaseInterruptMask);
        osSendMesg(contextLock, 0, 1);
        return;
    }
    __osRestoreInt(releaseInterruptMask);
}

/**
 * Plays a sound with a temporary pitch scale.
 *
 * @behavior Sets context alpha to the scale, plays the sound and restores the default.
 * @param context Audio context.
 * @param track Sound id.
 * @param position Sound position.
 * @param spatialMode Spatial mode.
 * @param owner Owner key.
 * @param volumeScale Pitch scale applied while the sound starts, despite its name.
 * @return The play id, or -1.
 */
s32 Audio_PlayPositionedSoundWithScale(GameAudioContext *context, s32 track, CVector3 position, s32 spatialMode, s32 owner, f32 volumeScale) {
    s32 handle;

    context->alpha = volumeScale;
    handle = Sound_PlaySoundAtPosition(context, track, position, spatialMode, owner);
    context->alpha = g_audioContextGainScaleConstants[1];
    return handle;
}

/**
 * Replays the context's track sound while enabled.
 *
 * @behavior When audio is initialized, periodic sound is on, SetN64_IsModeThirteen passes and track is positive, plays it at the nearest camera on every fourth frame count.
 * @param context Audio context.
 */
void Audio_PlayPeriodicTrackSound(GameAudioContext *context) {
    CVector3 zero;
    void *result;
    CVector3 *vec;

    if (g_audioContextInitialized != 0 &&
        context->spatialAudioEnabled != 0 &&
        SetN64_IsModeThirteen() != 0 &&
        context->track > 0) {
        {
            register f32 value = 0.0f;

            zero.z = value;
            zero.y = value;
            zero.x = value;
        }
        result = Gsky_FindNearestCamera(&g_frontendScreenStatus, &zero);
        vec = &((GameplayCamera *)(result))->position;
        if ((context->frame & 3) == 0) {
            Sound_PlaySoundAtPosition(context, context->track, *vec, 0, -1);
        }
    }
}

/**
 * Sets the sound effect volume.
 *
 * @behavior Writes the red field.
 * @param audioContext Audio context.
 * @param volume Gain.
 */
void Audio_SetVolumeSettingOne(GameAudioContext *audioContext, float volume) {
    audioContext->red = volume;
}

/**
 * Sets the music volume from an integer.
 *
 * @behavior Converts the value as unsigned and writes the green field.
 * @param audioContext Audio context.
 * @param volume Volume, read as unsigned.
 */
void Audio_SetVolumeSettingZero(GameAudioContext *audioContext, int volume) {
    double d = (double)volume;
    if (volume < 0) {
        d = d + g_audioContextUnsignedValueCorrection;
    }
    audioContext->green = (float)d;
}

/**
 * Sets the dialog volume.
 *
 * @behavior Writes the blue field.
 * @param audioContext Audio context.
 * @param value Gain.
 */
void Audio_SetDialogVolume(GameAudioContext *audioContext, float value) {
    audioContext->blue = value;
}

/**
 * Returns a 12-byte record of metadata section three.
 *
 * @behavior Computes the address; writes nothing.
 * @param audioContext Audio context.
 * @param index Record index, not range checked.
 * @return Address of the record.
 */
char *Audio_GetMetadataSectionThreeEntry(GameAudioContext *audioContext, int index) {
    return (char *)&audioContext->metadataSectionThree[index];
}

/**
 * Returns a 12-byte record of metadata section four.
 *
 * @behavior Computes the address; writes nothing.
 * @param audioContext Audio context.
 * @param entryIndex Record index, not range checked.
 * @return Address of the record.
 */
void *Audio_GetMetadataSectionFourEntry(GameAudioContext *audioContext, int entryIndex) {
    return &audioContext->metadataSectionFour[entryIndex];
}

/**
 * Returns a 12-byte record of metadata section five.
 *
 * @behavior Computes the address; writes nothing.
 * @param audioContext Audio context.
 * @param entryIndex Record index, not range checked.
 * @return Address of the record.
 */
void *Audio_GetMetadataSectionFiveEntry(GameAudioContext *audioContext, int entryIndex) {
    return &audioContext->metadataSectionFive[entryIndex];
}

/**
 * Stops every sound except one sound id, and the dialog.
 *
 * @behavior Under the context lock stops the other voices, recycles the other pending sounds and clears the FX mix offset; then stops the dialog player.
 * @param context Audio context.
 * @param matchValue Sound id to keep, or -1 to stop all.
 */
void Audio_StopAudioExceptKey(void *context, s32 matchValue) {
    {
        s32 *contextLock;
        s32 lockClaimCount;
        u32 mask;

        contextLock = &((GameAudioContext *)(context))->lock;
        mask = __osDisableInt();
        lockClaimCount = ((MenuRules *)(contextLock))->locked + 1;
        ((MenuRules *)(contextLock))->locked = lockClaimCount;
        if (lockClaimCount != 1) {
            __osRestoreInt(mask);
            osRecvMesg(contextLock, 0, 1);
        } else {
            __osRestoreInt(mask);
        }
    }
    Audio_StopVoicesExceptKey(&((GameAudioContext *)(context))->pool, matchValue);
    AudioWorld_RecyclePendingSoundsExceptKey((struct AudioPendingSoundListOwner *)&((GameAudioContext *)(context))->pendingSounds, matchValue);
    {
        s32 *contextLock;
        s32 lockClaimCount;
        u32 releaseInterruptMask;

        contextLock = &((GameAudioContext *)(context))->lock;
        ((GameAudioContext *)(context))->effectMixOffset = 0;
        releaseInterruptMask = __osDisableInt();
        lockClaimCount = ((MenuRules *)(contextLock))->locked - 1;
        ((MenuRules *)(contextLock))->locked = lockClaimCount;
        if (lockClaimCount != 0) {
            __osRestoreInt(releaseInterruptMask);
            osSendMesg(contextLock, 0, 1);
        } else {
            __osRestoreInt(releaseInterruptMask);
        }
    }
    Audio_StopDialogPlayer((char *)&((GameAudioContext *)context)->dialog);
}

/**
 * Fades out the music of an audio context.
 *
 * @behavior Forwards the music panel to Audio_FadeOutMusic.
 * @param contextAddress Audio context address.
 */
void Audio_FadeOutContextMusic(int contextAddress) {
    Audio_FadeOutMusic((struct MusicFadeState *)((GameAudioContext *)contextAddress)->musicTrack);
}

/**
 * Sets the mix value given to newly queued sounds.
 *
 * @behavior Writes voiceMixValue.
 * @param context Audio context.
 * @param mixValue Mix value.
 */
void Audio_SetVoiceMixValue(GameAudioContext *context, int mixValue) {
    context->voiceMixValue = mixValue;
}

/**
 * Returns the mix value of newly queued sounds.
 *
 * @behavior Reads voiceMixValue.
 * @param context Audio context.
 * @return The mix value.
 */
int Audio_GetVoiceMixValue(GameAudioContext *context) {
    return context->voiceMixValue;
}

/**
 * Enables or disables spatial audio and the periodic track sound.
 *
 * @behavior Writes spatialAudioEnabled.
 * @param audioContext Audio context.
 * @param value Nonzero to enable.
 */
void Audio_SetPeriodicSoundEnabled(GameAudioContext *audioContext, int value) {
    audioContext->spatialAudioEnabled = value;
}

/**
 * Sets the camera that spatial audio listens from.
 *
 * @behavior Writes listenerCamera.
 * @param object Audio context.
 * @param value Camera address.
 */
void Audio_SetListenerCamera(GameAudioContext *object, int value) {
    object->listenerCamera = value;
}

/**
 * Returns the spatial pan mode.
 *
 * @behavior Reads spatialPanMode.
 * @param audioContext Audio context.
 * @return The pan mode.
 */
int Audio_GetSpatialPanMode(GameAudioContext *audioContext) {
    return audioContext->spatialPanMode;
}

/**
 * Sets the spatial pan mode.
 *
 * @behavior Writes spatialPanMode; the next context update overwrites it from the settings.
 * @param audioContext Audio context.
 * @param panMode Pan mode.
 */
void Audio_SetSpatialPanMode(GameAudioContext *audioContext, int panMode) {
    audioContext->spatialPanMode = panMode;
}

/**
 * Returns the sound player of a context.
 *
 * @behavior Computes the address of the context list field.
 * @param audioContext Audio context.
 * @return The sound player.
 */
void *Audio_GetSoundPlayer(void *audioContext) {
    return &((GameAudioContext *)(audioContext))->list[0];
}

/**
 * Turns volume ducking for dialog on or off.
 *
 * @behavior Writes dialogEnabled, which lowers music and flagged voices.
 * @param object Audio context.
 * @param value Nonzero to duck.
 */
void Audio_SetMusicGainScalingEnabled(GameAudioContext *object, int value) {
    object->dialogEnabled = value;
}

/**
 * Counts the voices of one play identifier.
 *
 * @behavior Scans 17 voices under the context lock.
 * @param obj Audio context.
 * @param owner Play identifier.
 * @return Number of matching voices.
 */
s32 Audio_CountSoundVoices(char *obj, s32 owner)
{
    s32 count;
    s32 i;

    count = 0;
    {
        s32 *contextLock;
        s32 lockDepth;
        u32 savedInterruptMask;

        contextLock = &((GameAudioContext *)(obj))->lock;
        savedInterruptMask = __osDisableInt();
        lockDepth = ((MenuRules *)(contextLock))->locked + 1;
        ((MenuRules *)(contextLock))->locked = lockDepth;
        if (lockDepth != 1) {
            __osRestoreInt(savedInterruptMask);
            osRecvMesg(contextLock, 0, 1);
        } else {
            __osRestoreInt(savedInterruptMask);
        }
    }
    for (i = 0; i < 17; i++) {
        if (((GameAudioContext *)obj)->pool.voices[i].sound == owner) {
            count++;
        }
    }
    {
        s32 *contextLock;
        s32 lockDepth;
        u32 savedInterruptMask;

        contextLock = &((GameAudioContext *)(obj))->lock;
        savedInterruptMask = __osDisableInt();
        lockDepth = ((MenuRules *)(contextLock))->locked - 1;
        ((MenuRules *)(contextLock))->locked = lockDepth;
        if (lockDepth != 0) {
            __osRestoreInt(savedInterruptMask);
            osSendMesg(contextLock, 0, 1);
        } else {
            __osRestoreInt(savedInterruptMask);
        }
    }
    return count;
}

/**
 * Stops the music of an audio context.
 *
 * @behavior Forwards the music panel to Audio_StopMusic.
 * @param contextAddress Audio context address.
 */
void Audio_StopContextMusic(int contextAddress) {
    Audio_StopMusic((Track *)((GameAudioContext *)contextAddress)->musicTrack);
}

/**
 * Sets the global FX mix offset from a level.
 *
 * @behavior Clamps the value to 0 through g_audioLevelMaximum and stores it times g_audioLevelIntegerScale as effectMixOffset.
 * @param obj Audio context.
 * @param value Level.
 */
void Audio_SetClampedAudioLevel(GameAudioContext *obj, float value) {
    float v;
    float max = g_audioLevelMaximum;
    if (value > max || !(value < 0.0f)) {
        v = value;
        if (v > max) {
            v = max;
        }
    } else {
        v = 0.0f;
    }
    obj->effectMixOffset = v * g_audioLevelIntegerScale;
}

/**
 * Fades the music override gain toward silence.
 *
 * @behavior Forwards the music panel to Audio_EnableMusicGainOverride.
 * @param contextAddress Audio context address.
 */
void Audio_EnableContextMusicGainOverride(int contextAddress) {
    Audio_EnableMusicGainOverride((Track *)((GameAudioContext *)contextAddress)->musicTrack);
}

/**
 * Ends the music gain override.
 *
 * @behavior Forwards the music panel to Audio_DisableMusicGainOverride.
 * @param contextAddress Audio context address.
 */
void Audio_DisableContextMusicGainOverride(int contextAddress) {
    Audio_DisableMusicGainOverride((Track *)((GameAudioContext *)contextAddress)->musicTrack);
}

/**
 * Stops every voice of an audio context from following a position.
 *
 * @behavior Forwards the voice pool to Audio_ClearVoiceFlags, which zeroes each voice's tracked position pointer.
 * @param contextAddress Audio context address.
 */
void Audio_ClearContextVoiceFlags(int contextAddress) {
    Audio_ClearVoiceFlags((char *)&((GameAudioContext *)contextAddress)->pool);
}

/**
 * Requests a dialog group at the dialog volume.
 *
 * @behavior Passes the dialog volume, capped at 1, and pan 64 to Audio_StartDialogGroup.
 * @param audioContext Audio context.
 * @param group Dialog group key.
 * @return The request number, or -1 when the group has no song.
 */
int Audio_PlayDialogGroup(GameAudioContext *audioContext, int group) {
    float scale = (1.0f);
    float blue = audioContext->blue;
    if (!(scale < blue)) {
        scale = blue;
    }
    return Audio_StartDialogGroup(&audioContext->dialog[0], group, scale, 64);
}

/**
 * Stops the dialog of an audio context.
 *
 * @behavior Forwards the dialog player to Audio_StopDialogPlayer.
 * @param contextAddress Audio context address.
 */
void Audio_StopContextDialog(int contextAddress) {
    Audio_StopDialogPlayer((char *)&((GameAudioContext *)contextAddress)->dialog);
}

/**
 * Sorts the sounds of an instrument into ascending address order.
 *
 * @behavior Exchanges out-of-order pairs of the sound array in place, quadratic in the sound count.
 * @param instrument Instrument whose sound array is sorted.
 */
void Audio_SortTableEntries(ALInstrument *instrument) {
    int i;
    int j;
    ALSound *right;
    ALSound *left;

    for (i = 0; i < instrument->soundCount; i++) {
        for (j = i + 1; j < instrument->soundCount; j++) {
            right = instrument->soundArray[j];
            left = instrument->soundArray[i];
            if ((u32)right < (u32)left) {
                instrument->soundArray[i] = right;
                instrument->soundArray[j] = left;
            }
        }
    }
}

/**
 * Finds the voice slot with a voice handle.
 *
 * @behavior Scans the 17 slots; writes nothing.
 * @param context Audio context.
 * @param id Voice handle.
 * @return The first matching slot, or -1 when id is -1 or absent.
 */
int Audio_FindVoiceSlotById(char *context, int id) {
    Voice *slot;
    int i;
    slot = ((GameAudioContext *)context)->pool.voices;
    if (id == -1) {
        return -1;
    }
    for (i = 0; i < 17; i++, slot++) {
        if (slot->secondaryKey == id) {
            return i;
        }
    }
    return -1;
}

/**
 * Picks a variant of a sound at random by weight.
 *
 * @behavior Finds the inclusive entry range of the id. One entry is returned as is; otherwise draws over ten times the weights and, with avoid set, steps off lastInstrument. Advances the random generator.
 * @param scene Audio context.
 * @param id Sound id.
 * @param avoid Nonzero to avoid the last pick.
 * @return The entry index, or -1 when there is none.
 * @hazard A range whose weights are all zero divides by zero.
 */
s32 Audio_ChooseWeightedSoundVariant(GameAudioContext *scene, s16 id, s16 avoid) {
    s32 first;
    s32 last;
    s32 total;
    s32 entry;
    s32 draw;
    s32 i;

    total = 0;
    if (scene->instrumentCount != 0) {
        if (Defs_FindSortedGroupRange((u32 *)scene->instrumentData, scene->instrumentCount, id, &first, &last) == 0) {
            return -1;
        }
        entry = first;
        if (entry != last) {
            for (i = first; i <= last; i++) {
                total += scene->envelopeData[i] * 10;
            }
            draw = Graphu64_NextRandom() % total;
            total = 0;
            for (entry = first; entry < last; entry++) {
                total += scene->envelopeData[entry] * 10;
                if (total >= draw) {
                    break;
                }
            }
            if (avoid != 0 && entry == scene->lastInstrument) {
                if (entry == last) {
                    entry--;
                } else {
                    entry++;
                }
            }
        }
        return entry;
    }
    return -1;
}

/**
 * Looks up section zero of an instrument entry and discards it.
 *
 * @behavior Calls SetN64_GetPackSection twice; returns nothing and writes no state.
 * @param audioContext Audio context.
 * @param index Instrument index.
 */
void Audio_ResolveInstrumentSectionZero(void *audioContext, s16 index) {
    SetN64_GetPackSection(SetN64_GetPackSection((((GameAudioContext *) audioContext)->instrumentIndex), (s32) index), 0);
}

/**
 * Looks up section one of an instrument entry and discards it.
 *
 * @behavior Calls SetN64_GetPackSection twice; returns nothing and writes no state.
 * @param audioContext Audio context.
 * @param index Instrument index.
 */
void Audio_ResolveInstrumentSectionOne(void *audioContext, s16 index) {
    SetN64_GetPackSection(SetN64_GetPackSection((((GameAudioContext *) audioContext)->instrumentIndex), (s32) index), 1);
}

/**
 * Tests whether a sound may not start another instance.
 *
 * @behavior Counts slots of an id below 256; writes nothing.
 * @param obj Audio context whose selected slot and voice sound ids are tested.
 * @param id Sound id.
 * @return 1 while a slot is selected or six voices play the id, otherwise 0.
 */
int Audio_IsSoundInstanceLimitReached(AudioInstanceLimitOwner *obj, int id) {
    int count;
    int i;

    if (obj->context.selectedHandle != -1) {
        return 1;
    }
    if (id < 256) {
        count = 0;
        for (i = 0; i < 17; i++) {
            if (obj->context.pool.voices[i].soundId == id) {
                count++;
            }
        }
        if (count >= 6) {
            return 1;
        }
    }
    return 0;
}

/* AUDIOWORLD.CPP */

/**
 * Links an entry at the tail of a circular list.
 *
 * @behavior Rewrites the neighbour links of head and entry.
 * @param head List head.
 * @param entry Unlinked entry.
 */
static inline void append(ListHead *head, EntryAudioWorldDispatchPendingSounds *entry) {
    entry->prev = head->prev;
    entry->next = (EntryAudioWorldDispatchPendingSounds *)head;
    head->prev->next = entry;
    head->prev = entry;
}

/**
 * Queues a sound in the priority-ordered pending list.
 *
 * @behavior Takes an unused node under the context lock, assigns the next handle, fills it from the descriptor, position and context and inserts it before the first entry of lower priority.
 * @param manager Pending sound pool.
 * @param desc Sound descriptor.
 * @param position Sound position.
 * @param volume Stored on the node.
 * @param extra Voice flags.
 * @return The handle, or -1 when no node is free.
 */
s32 AudioWorld_QueuePrioritizedSound(ChannelSet *manager, void *desc, Vec3Words *position, s32 volume, s32 extra) {
    AudioQueuedSoundNode *node;
    AudioQueuedSoundNode *first;
    AudioQueuedSoundNode *at;
    s32 *scene;
    s32 priority;

    if ((AudioQueuedSoundNode *)manager->active.prev != (AudioQueuedSoundNode *)&manager->active) {
        Sound_AcquireContextLock((s32 *)manager->owner);
        first = (AudioQueuedSoundNode *)manager->active.prev;
        first->prev->next = first->next;
        first->next->prev = first->prev;
        scene = (s32 *)manager->owner;
        node = first;
        node->voice.secondaryKey = ((GameAudioContext *)scene)->soundCounter;
        ((GameAudioContext *)scene)->soundCounter = node->voice.secondaryKey + 1;
        node->voice.sound = volume;
        node->voice.clearedBeforePosition = -1;
        node->voice.variant = volume;
        node->voice.channel = SoundInfo_GetGroup(desc);
        node->voice.priority = SoundInfo_GetPriority(desc);
        node->voice.delayFrames = SoundInfo_GetSample(desc);
        node->voice.distanceMode = SoundInfo_GetPan(desc);
        node->voice.flags = SoundInfo_GetFlags(desc);
        node->voice.fxMix = SoundInfo_GetPitch(desc);
        node->voice.right = 32000;
        node->voice.left = 32000;
        node->voice.pitch = 0;
        node->voice.key = ((GameAudioContext *)manager->owner)->frame;
        *(Vec3Words *)&node->voice.position = *position;
        node->voice.flag = 0;
        node->voice.releasePending = 0;
        Audio_SetVoiceTrackId(&node->voice, ((struct GameAudioContext *)manager->owner)->selectedSound);
        node->voice.fixedPosition = ((GameAudioContext *)manager->owner)->voiceMixValue;
        Audio_InitializeVoiceParameters(&node->voice, desc, extra);
        at = (AudioQueuedSoundNode *)manager->free.prev;
        priority = node->voice.priority;
        while (at != (AudioQueuedSoundNode *)&manager->free) {
            if (at->voice.priority < priority) {
                break;
            }
            at = at->next;
        }
        node->prev = at->prev;
        node->next = at;
        at->prev->next = node;
        at->prev = node;
        Sound_ReleaseContextLock((s32 *)manager->owner);
        return node->voice.secondaryKey;
    }
    return -1;
}

/**
 * Ticks delayed sounds and moves ready ones into voice slots.
 *
 * @behavior Under the context lock counts down delays. An entry 16 or more frames old is dropped. Otherwise it claims a voice slot and player handle, copies the 204-byte record there, updates the slot and recycles the entry; it stops at the first entry that cannot get one.
 * @param cache Pending sound pool.
 */
void AudioWorld_DispatchPendingSounds(Cache *cache) {
    s16 *slots;
    char *textures;
    ALInstrument *instrument;
    EntryAudioWorldDispatchPendingSounds *entry;
    EntryAudioWorldDispatchPendingSounds *next;
    s32 slot;
    s16 *cursor;
    s32 free;
    Voice *cell;

    Sound_AcquireContextLock(cache->context);
    slots = cache->context->handles;
    textures = (char *)cache->context->list;
    instrument = cache->context->font->instArray[0];
    for (entry = cache->pending.next; entry != (EntryAudioWorldDispatchPendingSounds *)&cache->pending; entry = next) {
        next = entry->next;
        if (entry->voice.delayFrames != 0) {
            if (--entry->voice.delayFrames == 0) {
                entry->voice.key = cache->context->frame;
                entry->voice.clearedBeforePosition = cache->context->soundCounter++;
                entry->voice.pending = 0;
            }
            continue;
        }
        if (cache->context->frame - entry->voice.key >= 16) {
            entry->prev->next = next;
            entry->next->prev = entry->prev;
            append(&cache->done, entry);
            continue;
        }
        slot = Channel_SelectVoiceSlot((struct RecordD90 *)&cache->context->pool, entry->voice.variant, entry->voice.channel, entry->voice.priority, 0);
        if (slot == -1 || slot == 16) {
            break;
        }
        cursor = (s16 *)((slot << 1) + (u32)slots);
        free = *cursor;
        if (free != -1) {
            break;
        }
        *cursor = alSndpAllocate(textures, (s32)instrument->soundArray[entry->voice.channel]);
        if (*cursor == free) {
            break;
        }
        cell = &cache->context->pool.voices[slot];
        Libc_CopyBytes(cell, &entry->voice, 204);
        cell->secondaryKey = entry->voice.clearedBeforePosition;
        cell->primaryKey = *cursor;
        cell->key = cache->context->frame;
        cell->soundHandleIndex = slot;
        Sound_UpdateSoundSlot(cache->context, cell->secondaryKey, 0, &cell->position);
        entry->voice.clearedBeforePosition = free;
        entry->voice.priority = free;
        entry->prev->next = entry->next;
        entry->next->prev = entry->prev;
        append(&cache->done, entry);
    }
    Sound_ReleaseContextLock(cache->context);
}

/**
 * Initializes a voice list sentinel.
 *
 * @behavior Links it to itself and initializes its voice record with slot -1.
 * @param sentinel Sentinel node.
 * @param owner Owning audio context.
 */
void AudioWorld_InitializeVoiceListSentinel(void *sentinel, s32 owner) {
    (((struct AudioVoiceListLinks *) sentinel)->next) = sentinel;
    (((struct AudioVoiceListLinks *) sentinel)->prev) = sentinel;
    Audio_InitializeVoiceRecord(sentinel + 8, owner, -1);
}

/**
 * Unlinks a node from its circular list.
 *
 * @behavior Joins the two neighbours; the node's own links are unchanged.
 * @param channelNode Linked node.
 * @return The node.
 */
void *AudioWorld_UnlinkChannelNode(LinkPair *channelNode) {
    channelNode->first[1] = (void *) channelNode->second;
    channelNode->second[0] = (void *) channelNode->first;
    return channelNode;
}

/**
 * Makes a link an empty circular list.
 *
 * @behavior Points both links at itself.
 * @param link Link to reset.
 */
static inline void AudioWorld_InitializeListLink(ListLink *link) {
    link->prev = link;
    link->next = link;
}

/**
 * Inserts a link after another in a circular list.
 *
 * @behavior Rewrites the neighbour links.
 * @param at Link that stays in front.
 * @param link Unlinked link.
 */
static inline void AudioWorld_InsertLinkAfter(ListLink *at, ListLink *link) {
    link->next = at->next;
    link->prev = at;
    at->next->prev = link;
    at->next = link;
}

/**
 * Resets a pooled voice node.
 *
 * @behavior Makes its link stand alone and initializes its record with slot -1.
 * @param voice Voice node.
 * @param owner Owning audio context.
 */
static inline void AudioWorld_InitializePoolVoice(AudioChannelVoiceNode *voice, s32 owner) {
    AudioWorld_InitializeListLink(&voice->link);
    Audio_InitializeVoiceRecord(&voice->header, owner, -1);
}

/**
 * Sets up the pending sound pool.
 *
 * @behavior Stores the owner, empties the pending list (field free) and the unused list (field active) and links 32 voices into the unused list.
 * @param set Pool.
 * @param owner Owning audio context.
 */
void AudioWorld_InitializePendingSoundPool(ChannelSet *set, s32 owner) {
    s32 i;

    set->owner = owner;
    AudioWorld_InitializeListLink(&set->free);
    Audio_InitializeVoiceRecord(&set->freeHeader, owner, -1);
    AudioWorld_InitializeListLink(&set->active);
    Audio_InitializeVoiceRecord(&set->activeHeader, owner, -1);
    for (i = 0; i < 32; i++) {
        AudioWorld_InitializePoolVoice(&set->voices[i], owner);
        AudioWorld_InsertLinkAfter(set->active.prev, &set->voices[i].link);
    }
}

/**
 * Queues the voice record of a slot as a positioned pending sound.
 *
 * @behavior Does nothing when the slot is busy. Otherwise moves an unused node to the pending list by priority, holding a copy of the 204-byte record with the handle and position, then resets the selection fields even when no node was free.
 * @param manager Pending sound pool.
 * @param index Voice slot, 16 at the caller.
 * @param owner Voice handle given to the node.
 * @param position Sound position.
 */
void AudioWorld_StartSpatialVoice(ChannelSet *manager, s32 index, s32 owner, CVector3 *position) {
    Voice *entry;
    AudioPrioritizedSoundNode *node;
    AudioPrioritizedSoundNode *at;
    AudioPrioritizedSoundNode *first;
    s32 priority;

    entry = &((GameAudioContext *)manager->owner)->pool.voices[index];
    if (entry->releasePending != 0) {
        return;
    }
    first = (AudioPrioritizedSoundNode *)manager->active.prev;
    if (first != (AudioPrioritizedSoundNode *)&manager->active) {
        first->prev->next = first->next;
        first->next->prev = first->prev;
        node = first;
        Libc_CopyBytes(&node->voice, entry, 204);
        node->voice.clearedBeforePosition = owner;
        node->voice.position.x = position->x;
        node->voice.position.y = position->y;
        node->voice.position.z = position->z;
        node->voice.delayFrames = 0;
        at = (AudioPrioritizedSoundNode *)manager->free.prev;
        priority = node->voice.priority;
        while (at != (AudioPrioritizedSoundNode *)&manager->free) {
            if (at->voice.priority < priority) {
                break;
            }
            at = at->next;
        }
        node->prev = at->prev;
        node->next = at;
        at->prev->next = node;
        at->prev = node;
    }
    ((GameAudioContext *)manager->owner)->pool.voices[16].priority = 0;
    ((GameAudioContext *)manager->owner)->pool.voices[16].channel = -1;
    ((GameAudioContext *)manager->owner)->pool.voices[16].secondaryKey = -1;
    ((GameAudioContext *)manager->owner)->pool.voices[16].primaryKey = -1;
}

/**
 * Discards the pending sounds of one play identifier.
 *
 * @behavior Moves matching nodes from the pending list to the unused list.
 * @param channelSet Pending sound pool.
 * @param soundId Play identifier.
 */
void AudioWorld_RecyclePendingSoundsByIdentifier(ChannelSet *channelSet, s32 soundId) {
    NodeAudioWorldRecyclePendingSoundsByIdentifier *node;
    NodeAudioWorldRecyclePendingSoundsByIdentifier *next;
    NodeAudioWorldRecyclePendingSoundsByIdentifier *end;
    NodeAudioWorldRecyclePendingSoundsByIdentifier *initial_end;
    NodeAudioWorldRecyclePendingSoundsByIdentifier *tail_end;

    node = (NodeAudioWorldRecyclePendingSoundsByIdentifier *)channelSet->free.prev;
    tail_end = (NodeAudioWorldRecyclePendingSoundsByIdentifier *)&channelSet->active;
    initial_end = (NodeAudioWorldRecyclePendingSoundsByIdentifier *)&channelSet->free;
    if (node != initial_end) {
        end = initial_end;
        do {
            next = node->next;
            if (node->value == soundId) {
                node->prev->next = next;
                node->next->prev = node->prev;
                node->prev = (NodeAudioWorldRecyclePendingSoundsByIdentifier *)channelSet->active.next;
                node->next = tail_end;
                ((NodeAudioWorldRecyclePendingSoundsByIdentifier *)channelSet->active.next)->next = node;
                channelSet->active.next = (ListLink *)node;
            }
            node = next;
        } while (node != end);
    }
}

/**
 * Discards pending sounds other than one sound id.
 *
 * @behavior Moves every pending node with another key to the unused list.
 * @param channelOwner Pending sound pool.
 * @param retainedKey Sound id to keep, or -1 to discard all.
 */
void AudioWorld_RecyclePendingSoundsExceptKey(AudioPendingSoundListOwner *channelOwner, s32 retainedKey) {
    NodeAudioWorldRecyclePendingSoundsExceptKey *node;
    NodeAudioWorldRecyclePendingSoundsExceptKey *next;
    node = channelOwner->activeNext;
    while (node != (NodeAudioWorldRecyclePendingSoundsExceptKey *) &channelOwner->activePrev) {
        next = node->next;
        if (retainedKey == -1 || node->voice.soundId != retainedKey) {
            node->prev->next = next;
            node->next->prev = node->prev;
            do { NodeAudioWorldRecyclePendingSoundsExceptKey *tail_ = (channelOwner)->otherPrev; (node)->next = (NodeAudioWorldRecyclePendingSoundsExceptKey *) &(channelOwner)->otherPrev; (node)->prev = tail_; (channelOwner)->otherPrev->next = (node); (channelOwner)->otherPrev = (node); } while (0);
        }
        node = next;
    }
}

/**
 * Discards the pending sounds of a sound id.
 *
 * @behavior Moves matching nodes to the unused list.
 * @param channelOwner Pending sound pool.
 * @param matchingKey Sound id.
 */
void AudioWorld_RecyclePendingSoundsByKey(void *channelOwner, s32 matchingKey)
{
    AudioPendingSoundListOwner *owner = channelOwner;
    NodeAudioWorldRecyclePendingSoundsExceptKey *node = owner->activeNext;
    NodeAudioWorldRecyclePendingSoundsExceptKey *head = (NodeAudioWorldRecyclePendingSoundsExceptKey *)&owner->activePrev;
    NodeAudioWorldRecyclePendingSoundsExceptKey *other = (NodeAudioWorldRecyclePendingSoundsExceptKey *)&owner->otherPrev;

    if (node != head) {
        NodeAudioWorldRecyclePendingSoundsExceptKey *sentinel = head;
        do {
            NodeAudioWorldRecyclePendingSoundsExceptKey *next = node->next;
            if (node->voice.soundId == matchingKey) {
                NodeAudioWorldRecyclePendingSoundsExceptKey *tail;
                node->prev->next = next;
                node->next->prev = node->prev;
                tail = owner->otherPrev;
                node->next = other;
                node->prev = tail;
                owner->otherPrev->next = node;
                owner->otherPrev = node;
            }
            node = next;
        } while (node != sentinel);
    }
}

/**
 * Discards the pending sounds of an owner key.
 *
 * @behavior Moves nodes whose voice owner key matches to the unused list.
 * @param listNode Pending sound pool.
 * @param matchingValue Owner key.
 */
void AudioWorld_RecyclePendingSoundsByTrack(AudioPendingSoundListOwner *listNode, s32 matchingValue) {
    ListNode *node;
    ListNode *next;
    ListNode *sentinel;
    ListNode *loop_sentinel;
    ListNode *append_sentinel;
    ListNode *tail;

    node = (ListNode *)listNode->activeNext;
    sentinel = (ListNode *)&listNode->activePrev;
    append_sentinel = (ListNode *)&listNode->otherPrev;
    if (node != sentinel) {
        loop_sentinel = sentinel;
        do {
            next = node->next;
            if (node->voice.ownerKey == matchingValue) {
                node->prev->next = next;
                node->next->prev = node->prev;
                tail = (ListNode *)listNode->otherPrev;
                node->next = append_sentinel;
                node->prev = tail;
                ((ListNode *)listNode->otherPrev)->next = node;
                listNode->otherPrev = (NodeAudioWorldRecyclePendingSoundsExceptKey *)node;
            }
            node = next;
        } while (node != loop_sentinel);
    }
}

/**
 * Discards the pending sounds whose flags match a mask.
 *
 * @behavior Moves matching nodes from the pending list (the set's free link) to the unused list (its active link).
 * @param set Channel set of the pending sound pool.
 * @param matchingFlags Flag mask.
 */
void AudioWorld_RecyclePendingSoundsByFlags(ChannelSet *set, s32 matchingFlags) {
    AudioPendingFlagsNode *channelCursor;
    AudioPendingFlagsNode *next;
    AudioPendingFlagsNode *sourceSentinel;
    AudioPendingFlagsNode *iterationSentinel;
    AudioPendingFlagsNode *destinationSentinel;

    channelCursor = ((AudioPendingFlagsNode *)&set->free)->next;
    sourceSentinel = (AudioPendingFlagsNode *)&set->free;
    if (channelCursor != sourceSentinel) {
        destinationSentinel = (AudioPendingFlagsNode *)&set->active;
        iterationSentinel = sourceSentinel;
        do {
            next = channelCursor->next;
            if ((channelCursor->flags & matchingFlags) != 0) {
                AudioPendingFlagsNode *prev;

                channelCursor->prev->next = next;
                channelCursor->next->prev = channelCursor->prev;
                prev = ((AudioPendingFlagsNode *)&set->active)->prev;
                channelCursor->next = destinationSentinel;
                channelCursor->prev = prev;
                ((AudioPendingFlagsNode *)&set->active)->prev->next = channelCursor;
                ((AudioPendingFlagsNode *)&set->active)->prev = channelCursor;
            }
            channelCursor = next;
        } while (channelCursor != iterationSentinel);
    }
}

/**
 * Tests whether a sound id is pending.
 *
 * @behavior Walks the pending list; writes nothing.
 * @param channelOwner Pending sound pool.
 * @param wantedKey Sound id.
 * @return 1 when found, otherwise 0.
 */
int AudioWorld_HasPendingSoundWithKey(void *channelOwner, int wantedKey) {
    struct AudioPendingSoundListOwner *owner = channelOwner;
    struct NodeAudioWorldRecyclePendingSoundsExceptKey *node = owner->activeNext;
    void *sentinel = &owner->activePrev;
    if (node != sentinel) {
        do {
            int value = node->voice.soundId;
            node = node->next;
            if (value == wantedKey) {
                return 1;
            }
        } while (node != sentinel);
    }
    return 0;
}

/* K_AUDIOWORLDFLOATCONSTANTWORDS.CPP */



/* AUDIO.CPP */





/* STATINST_DRAWGEOMETRYVARIANT_DATA.CPP */

#if defined(VERSION_DE)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 g_staticObjectResourceSerial; /* next static object resource serial */
    u8 retainedResourceSerialInstructions[12]; /* bytes retained from the ROM that no code reads */
    s32 g_resourceCacheNodeCapacity; /* resource cache node capacity */
    u8 retainedCacheCapacityWords[12]; /* bytes retained from the ROM that no code reads */
    s32 g_resourceHashBucketCount; /* resource hash bucket count */
    u32 g_resourceHashSlotCount; /* resource hash slot count */
    s32 g_resourceHashInitialized; /* nonzero once the resource hash is built */
    u8 zeroHashTail[4]; /* zero bytes after the hash flag */
    u32 g_audioTaskFrameIndex; /* audio frame counter */
    u32 g_audioDmaPendingReadCount; /* sample reads awaiting completion */
    s32 g_audioCommandBufferIndex; /* audio command buffer in use */
    u32 g_audioWorkerEventCount; /* events the audio worker has handled */
    u32 g_audioWorkerElapsedTicks; /* ticks the audio worker spent */
    s32 g_audioCacheEntryAllocCount; /* audio cache entries allocated */
    u8 retainedResourceStateWords[8]; /* bytes retained from the ROM that no code reads */
    s32 g_audioContextInitialized; /* nonzero once the audio context is ready */
} g_statinstDrawGeometryVariant __attribute__((aligned(4))) = {
    3670016,
    { 0x3c, 0x1, 0x80, 0xd, 0x0, 0x22, 0x8, 0x21, 0xac, 0x30, 0x43, 0x70 },
    1024,
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x43, 0x10, 0x25 },
    0,
    0x0,
    0,
    { 0x0, 0x0, 0x0, 0x0 },
    0x0,
    0x0,
    0,
    0x0,
    0x0,
    0,
    { 0x0, 0x0, 0x12, 0xc0, 0x0, 0x0, 0x0, 0xa0 },
    0
};
typedef char g_statinstDrawGeometryVariantWordsSizeCheck[(sizeof(g_statinstDrawGeometryVariant) == 84) ? 1 : -1];
#endif

/* G_OVERLAYSSEVENSCALEFACTORWORDS_US.CPP */
#if defined(VERSION_DE)

/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 sectionCount; /* number of effect sections */
    s32 delayLength; /* delay line length in samples */
    s32 sections[48]; /* eight words per effect section */
} g_overlayssevenscalefactorwordsUs __attribute__((aligned(4))) = {
    6,
    4800,
    { 160, 944, 9830, -9830, 2815, 0, 0, 16383, 416, 768, 13107, -13107, 0, 0, 0, 0, 784, 912, 19660, -19660, 0, 0, 0, 0, 1664, 2864, 13107, -13107, 2719, 0, 0, 16383, 1984, 2496, 14107, -14107, 0, 0, 0, 0, 64, 4592, 19384, 0, 20479, 0, 0, 21759 }
};
typedef char g_overlayssevenscalefactorwordsUsSizeCheck[(sizeof(g_overlayssevenscalefactorwordsUs) == 200) ? 1 : -1];
#endif
#if defined(VERSION_EU)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 sectionCount; /* number of effect sections */
    s32 delayLength; /* delay line length in samples */
    s32 sections[48]; /* eight words per effect section */
} g_overlayssevenscalefactorwordsUs __attribute__((aligned(4))) = {
    6,
    4800,
    { 160, 944, 9830, -9830, 2815, 0, 0, 16383, 416, 768, 13107, -13107, 0, 0, 0, 0, 784, 912, 19660, -19660, 0, 0, 0, 0, 1664, 2864, 13107, -13107, 2719, 0, 0, 16383, 1984, 2496, 14107, -14107, 0, 0, 0, 0, 64, 4592, 19384, 0, 20479, 0, 0, 21759 }
};
typedef char g_overlayssevenscalefactorwordsUsSizeCheck[(sizeof(g_overlayssevenscalefactorwordsUs) == 200) ? 1 : -1];
#endif
#if defined(VERSION_EU_X)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 sectionCount; /* number of effect sections */
    s32 delayLength; /* delay line length in samples */
    s32 sections[48]; /* eight words per effect section */
} g_overlayssevenscalefactorwordsUs __attribute__((aligned(4))) = {
    6,
    4800,
    { 160, 944, 9830, -9830, 2815, 0, 0, 16383, 416, 768, 13107, -13107, 0, 0, 0, 0, 784, 912, 19660, -19660, 0, 0, 0, 0, 1664, 2864, 13107, -13107, 2719, 0, 0, 16383, 1984, 2496, 14107, -14107, 0, 0, 0, 0, 64, 4592, 19384, 0, 20479, 0, 0, 21759 }
};
typedef char g_overlayssevenscalefactorwordsUsSizeCheck[(sizeof(g_overlayssevenscalefactorwordsUs) == 200) ? 1 : -1];
#endif
#if defined(VERSION_US)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 sectionCount; /* number of effect sections */
    s32 delayLength; /* delay line length in samples */
    s32 sections[48]; /* eight words per effect section */
} g_overlayssevenscalefactorwordsUs __attribute__((aligned(4))) = {
    6,
    4800,
    { 160, 944, 9830, -9830, 2815, 0, 0, 16383, 416, 768, 13107, -13107, 0, 0, 0, 0, 784, 912, 19660, -19660, 0, 0, 0, 0, 1664, 2864, 13107, -13107, 2719, 0, 0, 16383, 1984, 2496, 14107, -14107, 0, 0, 0, 0, 64, 4592, 19384, 0, 20479, 0, 0, 21759 }
};
typedef char g_overlayssevenscalefactorwordsUsSizeCheck[(sizeof(g_overlayssevenscalefactorwordsUs) == 200) ? 1 : -1];
#endif
#if defined(VERSION_US_REV1)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 sectionCount; /* number of effect sections */
    s32 delayLength; /* delay line length in samples */
    s32 sections[48]; /* eight words per effect section */
} g_overlayssevenscalefactorwordsUs __attribute__((aligned(4))) = {
    6,
    4800,
    { 160, 944, 9830, -9830, 2815, 0, 0, 16383, 416, 768, 13107, -13107, 0, 0, 0, 0, 784, 912, 19660, -19660, 0, 0, 0, 0, 1664, 2864, 13107, -13107, 2719, 0, 0, 16383, 1984, 2496, 14107, -14107, 0, 0, 0, 0, 64, 4592, 19384, 0, 20479, 0, 0, 21759 }
};
typedef char g_overlayssevenscalefactorwordsUsSizeCheck[(sizeof(g_overlayssevenscalefactorwordsUs) == 200) ? 1 : -1];
#endif

/* STATINST_ADVANCERESOURCEKEY_DATA_RESOURCES.CPP */

#if defined(VERSION_EU)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 g_staticObjectResourceSerial; /* next static object resource serial */
    u8 retainedRyanTracyText[12]; /* bytes retained from the ROM that no code reads */
    s32 g_resourceCacheNodeCapacity; /* resource cache node capacity */
    u8 retainedOmlanskyText[12]; /* bytes retained from the ROM that no code reads */
    s32 g_resourceHashBucketCount; /* resource hash bucket count */
    u32 g_resourceHashSlotCount; /* resource hash slot count */
    s32 g_resourceHashInitialized; /* nonzero once the resource hash is built */
    u8 zeroHashTail[4]; /* zero bytes after the hash flag */
    u32 g_audioTaskFrameIndex; /* audio frame counter */
    u32 g_audioDmaPendingReadCount; /* sample reads awaiting completion */
    s32 g_audioCommandBufferIndex; /* audio command buffer in use */
    u32 g_audioWorkerEventCount; /* events the audio worker has handled */
    u32 g_audioWorkerElapsedTicks; /* ticks the audio worker spent */
    s32 g_audioCacheEntryAllocCount; /* audio cache entries allocated */
    u8 retainedSpaceText[8]; /* bytes retained from the ROM that no code reads */
    s32 g_audioContextInitialized; /* nonzero once the audio context is ready */
} g_staticObjectResourceStateWords_eu __attribute__((aligned(4))) = {
    3670016,
    { 0x52, 0x59, 0x41, 0x4e, 0x20, 0x54, 0x52, 0x41, 0x43, 0x59, 0x0, 0x0 },
    1024,
    { 0x20, 0x4f, 0x4d, 0x4c, 0x41, 0x4e, 0x53, 0x4b, 0x59, 0x0, 0x0, 0x0 },
    0,
    0x0,
    0,
    { 0x0, 0x0, 0x0, 0x0 },
    0x0,
    0x0,
    0,
    0x0,
    0x0,
    0,
    { 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20 },
    0
};
typedef char g_staticObjectResourceStateWords_euSizeCheck[(sizeof(g_staticObjectResourceStateWords_eu) == 84) ? 1 : -1];
#endif

/* STATINST_DRAWGEOMETRYVARIANT_DATA.CPP */


#if defined(VERSION_EU_X)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 g_staticObjectResourceSerial; /* next static object resource serial */
    u8 retainedResourceSerialFloatWords[12]; /* bytes retained from the ROM that no code reads */
    s32 g_resourceCacheNodeCapacity; /* resource cache node capacity */
    u8 retainedCacheCapacityFloatWords[12]; /* bytes retained from the ROM that no code reads */
    s32 g_resourceHashBucketCount; /* resource hash bucket count */
    u32 g_resourceHashSlotCount; /* resource hash slot count */
    s32 g_resourceHashInitialized; /* nonzero once the resource hash is built */
    u8 retainedHashSizeFloatWord[4]; /* bytes retained from the ROM that no code reads */
    u32 g_audioTaskFrameIndex; /* audio frame counter */
    u32 g_audioDmaPendingReadCount; /* sample reads awaiting completion */
    s32 g_audioCommandBufferIndex; /* audio command buffer in use */
    u32 g_audioWorkerEventCount; /* events the audio worker has handled */
    u32 g_audioWorkerElapsedTicks; /* ticks the audio worker spent */
    s32 g_audioCacheEntryAllocCount; /* audio cache entries allocated */
    u8 retainedResourceStateFloatWords[8]; /* bytes retained from the ROM that no code reads */
    s32 g_audioContextInitialized; /* nonzero once the audio context is ready */
} g_statinstDrawGeometryVariantTable_eu_x __attribute__((aligned(4))) = {
    3670016,
    { 0x3f, 0xb1, 0x26, 0x5e, 0x3f, 0xb1, 0x5, 0xc4, 0x3f, 0xb0, 0xe5, 0x28 },
    1024,
    { 0x3f, 0xb0, 0xa3, 0xed, 0x3f, 0xb0, 0x83, 0x4c, 0x3f, 0xb0, 0x62, 0xaa },
    0,
    0x0,
    0,
    { 0x3f, 0xaf, 0xe0, 0x12 },
    0x0,
    0x0,
    0,
    0x0,
    0x0,
    0,
    { 0x3f, 0xae, 0xfb, 0x47, 0x3f, 0xae, 0xda, 0x91 },
    0
};
typedef char g_statinstDrawGeometryVariantTable_eu_xSizeCheck[
    (sizeof(g_statinstDrawGeometryVariantTable_eu_x) == 84) ? 1 : -1];
#endif

/* STATINST_ADVANCERESOURCEKEY_DATA.CPP */


#if defined(VERSION_US)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 g_staticObjectResourceSerial; /* next static object resource serial */
    u8 retainedSfxTagWords[12]; /* bytes retained from the ROM that no code reads */
    s32 g_resourceCacheNodeCapacity; /* resource cache node capacity */
    u8 retainedChamberTagText[12]; /* bytes retained from the ROM that no code reads */
    s32 g_resourceHashBucketCount; /* resource hash bucket count */
    u32 g_resourceHashSlotCount; /* resource hash slot count */
    s32 g_resourceHashInitialized; /* nonzero once the resource hash is built */
    u8 retainedHashWords[4]; /* bytes retained from the ROM that no code reads */
    u32 g_audioTaskFrameIndex; /* audio frame counter */
    u32 g_audioDmaPendingReadCount; /* sample reads awaiting completion */
    s32 g_audioCommandBufferIndex; /* audio command buffer in use */
    u32 g_audioWorkerEventCount; /* events the audio worker has handled */
    u32 g_audioWorkerElapsedTicks; /* ticks the audio worker spent */
    s32 g_audioCacheEntryAllocCount; /* audio cache entries allocated */
    u8 retainedHissTagText[8]; /* bytes retained from the ROM that no code reads */
    s32 g_audioContextInitialized; /* nonzero once the audio context is ready */
} g_statinstAdvanceResourceKeyDataWords __attribute__((aligned(4))) = {
    3670016,
    { 0xa, 0x0, 0x4, 0x0, 0x0, 0x0, 0x1b, 0x53, 0x46, 0x58, 0x5f, 0x53 },
    1024,
    { 0x55, 0x4e, 0x5f, 0x43, 0x48, 0x41, 0x4d, 0x42, 0x45, 0x52, 0x5f, 0x48 },
    0,
    0x0,
    0,
    { 0x0, 0x10, 0x0, 0xb },
    0x0,
    0x0,
    0,
    0x0,
    0x0,
    0,
    { 0x52, 0x5f, 0x48, 0x49, 0x53, 0x53, 0x54, 0x0 },
    0
};
typedef char g_statinstAdvanceResourceKeyDataWordsSizeCheck[
    (sizeof(g_statinstAdvanceResourceKeyDataWords) == 84) ? 1 : -1];
#endif

/* STATINST_ADVANCERESOURCEKEY_DATA.CPP */

#if defined(VERSION_US_REV1)
/**
 * Retained data block of this translation unit.
 *
 * @behavior Lays out the bytes the original build stores at this address for this version.
 */
struct {
    s32 g_staticObjectResourceSerial; /* next static object resource serial */
    u8 retainedResourceSerialFloatWords[12]; /* bytes retained from the ROM that no code reads */
    s32 g_resourceCacheNodeCapacity; /* resource cache node capacity */
    u8 retainedCacheCapacityFloatWords[12]; /* bytes retained from the ROM that no code reads */
    s32 g_resourceHashBucketCount; /* resource hash bucket count */
    u32 g_resourceHashSlotCount; /* resource hash slot count */
    s32 g_resourceHashInitialized; /* nonzero once the resource hash is built */
    u8 retainedHashSizeFloatWord[4]; /* bytes retained from the ROM that no code reads */
    u32 g_audioTaskFrameIndex; /* audio frame counter */
    u32 g_audioDmaPendingReadCount; /* sample reads awaiting completion */
    s32 g_audioCommandBufferIndex; /* audio command buffer in use */
    u32 g_audioWorkerEventCount; /* events the audio worker has handled */
    u32 g_audioWorkerElapsedTicks; /* ticks the audio worker spent */
    s32 g_audioCacheEntryAllocCount; /* audio cache entries allocated */
    u8 retainedResourceStateFloatWords[8]; /* bytes retained from the ROM that no code reads */
    s32 g_audioContextInitialized; /* nonzero once the audio context is ready */
} g_statinstAdvanceResourceKeyWritable __attribute__((aligned(4))) = {
    3670016,
    { 0x3f, 0xb1, 0xa8, 0xb6, 0x3f, 0xb1, 0x88, 0x23, 0x3f, 0xb1, 0x67, 0x8d },
    1024,
    { 0x3f, 0xb1, 0x26, 0x5e, 0x3f, 0xb1, 0x5, 0xc4, 0x3f, 0xb0, 0xe5, 0x28 },
    0,
    0x0,
    0,
    { 0x3f, 0xb0, 0x62, 0xaa },
    0x0,
    0x0,
    0,
    0x0,
    0x0,
    0,
    { 0x3f, 0xaf, 0x7e, 0xe, 0x3f, 0xaf, 0x5d, 0x5f },
    0
};
typedef char g_statinstAdvanceResourceKeyWritableWordsSizeCheck[(sizeof(g_statinstAdvanceResourceKeyWritable) == 84) ? 1 : -1];
#endif

/* LOOKUPPANVALUE.CPP */
#if defined(VERSION_US_REV1)

/* Bytes the original holds up to the next 16-byte object boundary; no instruction reads them. */
unsigned int g_lookupPanValueStaleFloat[1] = {
    0x3FA8AFC2,
};
#endif

/* Retained data for this translation unit. */

const double k_AudioChooseweightedsoundvariant[1] = {
    4294967296.0,
};

const float k_AudioChooseweightedsoundvariantConstants[2] = {
    1.0f, 4.0e+01f,
};

const float k_audioWorldFloatConstant[2] = {
    0.003921569f, 1.0f,
};

const float g_sound_UpdateAudioContextConstant[1] = {
    0.003921569f,
};

const float g_audio_PlayPositionedSoundWithScaleConstant[1] = {
    1.0f,
};

/**
 * Links a channel node at the front of a doubly linked list.
 *
 * @behavior Points the node at the old head and back at the head slot, updates the old head and stores the node in the slot.
 * @param listHead Slot holding the first node; MUST NOT be empty.
 * @param channelLink Node to insert.
 * @hazard The old head is written without a null check.
 */
void Audio_InsertChannelLink(void **listHead, ListLink *channelLink) {
    channelLink->next = *listHead;
    channelLink->prev = (ListLink *)listHead;
    ((ListLink *)(*listHead))->prev = channelLink;
    *listHead = channelLink;
}
