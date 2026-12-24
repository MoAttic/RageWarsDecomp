#include "Engine/Anim/BitArray.h"
#include "Game/soundinfo.h"
#include "Common/packed_callback_symbols.h"
#include "System/polytrak2_interpolatejointquaternion.h"
#include "Engine/Anim/compressed_motion.h"
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#include "LIBC.H"
#include "Engine/session.h"
#include "Engine/cache.h"
#include "Engine/Cinema/cinema.h"
#include "Engine/folded_constants.h"
#include "Engine/ppdecom.h"

/* POLYTRAK2_SAMPLEROTATIONTRACK.CPP */

/**
 * Converts an unsigned word to a float.
 *
 * @behavior Converts the word as signed and adds the bias when its top bit is set.
 * @param value Word to convert.
 * @param bias Address of the 2 to the 32 constant.
 * @return The unsigned value as a float.
 */
static __inline__ f32 unsignedFloat(u32 value,const f64 *bias) {
    f64 result=(f64)(s32)value;
    if((s32)value<0) result+=*bias;
    return (f32)result;
}


/**
 * Samples a translation track of an animation at a time.
 *
 * @behavior A key of -1 copies the constant vector of the index. Otherwise it scales time by the track rate and blends the two surrounding frames of three floats; a frame at or past the length is replaced by the loop span frame (span 0xFFFF counts as 0).
 * @param anim Animation reference holding the resource.
 * @param index Bone or track index into the key table.
 * @param time Animation time, multiplied by the track rate.
 * @param out Receives the sampled vector.
 */
void Polytrak2_SampleVectorTrack(AnimRef *anim, s32 index, f32 time, CVector3 *out) {
    void *root;
    void *tracks;
    MotionPackHeader *track;
    f32 length;
    f32 rate;
    f32 position;
    f32 frac;
    f32 *frames;
    f32 *dest;
    s32 key;
    s32 first;
    s32 second;
    u32 span;
    s32 i;

    root = *anim->data;
    tracks = SetN64_GetPackSection(root, 5);
    track = SetN64_GetPackSection(tracks, 0);
    { AnimKeyTable *keys=SetN64_GetPackSection(root,1); key=keys->entries[index].position; }
    rate = track->frameStep;
    length = track->newFrameCount;
    position = time * rate;
    if (key == -1) {
        u8 *table = SetN64_GetPackSection(root, 2);

        s32 offset = index * *(s32 *)table + 8;
        void *sample=table+offset;
        CVector3 *vec=sample;

        *out=*vec;
    } else {
        frames = SetN64_GetPackSection(SetN64_GetPackSection(tracks, 1), key);
        frac = (position >= 0.0f) ? position-(s32)position : (f32)(s32)position==position ? position-(s32)position : position-((s32)position-1);
        dest=&out->x;
        span = anim->span;
        if (span == 0xFFFF) {
            span = 0;
        }
        first = position >= 0.0f ? (s32)position : (s32)position - ((f32)(s32)position != position);
        if (length <= (f32)first) {
            if (unsignedFloat(span,&g_rotationTrackLowerKeySpanTestBias)*rate <= 0.0f) {
            first = (s32)(unsignedFloat(span,&g_rotationTrackLowerKeySpanIndexBias)*rate);
        } else {
            f32 integer = (f32)(s32)(unsignedFloat(span,&g_rotationTrackLowerKeyWrappedIntegerSpanBias)*rate);
            f32 value = unsignedFloat(span,&g_rotationTrackLowerKeyWrappedValueSpanBias)*rate;
            first = (integer != value);
            first += (s32)(unsignedFloat(span,&g_rotationTrackLowerKeyWrappedSpanBias)*rate);
        }
            }
        second=first+1;
        if (length <= (f32)second) {
            if (unsignedFloat(span,&g_rotationTrackUpperKeySpanTestBias)*rate <= 0.0f) {
            second = (s32)(unsignedFloat(span,&g_rotationTrackUpperKeySpanIndexBias)*rate);
        } else {
            f32 integer = (f32)(s32)(unsignedFloat(span,&g_rotationTrackUpperKeyWrappedIntegerSpanBias)*rate);
            f32 value = unsignedFloat(span,&g_rotationTrackUpperKeyWrappedValueSpanBias)*rate;
            second = (integer != value);
            second += (s32)(unsignedFloat(span,&g_rotationTrackUpperKeyWrappedSpanBias)*rate);
        }
        }
        for (i = 0; i < 3; i++) {
            dest[i] = (g_rotationTrackInterpolationUnit - frac) * frames[first * 4 + i] + frac * frames[second * 4 + i];
        }
    }
}

/**
 * Samples a rotation track of an animation at a time.
 *
 * @behavior A key of -1 scales the stored 16 bit quaternion of the index. Otherwise it scales time by the track rate and interpolates the arc between two frames. Past the end, frames wrap to 0 for span 0xFFFF, else frames near the length move to the loop span.
 * @param anim Animation reference holding the resource.
 * @param index Bone or track index into the key table.
 * @param time Animation time, multiplied by the track rate.
 * @param out Receives the quaternion.
 */
void Polytrak2_SampleRotationTrack(AnimRef *anim, s32 index, f32 time, CQuatern *out) {
    void *root;
    void *tracks;
    MotionPackHeader *track;
    f32 length;
    f32 rate;
    s32 key;
    s32 first;
    s32 second;
    CQuatern *frames;
    s32 base;

    root = *anim->data;
    tracks = SetN64_GetPackSection((s32 *)root, 5);
    track = (MotionPackHeader *)SetN64_GetPackSection((s32 *)tracks, 0);
    {
        u8 *keys = (u8 *)SetN64_GetPackSection((s32 *)root, 1);
        base = index * 4;
        keys += base;
        key = ((KeyIndex *)keys)->rotation;
    }
    rate = track->frameStep;
    length = track->newFrameCount;
    time *= rate;
    if (key == -1) {
        u8 *table = SetN64_GetPackSection((s32 *)root, 2);
        s32 offset = index * *(s32 *)table + 8;
        s16 *entry = (s16 *)(table + offset);
        f32 scale = g_rotationTrackQuantizedComponentScale;

        out->x = entry[6] * scale;
        out->y = entry[7] * scale;
        out->z = entry[8] * scale;
        out->w = entry[9] * scale;
    } else {
        frames = (CQuatern *)SetN64_GetPackSection((s32 *)SetN64_GetPackSection((s32 *)tracks, 2), key);
        if (anim->span == 0xFFFF) {
            first = (time >= 0.0f ? (s32)time : (s32)time - ((f32)(s32)time != time));
            if (length <= (f32)first) {
                first = 0;
            }
            second = first + 1;
            if (length <= (f32)second) {
                second = 0;
            }
        } else {
            first = (time >= 0.0f ? (s32)time : (s32)time - ((f32)(s32)time != time));
            if (length - g_rotationTrackLowerKeyFrameEndBias[0] <= (f32)first) {
                if ((unsignedFloat(anim->span,&g_rotationTrackLowerKeyEndSpanTestBias)*rate) <= 0.0f) first = (s32)(unsignedFloat(anim->span,&g_rotationTrackLowerKeyEndSpanIndexBias)*rate);
                else {
                    f32 integer = (f32)(s32)(unsignedFloat(anim->span,&g_rotationTrackLowerKeyEndWrappedIntegerSpanBias)*rate);
                    f32 value = unsignedFloat(anim->span,&g_rotationTrackLowerKeyEndWrappedValueSpanBias)*rate;
                    first = (integer != value);
                    first += (s32)(unsignedFloat(anim->span,&g_rotationTrackLowerKeyEndWrappedSpanBias)*rate);
                }
            }
            second = first + 1;
            if (length - g_rotationTrackUpperKeyFrameEndBias <= (f32)second) {
                if ((unsignedFloat(anim->span,&g_rotationTrackUpperKeyEndSpanTestBias)*rate) <= 0.0f) second = (s32)(unsignedFloat(anim->span,&g_rotationTrackUpperKeyEndSpanIndexBias)*rate);
                else {
                    f32 integer = (f32)(s32)(unsignedFloat(anim->span,&g_rotationTrackUpperKeyEndWrappedIntegerSpanBias)*rate);
                    f32 value = unsignedFloat(anim->span,&g_rotationTrackUpperKeyEndWrappedValueSpanBias)*rate;
                    second = (integer != value);
                    second += (s32)(unsignedFloat(anim->span,&g_rotationTrackUpperKeyEndWrappedSpanBias)*rate);
                }
            }
        }
        Graphu64_InterpolateQuaternionArc(out, time - (f32)(time >= 0.0f ? (s32)time : (s32)time - ((f32)(s32)time != time)), frames + first, frames + second);
    }
}

/**
 * Decodes a run of quantized scalar samples from a bit stream.
 *
 * @behavior Reads the range ends (raw floats when g_motionTrackDecodeTranslation is set, else 6 bit values mapped into the decode range) and a 6 bit width, then stores count values, one per 16 byte record. Writes the advanced cursor back.
 * @param stream Bit cursor, advanced past the samples.
 * @param out First output record.
 * @param count Number of samples.
 */
void Polytrak2_DecodeScalarSamples(u32 *stream, ScalarSampleOutput *out, s32 count) {
    ScalarSampleDecodeState decode;
    f32 first;
    f32 second;
    s32 i;
    f64 converted;

    decode.stream = *stream;
    if (g_motionTrackDecodeTranslation != 0) {
        decode.first_bits = Polytrak2_ReadBitsAndAdvance(&decode.stream, 32);
        decode.second_bits = Polytrak2_ReadBitsAndAdvance(&decode.stream, 32);
        first = *(f32 *)&decode.first_bits;
        second = *(f32 *)&decode.second_bits;
    } else {
        decode.first_bits = Polytrak2_ReadBitsAndAdvance(&decode.stream, 6);
        decode.second_bits = Polytrak2_ReadBitsAndAdvance(&decode.stream, 6);
        converted = (f64)decode.first_bits;
        if (decode.first_bits < 0) {
            converted += (*(const double *)g_sampleTrackUnsignedConversionBias);
        }
        first = Polytrak2_UnpackUnitValue((f32)converted, 6);
        converted = (f64)decode.second_bits;
        if (decode.second_bits < 0) {
            converted += g_trackSectionUnsignedConversionBias;
        }
        second = Polytrak2_UnpackUnitValue((f32)converted, 6);
        first = Polytrak2_ScaleToRange(first, g_motionTrackDecodeRangeStart, g_motionTrackDecodeRangeEnd);
        second = Polytrak2_ScaleToRange(second, g_motionTrackDecodeRangeStart, g_motionTrackDecodeRangeEnd);
    }
    decode.quantization.start = first;
    decode.quantization.delta = second - first;
    decode.quantization.value = Polytrak2_ReadBitsAndAdvance(&decode.stream, 6);
    i = 0;
    if (count > 0) {
        do {
            out->value = Polytrak2_ReadQuantizedFloatAndAdvance(&decode.stream, decode.quantization);
            i++;
            out++;
        } while (i < count);
    }
    *stream = decode.stream;
}

