#ifndef SYSTEM_POLYTRAK2_DECODESCALARSAMPLES_DATA_H
#define SYSTEM_POLYTRAK2_DECODESCALARSAMPLES_DATA_H
#include "Common/small_records.h"
#include "Common/localdecoderange.h"
#include "Common/runtime_declarations.h"
#include "Common/sharedplayer.h"
typedef struct PolytrakScalarSampleMetadata PolytrakScalarSampleMetadata;
typedef struct PolytrakWordAndTripleRecord PolytrakWordAndTripleRecord;
typedef struct MotionPackHeader MotionPackHeader;
typedef struct BitFieldSource BitFieldSource;
typedef struct DecodeArray DecodeArray;
typedef struct TrackBitarrayExpandCurveSamples TrackBitarrayExpandCurveSamples;
typedef struct LocalDecodeRange LocalDecodeRange;
struct BitFieldSource;
struct DecodeArray;
struct PolytrakWordAndTripleRecord;
/**
 * Bit address and quantization range of a decode.
 * @behavior The scalar decoder reads the bit address and the range from this record.
 */
struct LocalDecodeRange {
    u32 bitAddress;
    Polytrak2QuantizationRange range;
};
/**
 * Track fields used to expand curve samples.
 * @behavior The curve expansion reads the keys and the stride through this layout.
 */
struct TrackBitarrayExpandCurveSamples {
    s32 keys;
    char pad4[0x2C - 4];
    s32 stride;
};
/**
 * Array decode parameters.
 * @behavior The decoder reads the base, the range and the count from this record.
 */
struct DecodeArray {
    s32 base;
    Polytrak2QuantizationRange range;
    s32 count; /* 0x10 */
};
/**
 * Source of a bit field.
 * @behavior The decoder reads the base and the width of the field from this record.
 */
struct BitFieldSource {
    int base;
    unsigned int width;
};
/**
 * Header of a motion pack.
 * @behavior The motion decoder reads the header's values and counts through this layout.
 */
struct MotionPackHeader {
    s32 x;
    s32 pad4;
    s32 z;
    f32 f0C;
    s32 n10;
    s32 n14;
};
/**
 * A word followed by a triple.
 * @behavior The decoder reads a word and a triple of values through this layout.
 */
struct PolytrakWordAndTripleRecord {
    int wordValue;
    char pad0[0x4 - 0x0 - sizeof(int)];
    Triple tripleValue;
};
/**
 * Root actor flags.
 * @behavior The motion decoder reads the flags of the root actor through this layout.
 */
typedef struct RootActor { char pad0[0x100]; u32 flags; } RootActor;
/**
 * Clip of a root animation.
 * @behavior The motion decoder reads the count, loop start and rate of the clip from this record.
 */
typedef struct RootClip { u16 count,loopStart; char pad4[4]; f32 rate; } RootClip;
/**
 * Angle keys of an animation.
 * @behavior The motion decoder reads the angle keys after the eight byte header.
 */
typedef struct AngleKeys { char header[8]; s16 keys[1]; } AngleKeys;
/**
 * Metadata of the scalar samples of an animation.
 * @behavior The decoder reads the frame position, the frame count, the loop start and the animation handle from this record.
 */
struct PolytrakScalarSampleMetadata {
    f32 framePosition;
    char pad4[0x4];
    s16 frameCount;
    char padA[0x2];
    s32 loopStart;
    s32 ** animationHandle;
};
extern void Polytrak2_InitializeQuantizedArray(struct DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
extern int Polytrak2_GetPackedHighBitsSetElement(struct BitFieldSource *packedArray, int elementIndex);
extern f32 Polytrak2_GetQuantizedArrayElement(struct DecodeArray *packedArray, s32 elementIndex);
extern int Polytrak2_GetUnsignedArrayElement(struct BitFieldSource *packedArray, int elementIndex);
extern void Polytrak2_WriteQuantizedFloatAtAddress(s32 bitAddress, Polytrak2QuantizationRange range, f32 sourceValue);
extern void Polytrak2_InitializeHighBitsSetArray(struct DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
extern void Polytrak2_StoreWordAndTriple(struct PolytrakWordAndTripleRecord *destination, int wordValue, Triple tripleValue);
extern f32 Polytrak2_ReadQuantizedFloatAtAddress(s32 bitAddress, Polytrak2QuantizationRange range);
extern void Polytrak2_InitializeUnsignedArray(struct DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
#endif
