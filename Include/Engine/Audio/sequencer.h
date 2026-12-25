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
typedef struct MusicFadeState MusicFadeState;

/**
 * Music track as the fade out call names it.
 *
 * @behavior Wraps the track record, so a fade out changes the playback state, fade flags, volumes and fade step
 *    of the track itself.
 */
struct MusicFadeState {
    Track track; /* the music track */
};

/**
 * Music track as the player initialization names it.
 *
 * @behavior Wraps the track record that initialization fills with its player, sequence object and default gains.
 */
struct AudioStateD844 {
    Track track; /* the music track */
};

extern s32 Audio_LoadMusicSequence(struct Track *state, s32 index);

extern void Audio_StopMusic(struct Track *track);

extern void *Sequencer_SelectTrackSequence(struct Track *state, s32 index);

extern void Sequencer_SetTrackVolume(void *track, f32 volume);

extern void Sequencer_UpdateTrackVolume(void *trackState);

extern void Sequencer_AttachTrackSequence(struct Track *track);
#endif
