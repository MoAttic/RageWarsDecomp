#include "System/polytrak2_interpolatejointquaternion.h"
#include "Render/rangenode.h"
#include "Engine/Anim/BitArray.h"
#include "Polytrak2/polytrak2_evaluateanimationcurve.h"
#include "Engine/Anim/compressed_motion.h"
#include "Engine/session.h"

/* BITARRAY.CPP */

const float g_motionTranslationQuantizationScale[1] = {
    -2e+03f,
};

/**
 * Decodes one packed animation curve into one float per frame, spaced for four-component records.
 *
 * @behavior Initializes a packed curve from the bit cursor and samples it at every whole frame, writing each
 *    value to every fourth float of the output. Then stores into the cursor the bit address past the curve's
 *    segment records, segment count times (four value widths plus six) bits. Depends on the motion decode
 *    globals that select the range encoding.
 * @param stream Address of the bit cursor of the curve, advanced past the curve on return.
 * @param out Output floats, written with a stride of four floats.
 * @param frames Number of frames to sample, from frame 0.
 */
void Bitarray_ExpandCurveSamples(char **stream, f32 *out, s32 frames)
{
    TrackBitarrayExpandCurveSamples track;
    char *cursor;
    s32 i;

    cursor = *stream;
    Polytrak2_InitializePackedCurve(&track, &cursor);
    for (i = 0; i < frames; i++) {
        *out = Polytrak2_SampleAnimationCurve(&track, i, 0, 0);
        out += 4;
    }
    cursor += track.segmentCount * (track.valueBitWidth * 4 + 6);
    *stream = cursor;
}

/**
 * Decodes an uncompressed track of 32-bit floats into the first component of quaternion records.
 *
 * @behavior Reads 32 bits per sample through the bit cursor, advancing it, and stores each word unchanged as
 *    the float at the start of consecutive records.
 * @param bitCursor Address of the bit cursor word, passed as an integer.
 * @param sampleRecords Output records, one float written per record.
 * @param sampleCount Number of samples to read.
 */
void Bitarray_ReadStridedFloatSamples(s32 bitCursor, CQuatern *sampleRecords, s32 sampleCount) {
    s32 rawSampleBits;
    s32 sampleIndex;

    for (sampleIndex = 0; sampleIndex < sampleCount; sampleIndex++) {
        rawSampleBits = Polytrak2_ReadBitsAndAdvance(bitCursor, 32);
        *(f32 *)&sampleRecords[sampleIndex] = *(f32 *)&rawSampleBits;
    }
}

/**
 * Expands the translation and rotation tracks of a compressed motion pack into sampled form.
 *
 * @behavior Sets the motion decode globals (mode, value range and frame scale) and decodes pack section 1 as
 *    three-channel translation tracks ranged -2000 to 2000. If that succeeds, it decodes section 2 as
 *    four-channel rotation tracks with the rotation range. The track decoder is chosen per game version.
 * @param sourceMotionPack Compressed motion pack; section 0 holds the header.
 * @param destinationMotionPack Pack whose sections 1 and 2 receive the decoded samples.
 * @return 1 when both sections decoded, otherwise 0.
 */
