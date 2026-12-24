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
 * One four component frame seen from the component being decoded.
 * @behavior The decoder MUST write only value and step one whole frame per sample.
 */
struct ScalarSampleOutput {
    f32 value; /* decoded component */
    f32 otherComponents[3]; /* the three following floats of the frame stride */
};
/**
 * Segment of a packed curve.
 * @behavior A segment MUST be decoded before its coefficients are evaluated.
 */
struct PackedCurveSegment {
    s32 valueBitWidth; /* bits per stored control value */
    f32 baseValue; /* value of a zero sample */
    f32 valueRange; /* span covered by a full scale sample */
    u32 bitStreamAddress; /* bit address of the first segment record */
    f32 constantCoefficient; /* cubic term of degree zero */
    f32 linearCoefficient; /* cubic term of degree one */
    f32 quadraticCoefficient; /* cubic term of degree two */
    f32 cubicCoefficient; /* cubic term of degree three */
    u32 segmentSampleCount; /* samples in the current segment */
    s32 segmentStartSample; /* first sample of the current segment */
    s32 segmentIndex; /* current segment */
    s32 segmentCount; /* segments in the curve */
};
/**
 * State of the scalar sample decoder.
 * @behavior The range MUST be read before any sample is unpacked.
 */
struct ScalarSampleDecodeState {
    Polytrak2QuantizationRange quantization; /* bit width, range start and range delta */
    s32 pad0C; /* bytes with no known use */
    u32 stream; /* bit cursor */
    s32 first_bits; /* raw first range end */
    s32 second_bits; /* raw second range end */
};
/**
 * Cubic polynomial segment of a curve.
 * @behavior The value MUST be evaluated as a + bt + ct^2 + dt^3.
 */
struct Poly {
    float a; /* constant term */
    float b; /* linear term */
    float c; /* quadratic term */
    float d; /* cubic term */
    u32 duration; /* samples covered */
};
/**
 * Curve of packed samples and polynomial segments.
 * @behavior Coefficients MUST be reloaded when the segment changes.
 */
struct Curve {
    s32 valueBitWidth; /* bits per stored control value */
    f32 baseValue; /* value of a zero sample */
    f32 valueRange; /* span covered by a full scale sample */
    s32 bitStreamAddress; /* bit address of the first segment record */
    f32 constantCoefficient; /* cubic term of degree zero */
    f32 linearCoefficient; /* cubic term of degree one */
    f32 quadraticCoefficient; /* cubic term of degree two */
    f32 cubicCoefficient; /* cubic term of degree three */
    u32 segmentSampleCount; /* samples in the current segment */
    s32 segmentStartSample; /* first sample of the current segment */
    s32 segmentIndex; /* current segment */
};
/**
 * Playback reference to an animation resource.
 * @behavior The data handle MUST be retained before the sampled fields are used.
 */
typedef struct AnimRef {
    f32 time; /* current frame position */
    u16 id; /* loaded animation id */
    u16 frame; /* requested animation id */
    u16 count; /* frames in the animation */
    u8 flags[2]; /* cycle completed flag, then active flag */
    u32 span; /* loop target frame; 0xFFFF does not loop */
    void **data; /* resident resource handle */
} AnimRef;
/**
 * Track indices of one node.
 * @behavior An index of -1 MUST select the node's initial pose.
 */
typedef struct AnimKeyEntry {
    s16 position, rotation; /* translation and rotation track indices */
} AnimKeyEntry;
/**
 * Per node track index section of an animation.
 * @behavior Entries MUST be indexed by node.
 */
typedef struct AnimKeyTable {
    s32 entrySize; /* byte size of one entry */
    s32 entryCount; /* number of entries */
    AnimKeyEntry entries[1]; /* one entry per node */
} AnimKeyTable;

/**
 * Track index section seen from one entry.
 * @behavior Callers MUST advance the base by the entry stride before reading an index.
 */
typedef struct KeyIndex {
    s32 entrySize; /* byte size of one entry */
    s32 entryCount; /* number of entries */
    s16 position; /* translation track index */
    s16 rotation; /* rotation track index */
} KeyIndex;
#endif