#if defined(VERSION_US)


/**
 * Decodes every track of an animation section into a sample table (US build).
 *
 * @behavior Writes the track count and 16 byte per frame offsets, then decodes each channel from the bit stream after skipping 31 bits. Four channel tracks get a circular mean over frames -radius to radius when radius is nonzero, then are normalized as quaternions.
 * @param source Byte address of the encoded track data.
 * @param buffer Output sample table; MUST hold tracks sections of g_motionTrackRotationFrameCount records.
 * @param tracks Number of tracks.
 * @param channels Floats decoded per record, 3 for translation or 4 for rotation.
 * @param radius Smoothing window radius in frames; used only with four channels.
 * @param encoding 0 packed curve, 1 quantized scalar, 2 raw float.
 * @return Always 1.
 * @hazard An encoding outside 0 to 2 calls a null decoder.
 */
s32 Polytrak2_DecodeAndSmoothSampleTracks(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding) {
    void (*decode)(void *, void *, s32) = 0;
    s32 stream[2];
    s32 *cursor;
    s32 i, index, j, offset, frames;
    f32 *out;
    f32 total, weight;
    switch (encoding) {
    case 0:
        decode = (void (*)(void *, void *, s32))Bitarray_ExpandCurveSamples_AddressUs;
        break;
    case 1:
        decode = (void (*)(void *, void *, s32))Polytrak2_DecodeScalarSamples_AddressUs;
        break;
    case 2:
        decode = (void (*)(void *, void *, s32))Bitarray_ReadStridedFloatSamples_AddressUs;
        break;
    }
    buffer->count = tracks;
    buffer->offsets[0] = (tracks * 4 + 15) & ~7;
    for (index = 1; index <= tracks; index++) {
        buffer->offsets[index] = 0xDEADBEEF;
    }
    for (i = 0; i < tracks; i++) {
        for (index = 0; index <= buffer->count && (u32)buffer->offsets[index] != 0xDEADBEEF; index++) {
        }
        index--;
        buffer->offsets[index + 1] = buffer->offsets[index] + g_motionTrackRotationFrameCount * 16;
    }
    stream[0] = Polytrak2_ByteAddressToBitAddress(source);
    i = 0;
    if (tracks > 0) {
        cursor = stream;
        do {
            f32 *values = (f32 *)SetN64_GetPackSection(buffer, i);
            j = 0;
            if (channels > 0) {
                out = values;
                do {
                    Polytrak2_ReadBitsAndAdvance((u32 *)cursor, 31);
                    decode(cursor, out, g_motionTrackSourceFrameCount);
                    out += 1;
                    j++;
                } while (j < channels);
            }
            i++;
        } while (i < tracks);
    }
    for (i = 0; i < tracks; i++) {
        s32 component;
        f32 *values;
        values = (f32 *)SetN64_GetPackSection(buffer, i);
        if (channels == 4 && radius != 0) {
            for (component = 0; component < channels; component++) {
                frames = g_motionTrackRotationFrameCount;
                for (j = 0; j < frames; j++) {
                    total = 0;
                    weight = 0;
                    for (offset = -radius; offset <= radius; offset++) {
                        total += values[((j + offset + frames) % frames) * 4 + component];
                        weight += 1.0f;
                    }
                    values[j * 4 + component] = total / weight;
                }
            }
        }
    }
    if (channels == 4) {
        for (j = 0; j < tracks; j++) {
            f32 *values = (f32 *)SetN64_GetPackSection(buffer, j);
            i = 0;
            if (g_motionTrackRotationFrameCount > 0) {
                out = values;
                do {
                    Graphu64_NormalizeQuaternion(out);
                    out += 4;
                } while (++i < g_motionTrackRotationFrameCount);
            }
        }
    }
    return 1;
}
#endif

#if defined(VERSION_EU_X)


/**
 * Decodes every track of an animation section into a sample table (EU-X build).
 *
 * @behavior Writes the track count and 16 byte per frame offsets, then decodes each channel from the bit stream after skipping 31 bits. Four channel tracks get a circular mean over frames -radius to radius when radius is nonzero, then are normalized as quaternions.
 * @param source Byte address of the encoded track data.
 * @param buffer Output sample table; MUST hold tracks sections of g_motionTrackRotationFrameCount records.
 * @param tracks Number of tracks.
 * @param channels Floats decoded per record, 3 for translation or 4 for rotation.
 * @param radius Smoothing window radius in frames; used only with four channels.
 * @param encoding 0 packed curve, 1 quantized scalar, 2 raw float.
 * @return Always 1.
 * @hazard An encoding outside 0 to 2 calls a null decoder.
 */
s32 Polytrak2_DecodeTrackSectionsEuX(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding) {
    void (*decode)(void *, void *, s32) = 0;
    s32 stream[2];
    s32 *cursor;
    s32 i, index, j, offset, frames;
    f32 *out;
    f32 total, weight;
    switch (encoding) {
    case 0:
        decode = (void (*)(void *, void *, s32))Bitarray_ExpandCurveSamples_AddressEuX;
        break;
    case 1:
        decode = (void (*)(void *, void *, s32))Polytrak2_DecodeScalarSamples_AddressEuX;
        break;
    case 2:
        decode = (void (*)(void *, void *, s32))Bitarray_ReadStridedFloatSamples_AddressEuX;
        break;
    }
    buffer->count = tracks;
    buffer->offsets[0] = (tracks * 4 + 15) & ~7;
    for (index = 1; index <= tracks; index++) {
        buffer->offsets[index] = 0xDEADBEEF;
    }
    for (i = 0; i < tracks; i++) {
        for (index = 0; index <= buffer->count && (u32)buffer->offsets[index] != 0xDEADBEEF; index++) {
        }
        index--;
        buffer->offsets[index + 1] = buffer->offsets[index] + g_motionTrackRotationFrameCount * 16;
    }
    stream[0] = Polytrak2_ByteAddressToBitAddress(source);
    i = 0;
    if (tracks > 0) {
        cursor = stream;
        do {
            f32 *values = (f32 *)SetN64_GetPackSection(buffer, i);
            j = 0;
            if (channels > 0) {
                out = values;
                do {
                    Polytrak2_ReadBitsAndAdvance((u32 *)cursor, 31);
                    decode(cursor, out, g_motionTrackSourceFrameCount);
                    out += 1;
                    j++;
                } while (j < channels);
            }
            i++;
        } while (i < tracks);
    }
    for (i = 0; i < tracks; i++) {
        s32 component;
        f32 *values;
        values = (f32 *)SetN64_GetPackSection(buffer, i);
        if (channels == 4 && radius != 0) {
            for (component = 0; component < channels; component++) {
                frames = g_motionTrackRotationFrameCount;
                for (j = 0; j < frames; j++) {
                    total = 0;
                    weight = 0;
                    for (offset = -radius; offset <= radius; offset++) {
                        total += values[((j + offset + frames) % frames) * 4 + component];
                        weight += 1.0f;
                    }
                    values[j * 4 + component] = total / weight;
                }
            }
        }
    }
    if (channels == 4) {
        for (j = 0; j < tracks; j++) {
            f32 *values = (f32 *)SetN64_GetPackSection(buffer, j);
            i = 0;
            if (g_motionTrackRotationFrameCount > 0) {
                out = values;
                do {
                    Graphu64_NormalizeQuaternion(out);
                    out += 4;
                } while (++i < g_motionTrackRotationFrameCount);
            }
        }
    }
    return 1;
}
#endif

#if defined(VERSION_EU)


/**
 * Decodes every track of an animation section into a sample table (EU build).
 *
 * @behavior Writes the track count and 16 byte per frame offsets, then decodes each channel from the bit stream after skipping 31 bits. Four channel tracks get a circular mean over frames -radius to radius when radius is nonzero, then are normalized as quaternions.
 * @param source Byte address of the encoded track data.
 * @param buffer Output sample table; MUST hold tracks sections of g_motionTrackRotationFrameCount records.
 * @param tracks Number of tracks.
 * @param channels Floats decoded per record, 3 for translation or 4 for rotation.
 * @param radius Smoothing window radius in frames; used only with four channels.
 * @param encoding 0 packed curve, 1 quantized scalar, 2 raw float.
 * @return Always 1.
 * @hazard An encoding outside 0 to 2 calls a null decoder.
 */
s32 Polytrak2_DecodeTrackSectionsEu(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding) {
    void (*decode)(void *, void *, s32) = 0;
    s32 stream[2];
    s32 *cursor;
    s32 i, index, j, offset, frames;
    f32 *out;
    f32 total, weight;
    switch (encoding) {
    case 0:
        decode = (void (*)(void *, void *, s32))Bitarray_ExpandCurveSamples_AddressEu;
        break;
    case 1:
        decode = (void (*)(void *, void *, s32))Polytrak2_DecodeScalarSamples_AddressEu;
        break;
    case 2:
        decode = (void (*)(void *, void *, s32))Bitarray_ReadStridedFloatSamples_AddressEu;
        break;
    }
    buffer->count = tracks;
    buffer->offsets[0] = (tracks * 4 + 15) & ~7;
    for (index = 1; index <= tracks; index++) {
        buffer->offsets[index] = 0xDEADBEEF;
    }
    for (i = 0; i < tracks; i++) {
        for (index = 0; index <= buffer->count && (u32)buffer->offsets[index] != 0xDEADBEEF; index++) {
        }
        index--;
        buffer->offsets[index + 1] = buffer->offsets[index] + g_motionTrackRotationFrameCount * 16;
    }
    stream[0] = Polytrak2_ByteAddressToBitAddress(source);
    i = 0;
    if (tracks > 0) {
        cursor = stream;
        do {
            f32 *values = (f32 *)SetN64_GetPackSection(buffer, i);
            j = 0;
            if (channels > 0) {
                out = values;
                do {
                    Polytrak2_ReadBitsAndAdvance((u32 *)cursor, 31);
                    decode(cursor, out, g_motionTrackSourceFrameCount);
                    out += 1;
                    j++;
                } while (j < channels);
            }
            i++;
        } while (i < tracks);
    }
    for (i = 0; i < tracks; i++) {
        s32 component;
        f32 *values;
        values = (f32 *)SetN64_GetPackSection(buffer, i);
        if (channels == 4 && radius != 0) {
            for (component = 0; component < channels; component++) {
                frames = g_motionTrackRotationFrameCount;
                for (j = 0; j < frames; j++) {
                    total = 0;
                    weight = 0;
                    for (offset = -radius; offset <= radius; offset++) {
                        total += values[((j + offset + frames) % frames) * 4 + component];
                        weight += 1.0f;
                    }
                    values[j * 4 + component] = total / weight;
                }
            }
        }
    }
    if (channels == 4) {
        for (j = 0; j < tracks; j++) {
            f32 *values = (f32 *)SetN64_GetPackSection(buffer, j);
            i = 0;
            if (g_motionTrackRotationFrameCount > 0) {
                out = values;
                do {
                    Graphu64_NormalizeQuaternion(out);
                    out += 4;
                } while (++i < g_motionTrackRotationFrameCount);
            }
        }
    }
    return 1;
}
#endif

