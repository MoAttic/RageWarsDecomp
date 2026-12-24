#ifndef COMMON_TRACK_TRANSFORM_KEYS_H
#define COMMON_TRACK_TRANSFORM_KEYS_H
#include "types.h"
#include "Common/vector.h"

struct TrackTransformKey;
typedef struct TrackTransformKey TrackTransformKey;

struct TrackTransformKey;
/**
 * A camera spline node of a track clip.
 * @behavior Keys of one clip MUST be ordered by time.
 */
struct TrackTransformKey {
    /** Point the spline passes through. @behavior Evaluation MUST return it at its time. */
    CVector3 position;
    /** Second derivative of the point. @behavior Evaluation MUST blend with it. */
    CVector3 positionCurve;
    /** Spline parameter of the node. @behavior Evaluation MUST interpolate it. */
    f32 parameter;
    /** Time of the key from the clip start. @behavior The last key MUST give the clip duration. */
    f32 time;
    /** Second derivative of the parameter. @behavior Evaluation MUST blend with it. */
    f32 parameterCurve;
};

struct PositionKey;
typedef struct PositionKey PositionKey;

struct PositionKey;
/**
 * A keyframe with a position or colour triple and a time.
 * @behavior Keys MUST be ordered by time.
 */
struct PositionKey {
    /** First component. @behavior Interpolation MUST blend it. */
    f32 x;
    /** Second component. @behavior Interpolation MUST blend it. */
    f32 y;
    /** Third component. @behavior Interpolation MUST blend it. */
    f32 z;
    f32 pad;
    /** Time of the key. @behavior MUST NOT decrease along the table. */
    f32 time;
};

struct TrackResourceEntry;
typedef struct TrackResourceEntry TrackResourceEntry;

struct TrackResourceEntry;
/**
 * One cinema directory entry with its ids, name and playback settings.
 * @behavior Loading a track MUST copy the whole entry into the track context.
 */
struct TrackResourceEntry {
    /** Variant id. @behavior Requests MUST match it. */
    s32 id0;
    /** Track id. @behavior Requests MUST match it. */
    s32 id4;
    /** Request id of the track. @behavior MUST be stored as the current request. */
    s32 id8;
    /** Playback flags. @behavior Bits 1 and 2 MUST select where the track starts. */
    s32 flags;
    char pad10[0x18 - 0x10];
    /** Name of the track. @behavior Requests by name MUST compare it. */
    char name[0x20];
    /** Time scale of the track. @behavior Playback MUST multiply by it. */
    f32 scaleA0;
    /** Aspect ratio of the letterbox. @behavior MUST be greater than zero. */
    f32 aspectRatio;
    /** Two playback settings. @behavior Cinema queries MUST return them. */
    u32 settings[2];
    /** Last word of the entry. @behavior The cinema MUST return it unchanged. */
    u32 unknown48;
};
#endif
