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
    u32 tempo;
    u16 volume;
};
/**
 * Player state of a dialog group.
 * @behavior Dialog group playback reads and writes the bank, request, state, group, song, speed, volume and id through this layout.
 */
struct DialogGroupPlayer {
    struct BankAudioStartDialogGroup *bank;
    s32 request;
    s32 state;
    s32 group;
    s32 song;
    s32 speed;
    s32 volume;
    char pad1C[2];
    s16 id;
};
/**
 * Player state of a dialog playback.
 * @behavior Dialog playback reads and writes the bank, state, loop, song, speed, priority, id, tempo scale and volume through this layout.
 */
struct DialogPlaybackPlayer {
    struct GameAudioContext *bank;
    char pad4[4];
    u32 state;
    s32 loop;
    s32 song;
    s32 speed;
    char pad18[3];
    u8 priority;
    char pad1C[2];
    s16 id;
    f32 tempoScale;
    f32 volume;
};
#endif