#if defined(VERSION_DE)


/**
 * Decodes every track of an animation section into a sample table (DE build).
 *
 * @behavior Writes the track count and 16 byte per frame offsets, then decodes each channel from the bit stream after skipping 31 bits. Four channel tracks get a circular mean over frames -radius to radius when radius is nonzero, then are normalized as quaternions.
 * @param source Byte address of the encoded track data.
 * @param buffer Output sample table; MUST hold tracks sections of g_motionTrackRotationFrameCount records.
 * @param tracks Number of tracks.
 * @param channels Floats decoded per record, 3 for translation or 4 for rotation.
 * @param radius Smoothing window radius in frames; used only with four channels.
 * @param encoding 0 packed curve, 1 quantized scalar, 2 raw float.
 * @return Always 1.
 * @hazard An encoding outside 0 to 2 calls a null decoder.
 */
s32 Polytrak2_DecodeTrackSections(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding) {
    void (*decode)(void *, void *, s32) = 0;
    s32 stream[2];
    s32 *cursor;
    s32 i, index, j, offset, frames;
    f32 *out;
    f32 total, weight;
    switch (encoding) {
    case 0:
        decode = (void (*)(void *, void *, s32))Bitarray_ExpandCurveSamples_Address;
        break;
    case 1:
        decode = (void (*)(void *, void *, s32))Polytrak2_DecodeScalarSamples_Address;
        break;
    case 2:
        decode = (void (*)(void *, void *, s32))Bitarray_ReadStridedFloatSamples_Address;
        break;
    }
    buffer->count = tracks;
    buffer->offsets[0] = (tracks * 4 + 15) & ~7;
    for (index = 1; index <= tracks; index++) {
        buffer->offsets[index] = 0xDEADBEEF;
    }
    for (i = 0; i < tracks; i++) {
        for (index = 0; index <= buffer->count && (u32)buffer->offsets[index] != 0xDEADBEEF; index++) {
        }
        index--;
        buffer->offsets[index + 1] = buffer->offsets[index] + g_motionTrackRotationFrameCount * 16;
    }
    stream[0] = Polytrak2_ByteAddressToBitAddress(source);
    i = 0;
    if (tracks > 0) {
        cursor = stream;
        do {
            f32 *values = (f32 *)SetN64_GetPackSection(buffer, i);
            j = 0;
            if (channels > 0) {
                out = values;
                do {
                    Polytrak2_ReadBitsAndAdvance((u32 *)cursor, 31);
                    decode(cursor, out, g_motionTrackSourceFrameCount);
                    out += 1;
                    j++;
                } while (j < channels);
            }
            i++;
        } while (i < tracks);
    }
    for (i = 0; i < tracks; i++) {
        s32 component;
        f32 *values;
        values = (f32 *)SetN64_GetPackSection(buffer, i);
        if (channels == 4 && radius != 0) {
            for (component = 0; component < channels; component++) {
                frames = g_motionTrackRotationFrameCount;
                for (j = 0; j < frames; j++) {
                    total = 0;
                    weight = 0;
                    for (offset = -radius; offset <= radius; offset++) {
                        total += values[((j + offset + frames) % frames) * 4 + component];
                        weight += 1.0f;
                    }
                    values[j * 4 + component] = total / weight;
                }
            }
        }
    }
    if (channels == 4) {
        for (j = 0; j < tracks; j++) {
            f32 *values = (f32 *)SetN64_GetPackSection(buffer, j);
            i = 0;
            if (g_motionTrackRotationFrameCount > 0) {
                out = values;
                do {
                    Graphu64_NormalizeQuaternion(out);
                    out += 4;
                } while (++i < g_motionTrackRotationFrameCount);
            }
        }
    }
    return 1;
}
#endif

#if defined(VERSION_US_REV1)


/**
 * Decodes every track of an animation section into a sample table (US rev 1 build).
 *
 * @behavior Writes the track count and 16 byte per frame offsets, then decodes each channel from the bit stream after skipping 31 bits. Four channel tracks get a circular mean over frames -radius to radius when radius is nonzero, then are normalized as quaternions.
 * @param source Byte address of the encoded track data.
 * @param buffer Output sample table; MUST hold tracks sections of g_motionTrackRotationFrameCount records.
 * @param tracks Number of tracks.
 * @param channels Floats decoded per record, 3 for translation or 4 for rotation.
 * @param radius Smoothing window radius in frames; used only with four channels.
 * @param encoding 0 packed curve, 1 quantized scalar, 2 raw float.
 * @return Always 1.
 * @hazard An encoding outside 0 to 2 calls a null decoder.
 */
s32 Polytrak2_ExpandAnimationTracks(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding) {
    void (*decode)(void *, void *, s32) = 0;
    s32 stream[2];
    s32 *cursor;
    s32 i, index, j, offset, frames;
    f32 *out;
    f32 total, weight;
    switch (encoding) {
    case 0:
        decode = (void (*)(void *, void *, s32))Bitarray_ExpandCurveSamples_AddressUsRev1;
        break;
    case 1:
        decode = (void (*)(void *, void *, s32))Polytrak2_DecodeScalarSamples_AddressUsRev1;
        break;
    case 2:
        decode = (void (*)(void *, void *, s32))Bitarray_ReadStridedFloatSamples_AddressUsRev1;
        break;
    }
    buffer->count = tracks;
    buffer->offsets[0] = (tracks * 4 + 15) & ~7;
    for (index = 1; index <= tracks; index++) {
        buffer->offsets[index] = 0xDEADBEEF;
    }
    for (i = 0; i < tracks; i++) {
        for (index = 0; index <= buffer->count && (u32)buffer->offsets[index] != 0xDEADBEEF; index++) {
        }
        index--;
        buffer->offsets[index + 1] = buffer->offsets[index] + g_motionTrackRotationFrameCount * 16;
    }
    stream[0] = Polytrak2_ByteAddressToBitAddress(source);
    i = 0;
    if (tracks > 0) {
        cursor = stream;
        do {
            f32 *values = (f32 *)SetN64_GetPackSection(buffer, i);
            j = 0;
            if (channels > 0) {
                out = values;
                do {
                    Polytrak2_ReadBitsAndAdvance((u32 *)cursor, 31);
                    decode(cursor, out, g_motionTrackSourceFrameCount);
                    out += 1;
                    j++;
                } while (j < channels);
            }
            i++;
        } while (i < tracks);
    }
    for (i = 0; i < tracks; i++) {
        s32 component;
        f32 *values;
        values = (f32 *)SetN64_GetPackSection(buffer, i);
        if (channels == 4 && radius != 0) {
            for (component = 0; component < channels; component++) {
                frames = g_motionTrackRotationFrameCount;
                for (j = 0; j < frames; j++) {
                    total = 0;
                    weight = 0;
                    for (offset = -radius; offset <= radius; offset++) {
                        total += values[((j + offset + frames) % frames) * 4 + component];
                        weight += 1.0f;
                    }
                    values[j * 4 + component] = total / weight;
                }
            }
        }
    }
    if (channels == 4) {
        for (j = 0; j < tracks; j++) {
            f32 *values = (f32 *)SetN64_GetPackSection(buffer, j);
            i = 0;
            if (g_motionTrackRotationFrameCount > 0) {
                out = values;
                do {
                    Graphu64_NormalizeQuaternion(out);
                    out += 4;
                } while (++i < g_motionTrackRotationFrameCount);
            }
        }
    }
    return 1;
}
#endif

/* POLYTRAK2_CHOOSEQUANTIZEDTRACKRATE.CPP */

/**
 * Rounds a float up to a whole number unless it does not exceed the floor.
 *
 * @behavior Truncates values not above the floor and returns the ceiling of the others; no side effects.
 * @param x Value to round.
 * @param floor Limit up to which the value is only truncated.
 * @return The whole number as a float.
 */
static inline f32 round_up(f32 x, f32 floor) {
    s32 i;

    if (x <= floor) {
        return (f32)(s32)x;
    }
    i = (s32)x;
    if ((f32)i == x) {
        return (f32)i;
    }
    return (f32)(i + 1);
}






/**
 * Chooses the rate used to quantize a track.
 *
 * @behavior Computes amount over period times g_motionQuantizedRateScale, rounded up, then retries with the fallback scale; reads the rate globals only.
 * @param amount Quantity to cover.
 * @param period Length it covers.
 * @return g_motionQuantizedRateZero[0] when amount equals it or period is at or below the threshold; else the first rounded ratio below g_motionMinimumQuantizedRate, or amount.
 */
f32 Polytrak2_ChooseQuantizedTrackRate(f32 amount, f32 period) {
    f32 rate;

    rate = 0.0f;
    if (amount == g_motionQuantizedRateZero[0]) {
        return g_motionQuantizedRateZero[0];
    }
    if (period <= g_motionQuantizedRatePeriodThreshold) {
        return g_motionQuantizedRateZero[0];
    }
    rate = round_up(amount / period * g_motionQuantizedRateScale, rate);
    if (rate < g_motionMinimumQuantizedRate) {
        return rate;
    }
    rate = round_up(amount / period * g_motionQuantizedRateFallbackScale, 0.0f);
    if (rate < g_motionMinimumQuantizedRate) {
        return rate;
    }
    return amount;
}

/* POLYTRAK2_REBUILDEXPANDEDANIMATIONRESOURCE.CPP */

/* Resource blocks store a count and relative offsets; empty entries carry
 * the resource builder's DEADBEEF sentinel. */
/**
 * Sectioned resource block.
 * @behavior Offsets MUST be measured from the block start.
 */
typedef struct ResourceBlock {
    s32 count; /* number of sections */
    s32 offset[1]; /* offset of each section */
} ResourceBlock;

/**
 * Resident block of a resource.
 * @behavior The block MUST be replaced through the resource cache.
 */
