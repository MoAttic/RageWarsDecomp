#ifndef AUDIO_SONG_PLAYER_VIEWS_H
#define AUDIO_SONG_PLAYER_VIEWS_H
#include "types.h"
typedef struct DialogPlaybackPlayer DialogPlaybackPlayer;
typedef struct DialogGroupPlayer DialogGroupPlayer;
typedef struct SongHeader SongHeader;
/**
 * Tempo and volume of a song.
 * @behavior A song starts at the tempo and volume this header holds.
 */
struct SongHeader {
    u32 tempo; /* tempo in hundredths of the playback scale */
    u16 volume; /* effect send of the song */
};
/**
 * Dialog player as group requests and stops use it.
 * @behavior Dialog group playback reads and writes the bank, request, state, group, song, speed, pan and sound id through this layout.
 */
struct DialogGroupPlayer {
    struct BankAudioStartDialogGroup *bank; /* audio context with the dialog group table */
    s32 request; /* serial of the newest request */
    s32 state; /* playback state, 0 idle to 3 playing */
    s32 group; /* requested group, -1 for none */
    s32 song; /* picked song */
    s32 speed; /* volume of the sound before the tempo scale */
    s32 pan; /* pan of the sound, 64 center */
    s32 soundId; /* allocated sound, passed to the sound player as 16 bits */
};
/**
 * Dialog player as the playback update uses it.
 * @behavior Dialog playback reads and writes the bank, state, group, song, speed, pan, sound id, tempo scale and effect mix through this layout.
 */
struct DialogPlaybackPlayer {
    struct GameAudioContext *bank; /* owning audio context */
    s32 request; /* serial of the newest request */
    u32 state; /* playback state, 0 idle to 3 playing */
    s32 group; /* pending group, -1 for none */
    s32 song; /* song to play */
    s32 speed; /* volume of the sound before the tempo scale */
    s32 pan; /* pan of the sound, 64 center */
    s32 soundId; /* allocated sound, passed to the sound player as 16 bits */
    f32 tempoScale; /* volume factor from the song tempo */
    f32 volume; /* effect send of the song */
};
#endif
