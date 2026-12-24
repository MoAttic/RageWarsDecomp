#ifndef COMMON_STREAM_H
#define COMMON_STREAM_H
#include "Engine/folded_constants.h"
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"

struct ScalarSampleOutput;
struct ScalarSampleOutput;

struct ScalarSampleOutput;

extern void Polytrak2_DecodeScalarSamples(u32 *stream, struct ScalarSampleOutput *out, s32 count);



struct Stream;
typedef struct Stream Stream;

struct PackedCurveSegment;



extern float g_motionQuantizedRateFallbackScale;






struct PackedCurveSegment;

struct Stream;
/**
 * Decoder state of a packed curve stream.
 * @behavior Seeking MUST reload the coefficients when the segment changes.
 */
struct Stream {
    s32 coefficientBitWidth; /* bits per stored control value */
    f32 baseValue; /* value of a zero sample */
    f32 valueRange; /* span covered by a full scale sample */
    s32 segmentBitAddress; /* bit address of the first segment record */
    float coeff[4]; /* cubic coefficients of the current segment */
    u32 segmentSampleCount; /* samples in the current segment */
    u32 segmentStartSample; /* first sample of the current segment */
    s32 segmentIndex; /* current segment */
};

struct ScalarSampleDecodeState;

struct Curve;




extern float g_motionQuantizedRatePeriodThreshold;

extern double g_trackSectionUnsignedConversionBias;



struct ScalarSampleDecodeState;

struct Poly;

struct Poly;

struct Curve;



/* Frame counts of the loaded motion, read by the stream decoder. */
extern s32 g_motionTrackSourceFrameCount;
extern s32 g_motionTrackRotationFrameCount;
#endif