typedef struct ResourceHandle {
    ResourceBlock *block; /* resident data */
    s32 bytes; /* size of the data */
} ResourceHandle;



/**
 * Starts a resource block with an empty section table.
 *
 * @behavior Stores the count and first offset and writes 0xDEADBEEF into offsets 1 to count.
 * @param block Block to start; MUST hold count + 1 offsets.
 * @param count Number of sections, at least 1.
 * @param bytes Offset of the first section.
 */
static inline void resource_begin(ResourceBlock *block, s32 count, s32 bytes) {
    s32 i = 1;
    s32 *entry = &block->offset[0];
    block->count = count;
    block->offset[0] = bytes;
    do {
        entry[1] = 0xDEADBEEF;
        i++;
        entry++;
    } while (i <= count);
}

/**
 * Reserves the next section of a resource block.
 *
 * @behavior Finds the first 0xDEADBEEF offset and sets it to the previous offset plus the size.
 * @param block Block that owns the section.
 * @param bytes Size of the section.
 * @return Address of the reserved section.
 * @hazard The caller MUST NOT reserve more sections than the block count.
 */
static inline char *resource_reserve(ResourceBlock *block, s32 bytes) {
    s32 count = block->count;
    s32 i = 0;
    s32 *entry;
    s32 sentinel;
    if (count >= 0) {
        sentinel = 0xDEADBEEF;
        entry = &block->count;
loop:
        if (entry[1] != sentinel) {
            i++;
            entry++;
            if (count >= i) goto loop;
        }
    }
    i--;
    block->offset[i+1] = block->offset[i] + bytes;
    return (char *)block + block->offset[i];
}

/**
 * Reserves the next section of a block and fills it from a source.
 *
 * @behavior Reserves the section and copies bytes into it when from is non-null.
 * @param block Block that owns the section.
 * @param from Source bytes, or null to leave the section unwritten.
 * @param bytes Size of the section.
 */
static inline void resource_copy(ResourceBlock *block, void *from, s32 bytes) {
    char *destination = resource_reserve(block, bytes);
    if (from != 0) Libc_CopyBytes(destination, from, bytes);
}

/**
 * Computes the storage of a decoded sample table.
 *
 * @behavior Adds an 8 byte aligned offset table to sixteen bytes per track and frame.
 * @param channels Number of tracks.
 * @param frames Frames per track.
 * @return Size in bytes.
 */
static inline s32 motion_storage(s32 channels, s32 frames) {
    s32 data = channels * 16;
    s32 offsets = (channels * 4 + 15) & ~7;
    return data * frames + offsets;
}

/**
 * Cache load callback that replaces a packed animation resource with a decoded copy.
 *
 * @behavior Unpacks the resource, sets the frame globals and header frame count and step, allocates a new pack and decodes the translation and rotation tracks into its motion section. The handle gets the new block, or null if allocation or decoding fails.
 * @param cacheContext Not used.
 * @param handle Handle of the animation resource.
 * @note The frame step is (frames - 1) / (frames - 1), so it is always 1.
 */
void Polytrak2_RebuildExpandedAnimationResource(s32 cacheContext, ResourceHandle **handle) {
    s32 bytes0, bytes1, bytes2, bytes3, bytes4, bytes5, bytes6;
    s32 fetchedRotationBytes, fetchedTranslationBytes;
    ResourceBlock *source;
    void *section0, *section1, *section2, *section3, *section4;
    s32 rotationBytes, translationBytes;
    void *section6;
    ResourceBlock *motion;
    MotionPackHeader *header;
    ResourceHandle *output;
    ResourceBlock *result;
    ResourceBlock *newMotion;
    MotionPackHeader *newHeader;
    void *rotations, *translations, *newRotations, *newTranslations;
    s32 sourceBytes;
    s32 sourceFrames;
    s32 motionBytes;
    s32 success;
    f32 count;

    if (Ppdecom_UnpackResource((void **)handle, 1)) {
        source = (*handle)->block;
        sourceBytes = (*handle)->bytes;
        section0 = (void *)SetN64_GetSizedPackSection((s32)source, 0, &bytes0);
        section1 = (void *)SetN64_GetSizedPackSection((s32)source, 1, &bytes1);
        section2 = (void *)SetN64_GetSizedPackSection((s32)source, 2, &bytes2);
        section3 = (void *)SetN64_GetSizedPackSection((s32)source, 3, &bytes3);
        section4 = (void *)SetN64_GetSizedPackSection((s32)source, 4, &bytes4);
        motion = (ResourceBlock *)SetN64_GetSizedPackSection((s32)source, 5, &bytes5);
        header = (MotionPackHeader *)SetN64_GetPackSection((s32 *)motion, 0);
        SetN64_GetSizedPackSection((s32)motion, 1, &fetchedRotationBytes);
        SetN64_GetSizedPackSection((s32)motion, 2, &fetchedTranslationBytes);
        section6 = (void *)SetN64_GetSizedPackSection((s32)source, 6, &bytes6);
        SetN64_GetPackSection(section3, 0);
        sourceFrames = header->frames;
        g_motionTrackSourceFrameCount = sourceFrames;
        g_motionTrackRotationFrameCount = sourceFrames;
        header->newFrameCount = (f32)sourceFrames;
        header->frameStep = g_expandedAnimationInitialFrameStep[0];
        if (sourceFrames >= 2) {
            count = (f32)(sourceFrames - 1);
            header->frameStep = count / count;
        }
        rotationBytes = motion_storage(header->translations, g_motionTrackRotationFrameCount);
        translationBytes = motion_storage(header->rotations, g_motionTrackRotationFrameCount);
        motionBytes = translationBytes + rotationBytes + 56;
        output = Cache_AllocResourceBlock(0, handle, sourceBytes - bytes5 + motionBytes + bytes6);
        if (output != 0) {
            result = output->block;
            resource_begin(result, 7, 40);
            resource_copy(result, section0, bytes0);
            resource_copy(result, section1, bytes1);
            resource_copy(result, section2, bytes2);
            resource_copy(result, section3, bytes3);
            resource_copy(result, section4, bytes4);
            newMotion = (ResourceBlock *)resource_reserve(result, motionBytes);
            resource_begin(newMotion, 3, 24);
            resource_copy(newMotion, header, 32);
            resource_reserve(newMotion, rotationBytes);
            resource_reserve(newMotion, translationBytes);
            resource_copy(result, section6, bytes6);
            newHeader = (MotionPackHeader *)SetN64_GetPackSection((s32 *)motion, 0);
            rotations = SetN64_GetPackSection((s32 *)motion, 1);
            translations = SetN64_GetPackSection((s32 *)motion, 2);
            newRotations = SetN64_GetPackSection((s32 *)newMotion, 1);
            newTranslations = SetN64_GetPackSection((s32 *)newMotion, 2);
            g_motionTrackDecodeTranslation = 1;
            g_motionTrackDecodeRotation = 0;
            g_motionTrackDecodeRangeStart = g_expandedTranslationRangeStart;
            g_motionTrackDecodeRangeEnd = g_expandedTranslationRangeEnd;
            g_motionTrackFrameScale = newHeader->tolerance;
            if (Polytrak2_ExpandAnimationTracks(rotations, newRotations, newHeader->translations, 3, newHeader->smoothSize, newHeader->decompMode) == 0) {
                success = 0;
            } else {
                g_motionTrackDecodeTranslation = 0;
                g_motionTrackDecodeRotation = 1;
                g_motionTrackDecodeRangeStart = g_expandedRotationRangeStart;
                g_motionTrackDecodeRangeEnd = g_expandedRotationRangeEnd;
                g_motionTrackFrameScale = newHeader->tolerance;
                success = Polytrak2_ExpandAnimationTracks(translations, newTranslations, newHeader->rotations, 4, newHeader->smoothSize, newHeader->decompMode) != 0;
            }
            if (success == 0) {
                Cache_ReleaseResource(0, output);
                Cache_ReplaceResourceBlock(0, (void **)handle, 0);
            } else {
                goto replace_output;
            }
        } else {
replace_output:
            Cache_ReplaceResourceBlock(0, (void **)handle, output);
        }
    }
}

/**
 * Loads the cubic coefficients of the curve's current segment.
 *
 * @behavior Reads a 6 bit sample count and four values, derives the cubic coefficients, scales them by the value range and sample span and stores them on the curve. A zero value width moves half the range into the base value and zeroes the range.
 * @param compressedCurve Curve whose segmentIndex selects the segment.
 */
void Polytrak2_DecodeCubicSegment(Curve *compressedCurve)
{
  s32 bitCursor;
  int weightedFirstSample;
  f32 halfRange;
  f32 coefficientScale;
  f32 unusedCoefficientScratch;
  f32 cubicCoefficient;
  f32 linearCoefficient;
  f32 constantCoefficient;
  f32 quadraticCoefficient;
  f32 inverseSampleSpan;
  f32 quantizedValueScale;
  f64 sampleCountDouble;
  s32 secondSampleTimes32;
  s32 segmentBitOffset;
  s32 valueBitWidth;
  s32 secondSample;
  s32 firstSample;
  s32 thirdSample;
  u32 segmentSampleCount;
  s32 fourthSample;
  valueBitWidth = compressedCurve->valueBitWidth;
  segmentBitOffset = compressedCurve->segmentIndex * ((valueBitWidth * 4) + 6);
  bitCursor = compressedCurve->bitStreamAddress + segmentBitOffset;
  segmentSampleCount = Polytrak2_ReadBitsAndAdvance(&bitCursor, 6);
  firstSample = Polytrak2_ReadBitsAndAdvance(&bitCursor, valueBitWidth);
  secondSample = Polytrak2_ReadBitsAndAdvance(&bitCursor, valueBitWidth);
  thirdSample = Polytrak2_ReadBitsAndAdvance(&bitCursor, valueBitWidth);
  fourthSample = Polytrak2_ReadBitsAndAdvance(&bitCursor, valueBitWidth);
  constantCoefficient = (f32) firstSample;
  weightedFirstSample=firstSample*21;
  secondSampleTimes32 = secondSample << 5;
  linearCoefficient = (f32) (((secondSampleTimes32 - weightedFirstSample) - (thirdSample * 12)) + fourthSample);
  linearCoefficient *= 0.33333334f;
  quadraticCoefficient = (f32) ((((firstSample * 14) - secondSampleTimes32) + (thirdSample * 20)) - (fourthSample * 2));
  weightedFirstSample = firstSample * 24;
  cubicCoefficient = (f32) ((((secondSample << 6) - weightedFirstSample) - (thirdSample * 48)) + (fourthSample * 8));
  cubicCoefficient *= 0.33333334f;
  if (valueBitWidth != 0)
  {
    quantizedValueScale = compressedCurve->valueRange / ((f32) ((1 << valueBitWidth) - 1));
  }
  else
  {
    halfRange = compressedCurve->valueRange * 0.5f;
    compressedCurve->valueRange = 0.0f;
    quantizedValueScale = compressedCurve->valueRange;
    compressedCurve->baseValue = (f32) (compressedCurve->baseValue + halfRange);
  }
  constantCoefficient *= quantizedValueScale;
  if (segmentSampleCount >= 2U)
  {
    sampleCountDouble = (f64) segmentSampleCount;
    inverseSampleSpan = 1.0f / (((f32) sampleCountDouble) - 1.0f);
  }
  else
  {
    inverseSampleSpan = 1.0f;
  }
  coefficientScale = inverseSampleSpan * quantizedValueScale;
  linearCoefficient *= coefficientScale;
  coefficientScale *= inverseSampleSpan;
  quadraticCoefficient *= coefficientScale;
  coefficientScale *= inverseSampleSpan;
  constantCoefficient += compressedCurve->baseValue;
  cubicCoefficient *= coefficientScale;
  compressedCurve->segmentSampleCount = segmentSampleCount;
  compressedCurve->linearCoefficient = linearCoefficient;
  compressedCurve->constantCoefficient = constantCoefficient;
  compressedCurve->quadraticCoefficient = quadraticCoefficient;
  compressedCurve->cubicCoefficient = cubicCoefficient;
}

