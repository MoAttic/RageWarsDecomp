#ifndef MENU_TRACK_TABLES_H
#define MENU_TRACK_TABLES_H
#include "Common/track_transform_keys.h"
/**
 * A track clip with its key stride and count followed by transform keys.
 * @behavior Provides the transform keys of a camera or object track, which playback steps through.
 */
typedef struct Shared_TrackClip {
    s32 stride, count;
    TrackTransformKey keys[1];
} Shared_TrackClip;
/**
 * A track cue table with its stride and count followed by position keys.
 * @behavior Provides the cue positions of a track, which playback reads to trigger events.
 */
typedef struct Shared_TrackCues {
    s32 stride, count;
    PositionKey cues[1];
} Shared_TrackCues;
/**
 * A track table with its stride and count followed by resource entries.
 * @behavior Lists the resources of a track, which playback looks up by index.
 */
typedef struct Shared_TrackTable {
    s32 stride, count;
    TrackResourceEntry entries[1];
} Shared_TrackTable;
#endif
