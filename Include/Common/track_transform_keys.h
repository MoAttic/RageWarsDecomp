#ifndef COMMON_TRACK_TRANSFORM_KEYS_H
#define COMMON_TRACK_TRANSFORM_KEYS_H
#include "types.h"

struct TrackTransformKey;
typedef struct TrackTransformKey TrackTransformKey;

struct TrackTransformKey;
/**
 * @behavior Transform keyframe of a track exposing the key time at offset 0x1C.
 */
struct TrackTransformKey {
    char pad0[0x1C];
    f32 time;
    char pad20[4];
};

struct PositionKey;
typedef struct PositionKey PositionKey;

struct PositionKey;
/**
 * @behavior Position keyframe with x, y and z coordinates, a padding float and a key time.
 */
struct PositionKey {
    f32 x;
    f32 y;
    f32 z;
    f32 pad;
    f32 time;
};

struct TrackResourceEntry;
typedef struct TrackResourceEntry TrackResourceEntry;

struct TrackResourceEntry;
/**
 * @behavior Track resource entry with ids, flags, a scale, an aspect ratio and two setting words copied into the track context.
 */
struct TrackResourceEntry {
    s32 id0;
    s32 id4;
    s32 id8;
    s32 flags;
    char pad10[0x28];
    f32 scaleA0; /* record + 0x38, context + 0xA0 */
    f32 aspectRatio; /* record + 0x3C, context + 0xA4 */
    u32 settings[2]; /* context + 0xA8, + 0xAC */
    u32 unknown48;
};
#endif