/* POLYTRAK2_EVALUATEANIMATIONCURVE.CPP */

/**
 * Moves a curve stream to the segment holding a sample.
 *
 * @behavior Walks the 6 bit sample counts forward from the current segment, or from the first for an earlier sample, and decodes the segment reached.
 * @param compressedCurve Curve stream to move.
 * @param sampleIndex Sample to reach.
 * @hazard There is no check against the segment count; a sample past the curve reads beyond it.
 */
static inline void seek(Stream *compressedCurve, u32 sampleIndex) {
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
            if(sampleIndex>=segmentStartSample && sampleIndex<segmentEndSample) {
                if(segmentIndex!=compressedCurve->segmentIndex) {
                    compressedCurve->segmentStartSample=segmentStartSample;compressedCurve->segmentIndex=segmentIndex;Polytrak2_DecodeCubicSegment(compressedCurve);
                }
                break;
            }
            segmentBitCursor += segmentBitStride;
            segmentIndex++;
            segmentStartSample=segmentEndSample;
            segmentSampleCounts[segmentIndex]=Polytrak2_ReadBitsAtAddress(segmentBitCursor,6);
            segmentEndSample+=segmentSampleCounts[segmentIndex];
        }
    }
}

/**
 * Evaluates a cubic polynomial.
 *
 * @behavior Returns a + bt + ct^2 + dt^3; no side effects.
 * @param p Coefficients from constant to cubic.
 * @param t Parameter.
 * @return The value of the polynomial.
 */
static inline float evaluate(Poly p,float t) { return p.a + p.b*t + p.c*t*t + p.d*t*t*t; }

/**
 * Reads a packed curve header and decodes its first segment.
 *
 * @behavior Reads a 6 bit segment count, the range ends (raw floats in translation mode, else 6 bit values mapped into the decode range) and a 6 bit value width, then decodes segment 0. Writes the cursor, at the first segment, back.
 * @param curve Curve record to fill.
 * @param stream Bit cursor, advanced past the header.
 */
void Polytrak2_InitializePackedCurve(PackedCurveSegment *curve, u32 *stream) {
    u32 bits;
    u32 first;
    u32 second;
    f32 lo;
    f32 hi;

    bits = *stream;
    curve->segmentCount = Polytrak2_ReadBitsAndAdvance(&bits, 6);
    if (g_motionTrackDecodeTranslation != 0) {
        first = Polytrak2_ReadBitsAndAdvance(&bits, 32);
        second = Polytrak2_ReadBitsAndAdvance(&bits, 32);
        lo = *(f32 *)&first;
        hi = *(f32 *)&second;
    } else {
        first = Polytrak2_ReadBitsAndAdvance(&bits, 6);
        second = Polytrak2_ReadBitsAndAdvance(&bits, 6);
        lo = Polytrak2_UnpackUnitValue((f32)first, 6);
        hi = Polytrak2_UnpackUnitValue((f32)second, 6);
        lo = Polytrak2_ScaleToRange(lo, g_motionTrackDecodeRangeStart, g_motionTrackDecodeRangeEnd);
        hi = Polytrak2_ScaleToRange(hi, g_motionTrackDecodeRangeStart, g_motionTrackDecodeRangeEnd);
    }
    curve->baseValue = lo;
    curve->valueRange = hi - lo;
    do {
        curve->valueBitWidth = Polytrak2_ReadBitsAndAdvance(&bits, 6);
        curve->segmentIndex = 0;
        curve->segmentStartSample = 0;
        curve->bitStreamAddress = bits;
        Polytrak2_DecodeCubicSegment(curve);
    } while (0);
    *stream = bits;
}

/**
 * Evaluates a packed curve at a time.
 *
 * @behavior Seeks the segment holding the integer part of the time, updating the stream, and evaluates its cubic at the offset into it.
 * @param stream Packed curve stream.
 * @param time Time in samples, not negative.
 * @return The curve value.
 */
float Polytrak2_EvaluateAnimationCurve(Stream *stream, float time) {
    seek(stream, (u32)time);
    return evaluate(*(Poly *)&stream->coeff[0], time - stream->segmentStartSample);
}

/**
 * Writes a bit field into packed words.
 *
 * @behavior Merges the masked value into the addressed word and the following word.
 * @param value Value to store, cut to the width.
 * @param bitAddress Bit address of the field.
 * @param width Field width in bits, below 32.
 */
inline static void write_bits(u32 value, u32 bitAddress, u32 width)
{
  u32 address;
  s32 shift;
  s32 remaining;
  u32 highMask;
  u32 offset;
  u32 high;
  u32 low;
  u32 lowMask;
  PackedBitPair *words;
  highMask = (1 << width) - 1;
  lowMask = highMask;
  shift = bitAddress & 0x1F;
  offset = shift;
  value &= highMask;
  if (shift == 0)
  {
    low = value;
    highMask = 0;
    high = 0;
  }
  else
  {
    lowMask = highMask << offset;
    remaining = 32 - offset;
    highMask >>= remaining;
    low = value << offset;
    high = value >> remaining;
  }
  address = (bitAddress & 0xF0000000) | (((u32) (bitAddress & 0x0FFFFFE0)) >> 3);
  words = (PackedBitPair *) address;
  words->low = (words->low & (~lowMask)) | low;
  words->high = (words->high & (~highMask)) | high;
}
/**
 * Quantizes a float into a range and writes it as a bit field.
 *
 * @behavior Scales the value by the range, adds the rounding bias, floors it and writes it at the address.
 * @param bitAddress Bit address of the field.
 * @param range Start, span and bit width.
 * @param value Value to store.
 */
static inline void writeQuantized(u32 bitAddress, Polytrak2QuantizationRange range, f32 value) {
    f32 scaled;
    s32 integral;
    s32 quantized;

    scaled = (((value - range.start) / range.delta) * (f32) ((1 << range.value) - 1)) + g_packedFloatQuantizationRoundBias[0];
    if (scaled >= 0.0f) {
        quantized = (s32) scaled;
    } else {
        integral = (s32) scaled;
        quantized = 1;
        if ((f32) integral == scaled) {
            quantized = 0;
        }
        quantized = integral - quantized;
    }
    write_bits(quantized, bitAddress, range.value);
}

/**
 * Writes a quantized float to a bit stream and advances the cursor.
 *
 * @behavior Writes the value at the cursor with the range's bit width, then adds that width to the cursor.
 * @param stream Bit cursor.
 * @param range Start, span and bit width.
 * @param value Float to store.
 */
void Polytrak2_WriteQuantizedFloatAndAdvance(u32 *stream, Polytrak2QuantizationRange range, f32 value) {
    writeQuantized(*stream, range, value);
    *stream += range.value;
}

/* POLYTRAK2_INTERPOLATEJOINTQUATERNION.CPP */

/**
 * Returns the resident data of an animation resource.
 *
 * @behavior Dereferences the data handle once; no side effects.
 * @param object Animation reference.
 * @return The resource data pointer.
 */
void *Polytrak2_GetResidentResource(AnimRef *object) {
    return *object->data;
}

/**
 * Computes one joint's translation for the current frame pair.
 *
 * @behavior A translation index of -1 copies the joint's initial position. Otherwise it blends the two selected frames of the joint's track by frameBlend.
 * @param animationLinks Frame selection and track tables.
 * @param jointIndex Joint to evaluate.
 * @param translationOut Receives the translation.
 */
void Polytrak2_InterpolateJointTranslation(AnimInfo *animationLinks, s32 jointIndex, Triple *translationOut) {
    BoneRotationIndexPair *indices = (void *)animationLinks->boneIndexPairs;
    s16 idx;
    CROMInitialOrientation_t *recs;
    void *base;

    idx = indices[jointIndex].translation;
    if (idx == -1) {
        recs = (void *)animationLinks->initialOrientations;
        __builtin_memcpy(translationOut, &recs[jointIndex].position, sizeof(*translationOut));
        return;
    }
    base = SetN64_GetPackSection(animationLinks->translationFrames, (s32) idx);
    Graphu64_InterpolateVector(translationOut, animationLinks->frameBlend,
                  (s32 *)base + animationLinks->translationFirst,
                  (s32 *)base + animationLinks->translationNext);
}

/**
 * Computes one joint's rotation for the current frame pair.
 *
 * @behavior A rotation index of -1 scales the joint's 16 bit initial orientation to floats. Otherwise it interpolates the arc between the two selected frames of the joint's track by frameBlend.
 * @param animationLinks Frame selection and track tables.
 * @param jointIndex Joint to evaluate.
 * @param cQuatern Receives the rotation.
 */
void Polytrak2_InterpolateJointQuaternion(AnimInfo *animationLinks, s32 jointIndex, CQuatern *cQuatern) {
    BoneRotationIndexPair *indices = (void *)animationLinks->boneIndexPairs;
    s16 idx;
    CROMInitialOrientation_t *rec;
    void *base;
    f32 scale;

    idx = indices[jointIndex].rotationIndex;
    if (idx == -1) {
        rec = (void *)(animationLinks->initialOrientations + jointIndex * sizeof(CROMInitialOrientation_t));
        scale = g_jointInterpolationAngleScale[0];
        cQuatern->x = (f32)(rec->m_RotX) * scale;
        cQuatern->y = (f32)(rec->m_RotY) * scale;
        cQuatern->z = (f32)(rec->m_RotZ) * scale;
        cQuatern->w = (f32)(rec->m_RotW) * scale;
        return;
    }
    base = SetN64_GetPackSection(animationLinks->rotationFrames, (s32) idx);
    Graphu64_InterpolateQuaternionArc(cQuatern, animationLinks->frameBlend,
                  (s32 *)base + animationLinks->rotationFirst,
                  (s32 *)base + animationLinks->rotationNext);
}

