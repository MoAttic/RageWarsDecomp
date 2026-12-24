#ifndef GAME_SOUNDINFO_H
#define GAME_SOUNDINFO_H
#include "Common/stream.h"
#include "types.h"
#include "Common/small_records.h"
typedef struct Curve Curve;
typedef struct Poly Poly;
typedef struct ScalarSampleDecodeState ScalarSampleDecodeState;
typedef struct PackedCurveSegment PackedCurveSegment;
typedef struct ScalarSampleOutput ScalarSampleOutput;

extern int SoundInfo_GetReservedHalf(void *soundDescriptor);

/**
 * Output of a decoded scalar sample.
 * @behavior The decoder writes one float value into the first word of the output.
 */
struct ScalarSampleOutput {
    f32 value;
    s32 pad04;
    s32 pad08;
    s32 pad0C;
};
/**
 * Segment of a packed curve.
 * @behavior The decoder reads the bit width, base value, value range, bit stream and segment position from this record.
 */
struct PackedCurveSegment {
    s32 valueBitWidth;
    f32 baseValue;
    f32 valueRange;
    u32 bitStreamAddress;
    u8 pad10[0x24 - 0x10];
    s32 segmentStartSample;
    s32 segmentIndex;
    s32 segmentCount;
};
/**
 * State of the scalar sample decoder.
 * @behavior The decoder keeps its quantization range, bit stream and bit widths in this state.
 */
struct ScalarSampleDecodeState {
    Polytrak2QuantizationRange quantization;
    s32 unused;
    u32 stream;
    s32 first_bits;
    s32 second_bits;
};
/**
 * Cubic polynomial segment of a curve.
 * @behavior A curve segment is evaluated from the four coefficients over the given duration.
 */
struct Poly {
    float a;
    float b;
    float c;
    float d;
    u32 duration;
};
/**
 * Curve of packed samples and polynomial segments.
 * @behavior The curve reads its bit width, base, range, bit stream, polynomial coefficients and segment position from this record.
 */
struct Curve {
    s32 valueBitWidth;
    f32 baseValue;
    f32 valueRange;
    s32 bitStreamAddress;
    f32 constantCoefficient;
    f32 linearCoefficient;
    f32 quadraticCoefficient;
    f32 cubicCoefficient;
    u32 segmentSampleCount;
    s32 segmentStartSample;
    s32 segmentIndex;
};
/**
 * Animation track with its length and rate.
 * @behavior Animation code reads the length and the rate of a track through this layout.
 */
typedef struct AnimTrack {
    /* 0x00 */ char pad0[0x18];
    /* 0x18 */ f32 length;
    /* 0x1C */ f32 rate;
} AnimTrack;
/**
 * Reference to an animation.
 * @behavior Animation code reads the id, frame, count, flags, span and data of the reference through this layout.
 */
typedef struct AnimRef {
    /* 0x00 */ char pad0[4];
    /* 0x04 */ u16 id;
    /* 0x06 */ u16 frame;
    /* 0x08 */ u16 count;
    /* 0x0A */ u8 flags[2];
    /* 0x0C */ u32 span;
    /* 0x10 */ void **data;
} AnimRef;
/**
 * Position and rotation key of an animation.
 * @behavior Animation code reads the position and rotation indices of one key from this record.
 */
typedef struct AnimKeyEntry {
    s16 position, rotation;
} AnimKeyEntry;
/**
 * Table of animation keys.
 * @behavior Animation code reads the key entries after the two reserved words.
 */
typedef struct AnimKeyTable {
    s32 unusedHeadWord, unusedBeforeEntries;
    AnimKeyEntry entries[1];
} AnimKeyTable;

/**
 * Key indices of an animation.
 * @behavior Animation code reads the position and rotation indices from this layout.
 */
typedef struct KeyIndex {
    /* 0x00 */ char pad0[8];
    /* 0x08 */ s16 position;
    /* 0x0A */ s16 rotation;
} KeyIndex;
/**
 * Table of pose values.
 * @behavior Animation code reads the stride and four pose values from this layout.
 */
typedef struct PoseTable {
    s32 stride;
    char pad4[4];
    s16 pad8[2];
    s16 value[4];
} PoseTable;
#endif
