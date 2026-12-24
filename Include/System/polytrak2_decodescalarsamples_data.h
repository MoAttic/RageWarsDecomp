#ifndef SYSTEM_POLYTRAK2_DECODESCALARSAMPLES_DATA_H
#define SYSTEM_POLYTRAK2_DECODESCALARSAMPLES_DATA_H
#include "Common/small_records.h"
#include "Common/localdecoderange.h"
#include "Common/runtime_declarations.h"
#include "Common/sharedplayer.h"
#include "Common/level_actor.h"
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
 * @behavior The address MUST be advanced by the range's bit width after each read.
 */
struct LocalDecodeRange {
    u32 bitAddress; /* bit cursor */
    Polytrak2QuantizationRange range; /* bit width and value range */
};
/**
 * Packed curve that is expanded into one float per frame.
 * @behavior The curve MUST be initialized before it is sampled.
 */
struct TrackBitarrayExpandCurveSamples {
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
 * Array decode parameters.
 * @behavior Elements MUST be addressed from the base by the range's bit width.
 */
struct DecodeArray {
    s32 base; /* bit address of element zero */
    Polytrak2QuantizationRange range; /* bit width and value range */
    s32 count; /* number of elements */
};
/**
 * Source of a bit field.
 * @behavior Fields MUST be addressed from the base in steps of the width.
 */
struct BitFieldSource {
    int base; /* bit address of field zero */
    unsigned int width; /* field width in bits */
};
/**
 * Header of a compressed motion section.
 * @behavior Track decoding MUST use the track counts and mode stored here.
 */
struct MotionPackHeader {
    s32 smoothSize; /* smoothing window radius in frames */
    s32 frames; /* frames in the source tracks */
    s32 decompMode; /* track encoding: 0 curve, 1 quantized, 2 raw */
    f32 tolerance; /* value stored into g_motionTrackFrameScale */
    s32 rotations; /* number of rotation tracks */
    s32 translations; /* number of translation tracks */
    f32 newFrameCount; /* frames in the expanded tracks */
    f32 frameStep; /* playback rate of the expanded tracks */
};
/**
 * A word followed by a triple.
 * @behavior Both members MUST be stored together.
 */
struct PolytrakWordAndTripleRecord {
    int wordValue; /* leading word */
    Triple tripleValue; /* three values */
};
/**
 * Level actor that receives root motion and frame events.
 * @behavior Flag 0x08000000 MUST be cleared once the jump to the last frame is handled.
 */
typedef struct RootActor {
    struct LevelActor actor; /* the whole actor record */
} RootActor;
/**
 * Transition record of an animation.
 * @behavior A loop target of 0xFFFF MUST be treated as no loop.
 */
typedef struct RootClip {
    u16 blendFromLength; /* frames blended from the previous animation */
    u16 loopStart; /* loop target frame */
    u16 blendStart; /* first frame of the blend window */
    u16 blendFinish; /* last frame of the blend window */
    f32 rate; /* frames per second */
} RootClip;
/**
 * Angle key section of an animation.
 * @behavior Keys MUST be read at a frame below the clip's frame count.
 */
typedef struct AngleKeys {
    s32 entrySize; /* byte size of one key */
    s32 entryCount; /* number of keys */
    s16 keys[1]; /* one angle per frame */
} AngleKeys;
/**
 * Animation state read to pick the frames of a pose.
 * @behavior Frames MUST NOT be prepared while the handle is not retained.
 */
struct PolytrakScalarSampleMetadata {
    f32 framePosition; /* current frame position */
    s16 current; /* playing animation */
    s16 next; /* requested animation */
    s16 frameCount; /* frames in the animation */
    s8 cycleCompleted; /* nonzero after a full cycle */
    u8 active; /* nonzero while playing */
    s32 loopStart; /* loop target frame; 0xFFFF does not loop */
    s32 ** animationHandle; /* resident resource handle */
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