/**
 * Scales a bit field value to the range zero to one.
 *
 * @behavior Divides by the largest number the width holds.
 * @param value Unsigned field value as a float.
 * @param bits Field width, 1 to 31.
 * @return The fraction.
 */
float Polytrak2_UnpackUnitValue(float value, int bits) {
    return value / (float)((1 << bits) - 1);
}

/**
 * Maps a unit value into a range.
 *
 * @behavior Returns value times the range width plus the lower bound.
 * @param value Unit value.
 * @param lower Range start.
 * @param upper Range end.
 * @return The mapped value.
 */
f32 Polytrak2_ScaleToRange(f32 value, f32 lower, f32 upper) {
    return value * (upper - lower) + lower;
}

/**
 * Converts a byte address into a bit address.
 *
 * @behavior Keeps the top nibble and multiplies the low 28 bits by eight.
 * @param byteAddress Byte address.
 * @return The bit address.
 * @hazard High address bits above 1/8 of the 28 bit space are lost.
 */
s32 Polytrak2_ByteAddressToBitAddress(s32 byteAddress) {
    return (byteAddress & 0xF0000000) | ((byteAddress & 0x0FFFFFFF) * 8);
}

/**
 * Converts a bit address back into a byte address.
 *
 * @behavior Keeps the top nibble and divides the low 28 bits by eight.
 * @param value Bit address.
 * @return The byte address.
 */
unsigned int Polytrak2_BitAddressToByteAddress(unsigned int value) {
    return (value & 0xF0000000) | ((value & 0x0FFFFFFF) >> 3);
}

/**
 * Converts a bit address into the byte address of its 32 bit word.
 *
 * @behavior Keeps the top nibble, clears the five bit position and divides the low bits by eight.
 * @param bitAddress Bit address.
 * @return The word address.
 */
unsigned int Polytrak2_BitAddressToWordAddress(unsigned int bitAddress) {
    return (bitAddress & 0xF0000000) | ((bitAddress & 0x0FFFFFE0) >> 3);
}

/**
 * Reads a bit field from a bit address.
 *
 * @behavior Reads the addressed word and the next, shifts to the offset and masks widths below 32.
 * @param bitAddress Address of the first bit.
 * @param width Number of bits, up to 32.
 * @return The field value.
 */
int Polytrak2_ReadBitsAtAddress(int bitAddress, unsigned int width) {
    int shift;
    int *word;
    unsigned int value;
    unsigned int next;

    word = (int *) ((bitAddress & 0xF0000000) |
                    ((unsigned int) (bitAddress & 0x0FFFFFE0) >> 3));
    shift = bitAddress & 0x1F;
    value = word[0];
    next = word[1];
    if (shift != 0) {
        value >>= shift;
        next <<= 32 - shift;
        value |= next;
    }
    if (width < 32U) {
        value &= (1 << width) - 1;
    }
    return value;
}

/**
 * Writes a bit field at a bit address.
 *
 * @behavior Merges the masked value into the addressed word and carries overflow bits into the next one.
 * @param bitAddress Address of the first bit.
 * @param bitCount Number of bits, below 32.
 * @param fieldValue Value to store.
 */
void Polytrak2_WriteBitsAtAddress(u32 bitAddress, u32 bitCount, u32 fieldValue) {
    u32 wordAddress;
    s32 bitOffset;
    s32 remainingWordBits;
    u32 overflowMask;
    u32 maskedValue;
    u32 writeShift;
    u32 overflowValue;
    u32 firstWordValue;
    u32 firstWordMask;

    overflowMask = (1 << bitCount) - 1;
    firstWordMask = overflowMask;
    bitOffset = bitAddress & 0x1F;
    writeShift = bitOffset;
    maskedValue = fieldValue & overflowMask;
    if (bitOffset == 0) {
        firstWordValue = maskedValue;
        overflowMask = 0;
        overflowValue = 0;
    } else {
        firstWordMask = overflowMask << writeShift;
        remainingWordBits = 32 - writeShift;
        overflowMask >>= remainingWordBits;
        firstWordValue = maskedValue << writeShift;
        overflowValue = maskedValue >> remainingWordBits;
    }
    wordAddress = (bitAddress & 0xF0000000) | ((u32)(bitAddress & 0x0FFFFFE0) >> 3);
    *(s32 *)wordAddress = (*(s32 *)wordAddress & ~firstWordMask) | firstWordValue;
    ((s32 *)wordAddress)[1] = (((s32 *)wordAddress)[1] & ~overflowMask) | overflowValue;
}

/**
 * Reads a bit field from a cursor and advances it.
 *
 * @behavior Reads two words at the cursor, extracts the field and adds the width to the cursor.
 * @param stream Bit cursor.
 * @param width Number of bits, up to 32.
 * @return The field value.
 */
u32 Polytrak2_ReadBitsAndAdvance(u32 *stream, u32 width) {
    u32 bitAddress;
    u32 shift;
    u32 *word;
    u32 value;
    u32 next;

    bitAddress = *stream;
    word = (u32 *) ((bitAddress & 0xF0000000) |
                    ((bitAddress & 0x0FFFFFE0) >> 3));
    shift = bitAddress & 0x1F;
    value = word[0];
    next = word[1];
    if (shift != 0) {
        value >>= shift;
        next <<= 32 - shift;
        value |= next;
    }
    if (width < 32U) {
        value &= (1 << width) - 1;
    }
    *stream = bitAddress + width;
    return value;
}

/**
 * Writes a bit field at a cursor and advances it.
 *
 * @behavior Merges the masked value into the words at the cursor, then adds the bit count to the cursor.
 * @param bitCursor Bit cursor.
 * @param bitCount Number of bits, below 32.
 * @param fieldValue Value to store.
 */
void Polytrak2_WriteBitsAndAdvance(u32 *bitCursor, u32 bitCount, u32 fieldValue) {
    u32 wordAddress;
    s32 bitOffset;
    s32 remainingWordBits;
    u32 overflowMask;
    u32 maskedValue;
    u32 writeShift;
    u32 overflowValue;
    u32 firstWordValue;
    u32 firstWordMask;
    u32 value;

    value = *bitCursor;
    overflowMask = (1 << bitCount) - 1;
    firstWordMask = overflowMask;
    bitOffset = value & 0x1F;
    writeShift = bitOffset;
    maskedValue = fieldValue & overflowMask;
    if (bitOffset == 0) {
        firstWordValue = maskedValue;
        overflowMask = 0;
        overflowValue = 0;
    } else {
        firstWordMask = overflowMask << writeShift;
        remainingWordBits = 32 - writeShift;
        overflowMask >>= remainingWordBits;
        firstWordValue = maskedValue << writeShift;
        overflowValue = maskedValue >> remainingWordBits;
    }
    wordAddress = (value & 0xF0000000) | ((u32)(value & 0x0FFFFFE0) >> 3);
    *(s32 *)wordAddress = (*(s32 *)wordAddress & ~firstWordMask) | firstWordValue;
    ((s32 *)wordAddress)[1] = (((s32 *)wordAddress)[1] & ~overflowMask) | overflowValue;
    *bitCursor += bitCount;
}

/**
 * Chooses the bit width that quantizes a range within a maximum error.
 *
 * @behavior Takes span over twice the error, rounded up, plus one as the level count and uses the bits needed to index that many levels.
 * @param minimumValue Lowest value.
 * @param maximumValue Highest value.
 * @param maximumError Largest allowed error, above 0.
 * @return Range with start, span and bit width.
 */
Polytrak2QuantizationRange Polytrak2_ComputeQuantizationRange(f32 minimumValue, f32 maximumValue, f32 maximumError) {
    Polytrak2QuantizationRange result;
    f32 ratio;
    s32 truncated;
    s32 bits;
    u32 count;
    u32 highest;
    u32 bit;
    u32 value;

    result.start = minimumValue;
    result.delta = maximumValue - minimumValue;
    ratio = result.delta / (maximumError + maximumError);
    if (ratio <= 0.0f) {
        bits = (s32)ratio + 1;
    } else {
        truncated = (s32)ratio;
        bits = truncated + 1;
        if ((f32)truncated != ratio) {
            bits = truncated + 2;
        }
    }
    count = 0;
    highest = 0;
    bit = 0;
    do {
        if (bits & (u32)(1 << bit)) {
            count += 1;
            highest = bit;
        }
        bit += 1;
    } while (bit < 32U);
    value = highest;
    if (count >= 2U) {
        value += 1;
    }
    result.value = value;
    return result;
}

/* POLYTRAK2_DECODESCALARSAMPLES_DATA.CPP */

/**
 * Writes a bit field into packed words.
 *
 * @behavior Merges the masked value into the addressed word and the following word.
 * @param value Value to store, cut to the width.
 * @param bitAddress Bit address of the field.
 * @param bitWidth Field width, below 32.
 */
inline static void write_bits_polytrak2_decodescalarsamples_data(u32 value, u32 bitAddress, u32 bitWidth)
{
  u32 wordAddress;
  s32 bitOffset;
  s32 highWordShift;
  u32 fieldMask;
  u32 maskedValue;
  u32 bitShift;
  u32 highWordValue;
  u32 lowWordValue;
  u32 lowWordMask;
  PackedBitPair *words;
  fieldMask = (1 << bitWidth) - 1;
  lowWordMask = fieldMask;
  bitOffset = bitAddress & 0x1F;
  bitShift = bitOffset;
  maskedValue = value & fieldMask;
  if (bitOffset == 0)
  {
    lowWordValue = maskedValue;
    fieldMask = 0;
    highWordValue = 0;
  }
  else
  {
    lowWordMask = fieldMask << bitShift;
    highWordShift = 32 - bitShift;
    fieldMask >>= highWordShift;
    lowWordValue = maskedValue << bitShift;
    highWordValue = maskedValue >> highWordShift;
  }
  wordAddress = (bitAddress & 0xF0000000) | (((u32) (bitAddress & 0x0FFFFFE0)) >> 3);
  words = (PackedBitPair *) wordAddress;
  words->low = (words->low & (~lowWordMask)) | lowWordValue;
  words->high = (words->high & (~fieldMask)) | highWordValue;
}

