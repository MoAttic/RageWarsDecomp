#ifndef ENGINE_AUDIO_SEQUENCER_H
#define ENGINE_AUDIO_SEQUENCER_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/soundvoicepool.h"
#include "Common/heap_arena.h"
#include "Engine/Cache/list.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/music_track_volume.h"
typedef struct MusicStopState MusicStopState;
typedef struct MusicFadeState MusicFadeState;

/**
 * Fade state of a music track.
 *
 * @behavior After an 0x18 byte header it holds the playback state, the fade mode, the current MIDI volume, the
 *    base volume, the requested sequence, the volume, the fade duration and the per frame fade step.
 */
struct MusicFadeState {
    char pad[0x18];
    s32 playbackState;
    s32 fadeMode;
    s32 currentMidiVolume;
    s32 baseVolume;
    s32 requestedSequence;
    f32 volume;
    f32 fadeDuration;
    f32 fadeStep;
};

/**
 * Stop state view of a music track.
 *
 * @behavior Exposes the sequence player at offset 0x14 and the stop sentinel at 0x28.
 */
struct MusicStopState {
    unsigned char padding_0[20];
    s32 sequencePlayer;
    unsigned char padding_18[16];
    s32 stopSentinel;
};

/**
 * Creation parameters of the music sequence player.
 *
 * @behavior Holds the voice and update counts, the kind, the heap context and three value words.
 */
struct AudioParamsD844 {
    s32 count38, count1C;
    u8 kind;
    u8 pad9[3];
    struct AudioHeapD844 *context;
    s32 initOsc, updateOsc, stopOsc;
};

/**
 * State of the music player.
 *
 * @behavior Holds the root, the allocation and player pointers, the mode, flags, timer, index, counter and four
 *    float parameters.
 */
struct AudioStateD844 {
    struct AudioRootD844 *root;
    char pad4[0xC];
    void *allocation;
    void *player;
    s32 mode, flags, unusedBeforeTimer, timer, index, unusedAfterIndex;
    f32 first, second;
    s32 counter;
    f32 third, fourth;
};

extern void Sequencer_SetTrackVolume(void *track, f32 volume);

extern void Sequencer_UpdateTrackVolume(void *trackState);

extern void Sequencer_AttachTrackSequence(struct Track *track);
#endif