s32 Bitarray_ExpandMotionPack(void *sourceMotionPack, void *destinationMotionPack) {
    MotionPackHeader *sourceHeader;
    void *sourceTranslationSection;
    void *sourceRotationSection;
    void *destinationTranslationSection;
    void *destinationRotationSection;
    s32 decodeEnabled;

    sourceHeader = SetN64_GetPackSection(sourceMotionPack, 0);
    sourceTranslationSection = SetN64_GetPackSection(sourceMotionPack, 1);
    sourceRotationSection = SetN64_GetPackSection(sourceMotionPack, 2);
    destinationTranslationSection = SetN64_GetPackSection(destinationMotionPack, 1);
    destinationRotationSection = SetN64_GetPackSection(destinationMotionPack, 2);

    decodeEnabled = 1;
    g_motionTrackDecodeTranslation = decodeEnabled;
    g_motionTrackDecodeRotation = 0;
    g_motionTrackDecodeRangeStart = g_motionTranslationQuantizationScale[0];
    g_motionTrackDecodeRangeEnd = (2000.0f);
    g_motionTrackFrameScale = sourceHeader->tolerance;
    if (
#if defined(VERSION_EU)
Polytrak2_DecodeTrackSectionsEu
#elif defined(VERSION_EU_X)
Polytrak2_DecodeTrackSectionsEuX
#elif defined(VERSION_US)
Polytrak2_DecodeAndSmoothSampleTracks
#elif defined(VERSION_US_REV1)
Polytrak2_ExpandAnimationTracks
#else
Polytrak2_DecodeTrackSections
#endif
(sourceTranslationSection, destinationTranslationSection, sourceHeader->translations, 3, sourceHeader->smoothSize, sourceHeader->decompMode) == 0) {
        return 0;
    }
    g_motionTrackDecodeTranslation = 0;
    g_motionTrackDecodeRotation = decodeEnabled;
    g_motionTrackDecodeRangeStart = g_motionRotationQuantizationScale[0];
    g_motionTrackDecodeRangeEnd = g_motionRotationDecodeLimit;
    g_motionTrackFrameScale = sourceHeader->tolerance;
    return
#if defined(VERSION_EU)
Polytrak2_DecodeTrackSectionsEu
#elif defined(VERSION_EU_X)
Polytrak2_DecodeTrackSectionsEuX
#elif defined(VERSION_US)
Polytrak2_DecodeAndSmoothSampleTracks
#elif defined(VERSION_US_REV1)
Polytrak2_ExpandAnimationTracks
#else
Polytrak2_DecodeTrackSections
#endif
(sourceRotationSection, destinationRotationSection, sourceHeader->rotations, 4, sourceHeader->smoothSize, sourceHeader->decompMode) != 0;
}

/**
 * Gets where the segment records of a compressed curve begin in its bit stream.
 *
 * @behavior Reads the segment bit address field of the stream. No side effects.
 * @param object Stream record of a compressed curve.
 * @return The segment bit address.
 */
int Bitarray_GetCurveBitAddress(char *object) {
    Stream *stream = (void *)object;
    return stream->segmentBitAddress;
}

/**
 * Moves a compressed curve stream to the segment that contains a sample.
 *
 * @behavior Does nothing when the sample is inside the active segment. Otherwise it walks the six-bit sample
 *    counts of the segment records, restarting from the first segment when the sample lies before the active
 *    one. On reaching the holding segment, if its index differs from the active one, it stores the new start
 *    sample and index and decodes that cubic segment.
 * @param compressedCurve Curve stream to reposition.
 * @param sampleIndex Sample index that the curve must cover. The caller MUST keep it within the curve.
 * @hazard The walk has no segment count check: a sample past the last segment reads beyond the stream and can
 *    overrun the 64-entry local count array.
 */
void Bitarray_SeekCurveSegment(Stream *compressedCurve, u32 sampleIndex) {
    u32 segmentSampleCounts[64];
    s32 segmentSampleCount;
    s32 segmentBitOffset;
    s32 firstSegmentBitAddress;
    s32 segmentBitStride;
    s32 segmentBitCursor;
    s32 segmentIndex;
    u32 *sampleCountCursor;
    u32 sampleCount;
    u32 activeSegmentStart;
    u32 segmentEndSample;
    u32 segmentStartSample;

    segmentBitStride = (compressedCurve->coefficientBitWidth * 4) + 6;
    activeSegmentStart = compressedCurve->segmentStartSample;
    if (sampleIndex < activeSegmentStart || sampleIndex >= activeSegmentStart + compressedCurve->segmentSampleCount) {
        segmentIndex = compressedCurve->segmentIndex;
        segmentStartSample = activeSegmentStart;
        segmentEndSample = segmentStartSample + compressedCurve->segmentSampleCount;
        segmentBitCursor = compressedCurve->segmentBitAddress;
        firstSegmentBitAddress=segmentBitCursor;
        segmentBitCursor += segmentIndex * segmentBitStride;
        if(sampleIndex < activeSegmentStart) {
            segmentBitCursor=firstSegmentBitAddress;segmentIndex=0;segmentStartSample=0;
            segmentEndSample=Polytrak2_ReadBitsAtAddress(segmentBitCursor,6);
        }
        for (;;) {
            segmentBitCursor += segmentBitStride;
            if(sampleIndex>=segmentStartSample && sampleIndex<segmentEndSample) {
                if(segmentIndex!=compressedCurve->segmentIndex) {
                    compressedCurve->segmentStartSample=segmentStartSample;compressedCurve->segmentIndex=segmentIndex;Polytrak2_DecodeCubicSegment(compressedCurve);
                }
                break;
            }
            segmentIndex++;
            segmentStartSample=segmentEndSample;
            segmentSampleCounts[segmentIndex]=Polytrak2_ReadBitsAtAddress(segmentBitCursor,6);
            segmentEndSample+=segmentSampleCounts[segmentIndex];
        }
    }
}