/**
 * Reads a bit field and scales it into its range.
 *
 * @behavior Reads two words at the address and maps the unsigned field linearly onto the range.
 * @param bitAddress Bit address of the field.
 * @param range Start, span and bit width.
 * @return The decoded value.
 */
static inline f32 decode(s32 bitAddress, Polytrak2QuantizationRange range) {
    s32 shift;
    u32 *word;
    u32 value;
    u32 next;
    f64 converted;
    f32 result;
    u32 width;

    width = range.value;
    word = (u32 *) ((bitAddress & 0xF0000000) |
                    ((u32) (bitAddress & 0x0FFFFFE0) >> 3));
    shift = bitAddress & 0x1F;
    value = word[0];
    next = word[1];
    if (shift != 0) {
        value >>= shift;
        next <<= 32 - shift;
        value |= next;
    }
    if (width < 32U) {
        value &= (1 << width) - 1;
    }
    converted = (s32) value;
    if ((s32) value < 0) {
        converted += g_packedRangeUnsignedBias[0];
    }
    result = (f32) converted;
    result /= (f32) ((1 << width) - 1);
    result *= range.delta;
    result += range.start;
    return result;
}

/**
 * Reads a quantized float at a bit address.
 *
 * @behavior Reads a field of the range width, divides by the largest field value, scales by the span and adds the start.
 * @param bitAddress Address of the first bit.
 * @param range Start, span and bit width.
 * @return The decoded float.
 */
f32 Polytrak2_ReadQuantizedFloatAtAddress(s32 bitAddress, Polytrak2QuantizationRange range) {
    s32 shift;
    u32 *word;
    u32 value;
    u32 next;
    f64 converted;
    f32 result;

    word = (u32 *) ((bitAddress & 0xF0000000) |
                    ((u32) (bitAddress & 0x0FFFFFE0) >> 3));
    shift = bitAddress & 0x1F;
    value = word[0];
    next = word[1];
    if (shift != 0) {
        value >>= shift;
        next <<= 32 - shift;
        value |= next;
    }
    if (range.value < 32U) {
        value &= (1 << range.value) - 1;
    }
    converted = (s32) value;
    if ((s32) value < 0) {
        converted += g_packedScalarUnsignedBias[0];
    }
    result = (f32) converted;
    result /= (f32) ((1 << range.value) - 1);
    result *= range.delta;
    result += range.start;
    return result;
}

/**
 * Writes a float as a quantized field at a bit address.
 *
 * @behavior Scales the value to the largest field value, adds 0.5, floors it and writes the range's bit width.
 * @param bitAddress Address of the first bit.
 * @param range Start, span and bit width.
 * @param sourceValue Float to store.
 * @hazard Values outside the range are not clamped.
 */
void Polytrak2_WriteQuantizedFloatAtAddress(s32 bitAddress, Polytrak2QuantizationRange range, f32 sourceValue)
{
  f32 unscaledValue;
  f32 roundedScaledValue;
  s32 truncatedScaledValue;
  s32 quantizedValue;
  unscaledValue = sourceValue;
  roundedScaledValue = (unscaledValue - range.start) / range.delta * (f32) ((1 << range.value) - 1) + 0.5f;
  if (roundedScaledValue >= 0.0f)
  {
    quantizedValue = (s32) roundedScaledValue;
  }
  else
  {
    truncatedScaledValue = (s32) roundedScaledValue;
    quantizedValue = 1;
    if ((f32) truncatedScaledValue == roundedScaledValue)
    {
      quantizedValue = 0;
    }
    if (range.value)
    {
      quantizedValue = truncatedScaledValue - quantizedValue;
    }
    else
    {
      quantizedValue = truncatedScaledValue - quantizedValue;
    }
  }
  write_bits_polytrak2_decodescalarsamples_data(quantizedValue, bitAddress, range.value);
}

/**
 * Reads a quantized float from a cursor and advances it.
 *
 * @behavior Decodes the field at the cursor and adds the range's bit width to it.
 * @param stream Bit cursor.
 * @param range Start, span and bit width.
 * @return The decoded float.
 */
f32 Polytrak2_ReadQuantizedFloatAndAdvance(u32 *stream, Polytrak2QuantizationRange range) {
    u32 bitAddress;
    u32 *streamPtr;
    s32 shift;
    u32 *word;
    u32 value;
    u32 next;
    u32 width;
    f64 converted;
    f32 result;
    LocalDecodeRange decodeRange;

    streamPtr = stream;
    bitAddress = *streamPtr;
    decodeRange.range = range;
    width = decodeRange.range.value;
    word = (u32 *) ((bitAddress & 0xF0000000) |
                    ((bitAddress & 0x0FFFFFE0) >> 3));
    shift = bitAddress & 0x1F;
    value = word[0];
    next = word[1];
    if (shift != 0) {
        value >>= shift;
        next <<= 32 - shift;
        value |= next;
    }
    if (width < 32U) {
        value &= (1 << width) - 1;
    }
    converted = (s32) value;
    if ((s32) value < 0) {
        converted += g_packedArrayUnsignedBias[0];
    }
    result = (f32) converted;
    result /= (f32) ((1 << width) - 1);
    result *= decodeRange.range.delta;
    result += decodeRange.range.start;
    *streamPtr += range.value;
    return result;
}

/**
 * Initialises a packed array of quantized floats.
 *
 * @behavior Stores the base bit address, the range and the element count.
 * @param decodeArray Record to fill.
 * @param baseBitAddress Bit address of element 0.
 * @param valueRange Range shared by the elements.
 * @param elementCount Number of elements.
 */
void Polytrak2_InitializeQuantizedArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount) {
    decodeArray->base = baseBitAddress;
    decodeArray->range = valueRange;
    decodeArray->count = elementCount;
}

/**
 * Reads one element of a packed quantized float array.
 *
 * @behavior Decodes the field at base plus index times width; the index is not checked.
 * @param packedArray Array record.
 * @param elementIndex Element to read.
 * @return The decoded float.
 */
f32 Polytrak2_GetQuantizedArrayElement(DecodeArray *packedArray, s32 elementIndex) {
    return decode(packedArray->base + (packedArray->range.value * elementIndex), packedArray->range);
}

/**
 * Initialises a packed array of unsigned integers.
 *
 * @behavior Stores the base bit address, the range whose value is the bit width and the element count.
 * @param decodeArray Record to fill.
 * @param baseBitAddress Bit address of element 0.
 * @param valueRange Range whose bit width is the element width.
 * @param elementCount Number of elements.
 */
void Polytrak2_InitializeUnsignedArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount) {
    decodeArray->base = baseBitAddress;
    decodeArray->range = valueRange;
    decodeArray->count = elementCount;
}

/**
 * Reads one element of a packed unsigned integer array.
 *
 * @behavior Reads width bits at base plus index times width; the index is not checked.
 * @param packedArray Array record.
 * @param elementIndex Element to read.
 * @return The unsigned field value.
 */
int Polytrak2_GetUnsignedArrayElement(BitFieldSource *packedArray, int elementIndex) {
    int bitAddress;
    int shift;
    int *word;
    unsigned int value;
    unsigned int next;
    unsigned int width;

    width = packedArray->width;
    bitAddress = packedArray->base + (width * elementIndex);
    word = (int *) ((bitAddress & 0xF0000000) |
                    ((unsigned int) (bitAddress & 0x0FFFFFE0) >> 3));
    shift = bitAddress & 0x1F;
    value = word[0];
    next = word[1];
    if (shift != 0) {
        value >>= shift;
        next <<= 32 - shift;
        value |= next;
    }
    if (width < 32U) {
        value &= (1 << width) - 1;
    }
    return value;
}

/**
 * Initialises a packed array whose elements read with their high bits set.
 *
 * @behavior Stores the base bit address, the range whose value is the bit width and the element count.
 * @param decodeArray Record to fill.
 * @param baseBitAddress Bit address of element 0.
 * @param valueRange Range whose bit width is the element width.
 * @param elementCount Number of elements.
 */
void Polytrak2_InitializeHighBitsSetArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount) {
    decodeArray->base = baseBitAddress;
    decodeArray->range = valueRange;
    decodeArray->count = elementCount;
}

/**
 * Reads one packed element with every bit above its width set.
 *
 * @behavior Reads width bits at base plus index times width and ORs in -1 shifted by the width.
 * @param packedArray Array record; width MUST be below 32.
 * @param elementIndex Element to read.
 * @return The element with its high bits set.
 */
int Polytrak2_GetPackedHighBitsSetElement(BitFieldSource *packedArray, int elementIndex) {
    int bitAddress;
    int shift;
    int *word;
    unsigned int value;
    unsigned int next;
    unsigned int width;

    width = packedArray->width;
    bitAddress = packedArray->base + (width * elementIndex);
    word = (int *) ((bitAddress & 0xF0000000) |
                    ((unsigned int) (bitAddress & 0x0FFFFFE0) >> 3));
    shift = bitAddress & 0x1F;
    value = word[0];
    next = word[1];
    if (shift != 0) {
        value >>= shift;
        next <<= 32 - shift;
        value |= next;
    }
    if (width < 32U) {
        value &= (1 << width) - 1;
    }
    return value | (-1 << width);
}

/**
 * Stores a word and a vector into a record.
 *
 * @behavior Copies both values into the record fields.
 * @param destination Record to fill.
 * @param wordValue Word to store.
 * @param tripleValue Vector to store.
 */
void Polytrak2_StoreWordAndTriple(PolytrakWordAndTripleRecord *destination, int wordValue, Triple tripleValue) {
    destination->wordValue = wordValue;
    destination->tripleValue = tripleValue;
}

/* POLYTRAK2_READQUANTIZEDSTREAMVALUE.CPP */

/**
 * Reads the next quantized field of a stream and advances it.
 *
 * @behavior Decodes the field into the range and adds the bit width to the cursor.
 * @param stream Bit cursor.
 * @param range Start, span and bit width.
 * @return The decoded value.
 */
static inline f32 decode_polytrak2_readquantizedstreamvalue(u32 *stream, Polytrak2QuantizationRange range) {
    u32 bitAddress;
    u32 *streamPtr;
    s32 shift;
    u32 *word;
    u32 value;
    u32 next;
    u32 width;
    f64 converted;
    f32 result;
    LocalDecodeRange decodeRange;

    streamPtr = stream;
    bitAddress = *streamPtr;
    decodeRange.range = range;
    width = decodeRange.range.value;
    word = (u32 *) ((bitAddress & 0xF0000000) |
                    ((bitAddress & 0x0FFFFFE0) >> 3));
    shift = bitAddress & 0x1F;
    value = word[0];
    next = word[1];
    if (shift != 0) {
        value >>= shift;
        next <<= 32 - shift;
        value |= next;
    }
    if (width < 32U) {
        value &= (1 << width) - 1;
    }
    converted = (s32) value;
    if ((s32) value < 0) {
        converted += g_packedStreamUnsignedBias[0];
    }
    result = (f32) converted;
    result /= (f32) ((1 << width) - 1);
    result *= decodeRange.range.delta;
    result += decodeRange.range.start;
    *streamPtr += range.value;
    return result;
}

/**
 * Reads the next quantized float of a decode stream.
 *
 * @behavior Decodes with the stream's range at its bit address and advances the address.
 * @param valueStream Stream holding the bit address and range.
 * @return The decoded float.
 */
f32 Polytrak2_ReadQuantizedStreamValue(LocalDecodeRange *valueStream) {
    return decode_polytrak2_readquantizedstreamvalue(&valueStream->bitAddress, valueStream->range);
}

/**
 * Advances a cursor by a number of strides.
 *
 * @behavior Adds index times the stride (second word) to the position (first word).
 * @param record Cursor record of position and stride.
 * @param index Number of strides.
 */
void Polytrak2_SeekArrayElement(unsigned int *record, int index) {
    record[0] += index * record[1];
}

/**
 * Reads a bit field from a bit cursor and advances it.
 *
 * @behavior Reads two words at the cursor, extracts the field and adds the count to the cursor.
 * @param bitCursor Bit cursor.
 * @param bitCount Number of bits, up to 32.
 * @return The field value.
 */
unsigned int Polytrak2_ReadCursorBits(unsigned int *bitCursor, unsigned int bitCount) {
    unsigned int bitAddress;
    unsigned int shift;
    unsigned int *word;
    unsigned int value;
    unsigned int next;

    bitAddress = *bitCursor;
    word = (unsigned int *) ((bitAddress & 0xF0000000) |
                             ((bitAddress & 0x0FFFFFE0) >> 3));
    shift = bitAddress & 0x1F;
    value = word[0];
    next = word[1];
    if (shift != 0) {
        value >>= shift;
        next <<= 32 - shift;
        value |= next;
    }
    if (bitCount < 32U) {
        value &= (1 << bitCount) - 1;
    }
    *bitCursor = bitAddress + bitCount;
    return value;
}

/**
 * Skips bits of a bit cursor.
 *
 * @behavior Adds the bit count to the cursor.
 * @param bitCursor Bit cursor.
 * @param bitCount Number of bits.
 */
void Polytrak2_SkipCursorBits(int *bitCursor, int bitCount) {
    *bitCursor = *bitCursor + bitCount;
}

/**
 * Samples a packed animation curve at a frame time.
 *
 * @behavior Forwards to Polytrak2_EvaluateAnimationCurve, which may advance the track's current segment.
 * @param track Packed curve track.
 * @param time Time in samples.
 * @param unusedFirst Not used.
 * @param unusedSecond Not used.
 * @return The curve value.
 */
f32 Polytrak2_SampleAnimationCurve(TrackBitarrayExpandCurveSamples *track, f32 time, s32 unusedFirst, s32 unusedSecond) {
    return Polytrak2_EvaluateAnimationCurve((Stream *)track, time);
}

/**
 * Prepares an empty output pack with a section table.
 *
 * @behavior Stores the count, the 8 byte aligned offset of the first section and 0xDEADBEEF in the other offsets.
 * @param packBuffer Pack to initialize; MUST hold sectionCount + 1 offsets.
 * @param sectionCount Number of sections.
 */
void Polytrak2_InitializeOutputPack(Pack *packBuffer, s32 sectionCount) {
    s32 count;
    s32 *ptr;
    s32 magic;

    count = 1;
    packBuffer->count = sectionCount;
    packBuffer->offsets[0] = ((sectionCount * 4) + 15) & ~7;
    if (sectionCount > 0) {
        magic = 0xDEADBEEF;
        ptr = packBuffer->offsets;
        do {
            ptr[1] = magic;
            count += 1;
            ptr += 1;
        } while (sectionCount >= count);
    }
}

/**
 * Appends a section to an output pack.
 *
 * @behavior Finds the first unused offset, sets it past the new section without alignment and copies the source when given.
 * @param pack Pack to append to.
 * @param source Bytes to copy, or null.
 * @param size Size of the section in bytes.
 * @return Address of the new section.
 * @hazard Appending past the section count overwrites memory after the offset table.
 */
char *Polytrak2_AppendOutputPackSection(Pack *pack, const void *source, s32 size)
{
    s32 i;
    char *data;

    for (i = 0; i <= pack->count; i++) {
        if (pack->offsets[i] == 0xDEADBEEF) {
            break;
        }
    }
    i--;
    pack->offsets[i + 1] = pack->offsets[i] + size;
    data = (char *)pack + pack->offsets[i];
    if (source) {
        Libc_CopyBytes(data, source, size);
    }
    return data;
}

/* ROTATION_TRACK_START_SPAN_TEST_BIAS_DATA.CPP */


/* K_POLYTRAK2ENCODEDWORDS.CPP */



/* POLYTRAK2_SAMPLEROTATIONTRACK_DATA.CPP */


/* SAMPLE_TRACK_UNSIGNED_CONVERSION_BIAS_DATA.CPP */


/* POLYTRAK2_REBUILDEXPANDEDANIMATIONRESOURCE_DATA.CPP */



/* POLYTRAK2.CPP */



/* POLYTRAK2_DECODESCALARSAMPLES_DATA_DATA.CPP */


/* POLYTRAK2_READQUANTIZEDSTREAMVALUE_DATA.CPP */







/* G_AUDIOPITCHRATIOCURVE.CPP */
#if defined(VERSION_DE)

const f32 g_GAudiopitchratiocurveWords = 90.0f;
#endif
#if defined(VERSION_EU)
const f32 g_GAudiopitchratiocurveWords = 90.0f;
#endif
#if defined(VERSION_EU_X)
const f32 g_GAudiopitchratiocurveWords = 90.0f;
#endif
#if defined(VERSION_US)
const f32 g_GAudiopitchratiocurveWords = 90.0f;
#endif
#if defined(VERSION_US_REV1)
const f32 g_GAudiopitchratiocurveWords = 90.0f;
#endif

/* G_CONTROLLERBUTTONREMAP_DE.CPP */
#if defined(VERSION_DE)

/* Bytes the original holds up to the next 16-byte object boundary; no instruction reads them. */
unsigned int g_buttonRemapMasks[3] = {
    0x00008000, 0x00004000, 0x00004000,
};
#endif

/* POLYTRAK2_SAMPLEVECTORTRACK_DATA.CPP */

#if defined(VERSION_US_REV1)

#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)

#endif

/* G_CONTROLLERBUTTONREMAP_RESOURCES.CPP */
#if defined(VERSION_EU)



char g_staleTextUeyJrD[12] __attribute__((aligned(4))) = "UEY, JR., D.";
#endif

/* G_CONTROLLERBUTTONREMAP.CPP */
#if defined(VERSION_EU_X)


ByteBlock12 g_buttonRemapScaleBytes = {
    { 63, 138, 67, 147, 63, 138, 31, 64, 63, 137, 250, 231 },
};
#endif

/* G_CONTROLLERBUTTONREMAP_US.CPP */
#if defined(VERSION_US)

/* Bytes the original holds up to the next 16-byte object boundary; no instruction reads them. */
unsigned int g_buttonRemapUsMaskWords[3] = {
    0x0000000F, 0x000A0004, 0x0000001A,
};
#endif

/* G_CONTROLLERBUTTONREMAP_CONTPAD.CPP */
#if defined(VERSION_US_REV1)

/* Bytes the original holds up to the next 16-byte object boundary; no instruction reads them. */
unsigned int g_buttonRemapScaleTriple[3] = {
    0x3F8AD4AA, 0x3F8AB06C, 0x3F8A8C29,
};
#endif

/* Retained data for this translation unit. */

const float g_packedHalfwordToUnitScale[1] = {
    3.051851e-05f,
};
#if defined(VERSION_US_REV1)
const float g_vectorTrackLimitPairs[21] = {
    3.0e+01f, 0.0f, 3.0e+01f, 0.0f, 3.0e+01f, 0.0f,
    3.0e+01f, 0.0f, 3.0e+01f, 0.0f, 3.0e+01f, 0.0f,
    3.0e+01f, 0.0f, 3.0e+01f, 0.0f, 3.0e+01f, 0.0f,
    3.0e+01f, 0.0f, 1.0f,
};
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)
const f32 g_vectorTrackSpanTestBiases[21] = {
    30.0f, 0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    30.0f, 0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    30.0f, 0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    30.0f, 0.0f, 1.0f,
};
#endif
#if defined(VERSION_DE)
const f32 g_rotationTrackLowerKeySpanTestBias[21] = {
    30.0f, 0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    30.0f, 0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    30.0f, 0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    30.0f, 0.0f, 1.0f,
};
#endif

const f32 g_rotationTrackLowerKeyFrameEndBias[24] = {
    1.0f, 0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    30.0f, 0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    1.0f, 0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    30.0f, 0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
};

const float g_sampleTrackUnsignedConversionBias[4] = {
    3.0e+01f, 0.0f, 3.0e+01f, 0.0f,
};

const float g_motionQuantizedRateZero[4] = {
    1.0f, 0.01f, 3.0e+01f, 15.0f,
};

const float g_expandedAnimationInitialFrameStep[5] = {
    1.0f, -2.0e+03f, 2.0e+03f, -1.0f, 1.0f,
};

const float g_packedFloatQuantizationRoundBias[1] = {
    0.5f,
};

const float g_jointInterpolationAngleScale[1] = {
    3.051851e-05f,
};

const double g_packedScalarUnsignedBias[1] = {
    4294967296.0,
};
#if !(defined(VERSION_US_REV1))
const double g_packedArrayUnsignedBias[1] = {
    4294967296.0,
};
#endif
#if defined(VERSION_US_REV1)
const double g_packedArrayUnsignedBias[1] = {
    4294967296.0,
};
#endif
#if !(defined(VERSION_US_REV1))
const double g_packedRangeUnsignedBias[1] = {
    4294967296.0,
};
#endif
#if defined(VERSION_US_REV1)
const double g_packedRangeUnsignedBias[1] = {
    4294967296.0,
};
#endif
#if !(defined(VERSION_US_REV1))
const double g_packedStreamUnsignedBias[1] = {
    4294967296.0,
};
#endif
#if defined(VERSION_US_REV1)
const double g_packedStreamUnsignedBias[1] = {
    4294967296.0,
};
#endif