/**
 * Computes how many bits quantize the unit range within an error bound.
 *
 * @behavior Returns zero when the error is 0.5 or more. Otherwise the level count is 1 / (2 * error) + 1 and it
 *    returns the smallest bit count whose power of two reaches it. A negative error also gives zero.
 * @param quantizationError Largest allowed error on a 0 to 1 value. MUST NOT be zero.
 * @return The bit count.
 * @hazard A zero error makes the level count infinite and the loop never ends.
 */
s32 Bitarray_GetQuantizationBitCount(f32 quantizationError)
{
  unsigned long long unitConstantIndex;
  f32 requiredLevels;
  s32 bitCount;
  bitCount = 0;
  unitConstantIndex = 1;
  requiredLevels = quantizationError;
  requiredLevels = (g_motionQuantizationRangeAndUnit[unitConstantIndex] / (2.0f * requiredLevels)) + g_motionQuantizationRangeAndUnit[unitConstantIndex];
  if (g_motionQuantizationRangeAndUnit[0] <= quantizationError)
  {
    return 0;
  }
  if (g_motionQuantizationRangeAndUnit[unitConstantIndex] < requiredLevels)
  {
    do
    {
      bitCount += 1;
    }
    while (((f32) (1 << bitCount)) < requiredLevels);
  }
  return bitCount;
}

/**
 * Evaluates a cubic polynomial whose float coefficients are passed as raw words.
 *
 * @behavior Reinterprets each coefficient word as a float and returns constant plus linear times t plus
 *    quadratic times t squared plus cubic times t cubed. No side effects.
 * @param constantBits Constant coefficient as float bits.
 * @param linearBits Linear coefficient as float bits.
 * @param quadraticBits Quadratic coefficient as float bits.
 * @param cubicBits Cubic coefficient as float bits.
 * @param polynomialDegree Ignored.
 * @param sampleTime Time at which to evaluate.
 * @return The polynomial value.
 */
f32 Bitarray_EvaluateCubicPolynomial(s32 constantBits, s32 linearBits, s32 quadraticBits, s32 cubicBits, s32 polynomialDegree, f32 sampleTime) {
    f32 bits = *(f32 *)&constantBits;
    f32 linearCoefficient = *(f32 *)&linearBits;
    f32 quadraticCoefficient = *(f32 *)&quadraticBits;
    f32 cubicCoefficient = *(f32 *)&cubicBits;
    return bits + (linearCoefficient * sampleTime) + (quadraticCoefficient * sampleTime * sampleTime) + (cubicCoefficient * sampleTime * sampleTime * sampleTime);
}

/**
 * Gets the position of an absolute bit index within its 32-bit word.
 *
 * @behavior Masks the value with 0x1F. No side effects.
 * @param value Absolute bit index.
 * @return The bit offset, 0 to 31.
 */
unsigned int Bitarray_GetWordBitOffset(unsigned int value) {
    return value & 0x1F;
}

/**
 * Computes the rounded-up base 2 logarithm of a value, the bits needed to index that many choices.
 *
 * @behavior Scans all 32 bits. A value with two or more set bits gives the highest set index plus one; a power
 *    of two gives its exponent; 0 and 1 give 0. No side effects.
 * @param value Number of choices, read as a bit pattern.
 * @return The bit count, 0 to 32.
 */
u32 Bitarray_GetRequiredBitCount(s32 value) {
    u32 setBitCount;
    u32 highestSetBit;
    u32 bitIndex;

    setBitCount = 0;
    highestSetBit = 0;
    bitIndex = 0;
    do {
        if (value & (u32)(1 << bitIndex)) {
            setBitCount += 1;
            highestSetBit = bitIndex;
        }
        bitIndex += 1;
    } while (bitIndex < 32U);
    if (setBitCount >= 2U) {
        return highestSetBit + 1;
    }
    return highestSetBit;
}

const float g_motionRotationQuantizationScale[2] = {
    -1.0f, 1.0f,
};

const float g_motionQuantizationRangeAndUnit[2] = {
    0.5f, 1.0f,
};
