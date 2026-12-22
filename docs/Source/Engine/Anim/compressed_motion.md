<!-- cakeunbake:generated, do not edit by hand -->

[Prev](GAState.md) | [Up](../../../Home.md) | [Next](../Audio/AUDIOMGR.md)

# compressed_motion

Source: `Include/Engine/Anim/compressed_motion.h`, `Source/Engine/Anim/compressed_motion.c`

## Data

### struct AnimationSampleTable

```c
struct AnimationSampleTable
```

No docblock yet.

### struct BoneRotationIndexPair

```c
struct BoneRotationIndexPair
```

No docblock yet.

### struct BoneRotationTrackView

```c
struct BoneRotationTrackView
```

No docblock yet.

### struct PackedBitPair

```c
struct PackedBitPair
```

No docblock yet.

### struct ResourceBlock

```c
struct ResourceBlock
```

No docblock yet.

### struct ResourceHandle

```c
struct ResourceHandle
```

No docblock yet.

### struct CAnimCompInfo

```c
struct CAnimCompInfo
```

No docblock yet.

## Functions

### unsignedFloat

```c
static __inline__ f32 unsignedFloat(u32 value,const f64 *bias);
```

No docblock yet.

### Polytrak2_SampleVectorTrack

```c
void Polytrak2_SampleVectorTrack(AnimRef *anim, s32 index, f32 time, CVector3 *out);
```

No docblock yet.

### Polytrak2_SampleRotationTrack

```c
void Polytrak2_SampleRotationTrack(AnimRef *anim, s32 index, f32 time, CQuatern *out);
```

No docblock yet.

### Polytrak2_DecodeScalarSamples

```c
void Polytrak2_DecodeScalarSamples(u32 *stream, ScalarSampleOutput *out, s32 count);
```

No docblock yet.

### Polytrak2_DecodeAndSmoothSampleTracks

```c
s32 Polytrak2_DecodeAndSmoothSampleTracks(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

No docblock yet.

### Polytrak2_DecodeTrackSectionsEuX

```c
s32 Polytrak2_DecodeTrackSectionsEuX(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

No docblock yet.

### Polytrak2_DecodeTrackSectionsEu

```c
s32 Polytrak2_DecodeTrackSectionsEu(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

No docblock yet.

### Polytrak2_DecodeTrackSections

```c
s32 Polytrak2_DecodeTrackSections(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

No docblock yet.

### Polytrak2_ExpandAnimationTracks

```c
s32 Polytrak2_ExpandAnimationTracks(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

No docblock yet.

### round_up

```c
static inline f32 round_up(f32 x, f32 floor);
```

No docblock yet.

### Polytrak2_ChooseQuantizedTrackRate

```c
f32 Polytrak2_ChooseQuantizedTrackRate(f32 amount, f32 period);
```

No docblock yet.

### resource_begin

```c
static inline void resource_begin(ResourceBlock *block, s32 count, s32 bytes);
```

No docblock yet.

### resource_reserve

```c
static inline char *resource_reserve(ResourceBlock *block, s32 bytes);
```

No docblock yet.

### resource_copy

```c
static inline void resource_copy(ResourceBlock *block, void *from, s32 bytes);
```

No docblock yet.

### motion_storage

```c
static inline s32 motion_storage(s32 channels, s32 frames);
```

No docblock yet.

### Polytrak2_RebuildExpandedAnimationResource

```c
void Polytrak2_RebuildExpandedAnimationResource(s32 cacheContext, ResourceHandle **handle);
```

No docblock yet.

### Polytrak2_DecodeCubicSegment

```c
void Polytrak2_DecodeCubicSegment(Curve *compressedCurve);
```

No docblock yet.

### seek

```c
static inline void seek(Stream *compressedCurve, u32 sampleIndex);
```

No docblock yet.

### evaluate

```c
static inline float evaluate(Poly p,float t);
```

No docblock yet.

### Polytrak2_InitializePackedCurve

```c
void Polytrak2_InitializePackedCurve(PackedCurveSegment *curve, u32 *stream);
```

No docblock yet.

### Polytrak2_EvaluateAnimationCurve

```c
float Polytrak2_EvaluateAnimationCurve(Stream *stream, float time);
```

No docblock yet.

### write_bits

```c
inline static void write_bits(u32 value, u32 bitAddress, u32 width);
```

No docblock yet.

### writeQuantized

```c
static inline void writeQuantized(u32 bitAddress, Polytrak2QuantizationRange range, f32 value);
```

No docblock yet.

### Polytrak2_WriteQuantizedFloatAndAdvance

```c
void Polytrak2_WriteQuantizedFloatAndAdvance(u32 *stream, Polytrak2QuantizationRange range, f32 value);
```

No docblock yet.

### Polytrak2_GetResidentResource

```c
void *Polytrak2_GetResidentResource(AnimRef *object);
```

Return the first word of the object referenced.

### Polytrak2_InterpolateJointTranslation

```c
void Polytrak2_InterpolateJointTranslation(BoneRotationTrackView *animationLinks, s32 jointIndex, Triple *translationOut);
```

No docblock yet.

### Polytrak2_InterpolateJointQuaternion

```c
void Polytrak2_InterpolateJointQuaternion(BoneRotationTrackView *animationLinks, s32 jointIndex, CQuatern *cQuatern);
```

No docblock yet.

### Polytrak2_UnpackUnitValue

```c
float Polytrak2_UnpackUnitValue(float value, int bits);
```

Scale a value by the maximum integer represented by a bit count.

### Polytrak2_ScaleToRange

```c
f32 Polytrak2_ScaleToRange(f32 value, f32 lower, f32 upper);
```

No docblock yet.

### Polytrak2_ByteAddressToBitAddress

```c
s32 Polytrak2_ByteAddressToBitAddress(s32 byteAddress);
```

No docblock yet.

### Polytrak2_BitAddressToByteAddress

```c
unsigned int Polytrak2_BitAddressToByteAddress(unsigned int value);
```

Preserve the top nibble and shift the lower 28 bits right by three.

### Polytrak2_BitAddressToWordAddress

```c
unsigned int Polytrak2_BitAddressToWordAddress(unsigned int bitAddress);
```

Repack the low address bits while retaining the high nibble.

### Polytrak2_ReadBitsAtAddress

```c
int Polytrak2_ReadBitsAtAddress(int bitAddress, unsigned int width);
```

No docblock yet.

### Polytrak2_WriteBitsAtAddress

```c
void Polytrak2_WriteBitsAtAddress(u32 bitAddress, u32 bitCount, u32 fieldValue);
```

No docblock yet.

### Polytrak2_ReadBitsAndAdvance

```c
u32 Polytrak2_ReadBitsAndAdvance(u32 *stream, u32 width);
```

No docblock yet.

### Polytrak2_WriteBitsAndAdvance

```c
void Polytrak2_WriteBitsAndAdvance(u32 *bitCursor, u32 bitCount, u32 fieldValue);
```

No docblock yet.

### Polytrak2_ComputeQuantizationRange

```c
Polytrak2QuantizationRange Polytrak2_ComputeQuantizationRange(f32 minimumValue, f32 maximumValue, f32 maximumError);
```

No docblock yet.

### write_bits_polytrak2_decodescalarsamples_data

```c
inline static void write_bits_polytrak2_decodescalarsamples_data(u32 value, u32 bitAddress, u32 bitWidth);
```

No docblock yet.

### decode

```c
static inline f32 decode(s32 bitAddress, Polytrak2QuantizationRange range);
```

No docblock yet.

### Polytrak2_ReadQuantizedFloatAtAddress

```c
f32 Polytrak2_ReadQuantizedFloatAtAddress(s32 bitAddress, Polytrak2QuantizationRange range);
```

No docblock yet.

### Polytrak2_WriteQuantizedFloatAtAddress

```c
void Polytrak2_WriteQuantizedFloatAtAddress(s32 bitAddress, Polytrak2QuantizationRange range, f32 sourceValue);
```

No docblock yet.

### Polytrak2_ReadQuantizedFloatAndAdvance

```c
f32 Polytrak2_ReadQuantizedFloatAndAdvance(u32 *stream, Polytrak2QuantizationRange range);
```

No docblock yet.

### Polytrak2_InitializeQuantizedArray

```c
void Polytrak2_InitializeQuantizedArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
```

Initialize a packed array and its decoding range.

### Polytrak2_GetQuantizedArrayElement

```c
f32 Polytrak2_GetQuantizedArrayElement(DecodeArray *packedArray, s32 elementIndex);
```

No docblock yet.

### Polytrak2_InitializeUnsignedArray

```c
void Polytrak2_InitializeUnsignedArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
```

Initialize a packed array and its decoding range.

### Polytrak2_GetUnsignedArrayElement

```c
int Polytrak2_GetUnsignedArrayElement(BitFieldSource *packedArray, int elementIndex);
```

No docblock yet.

### Polytrak2_InitializeHighBitsSetArray

```c
void Polytrak2_InitializeHighBitsSetArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
```

Initialize a packed array and its decoding range.

### Polytrak2_GetPackedHighBitsSetElement

```c
int Polytrak2_GetPackedHighBitsSetElement(BitFieldSource *packedArray, int elementIndex);
```

No docblock yet.

### Polytrak2_StoreWordAndTriple

```c
void Polytrak2_StoreWordAndTriple(PolytrakWordAndTripleRecord *destination, int wordValue, Triple tripleValue);
```

Store a scalar word plus a three-word record by value.

### decode_polytrak2_readquantizedstreamvalue

```c
static inline f32 decode_polytrak2_readquantizedstreamvalue(u32 *stream, Polytrak2QuantizationRange range);
```

No docblock yet.

### Polytrak2_ReadQuantizedStreamValue

```c
f32 Polytrak2_ReadQuantizedStreamValue(LocalDecodeRange *valueStream);
```

No docblock yet.

### Polytrak2_SeekArrayElement

```c
void Polytrak2_SeekArrayElement(unsigned int *record, int index);
```

Advance a record pointer by an indexed number of strides.

### Polytrak2_ReadCursorBits

```c
unsigned int Polytrak2_ReadCursorBits(unsigned int *bitCursor, unsigned int bitCount);
```

No docblock yet.

### Polytrak2_SkipCursorBits

```c
void Polytrak2_SkipCursorBits(int *bitCursor, int bitCount);
```

No docblock yet.

### Polytrak2_SampleAnimationCurve

```c
f32 Polytrak2_SampleAnimationCurve(TrackBitarrayExpandCurveSamples *track, f32 time, s32 unusedFirst, s32 unusedSecond);
```

Samples the parsed animation track at the supplied frame time.

### Polytrak2_InitializeOutputPack

```c
void Polytrak2_InitializeOutputPack(Pack *packBuffer, s32 sectionCount);
```

No docblock yet.

### Polytrak2_AppendOutputPackSection

```c
char *Polytrak2_AppendOutputPackSection(Pack *pack, const void *source, s32 size);
```

No docblock yet.

---

## Related

- Uses: [localdecoderange](../../../Include/Common/localdecoderange.md), [small_records](../../../Include/Common/small_records.md), [Include/Common/stream](../../../Include/Common/stream.md), [Include/Engine/cache](../../../Include/Engine/cache.md), [Include/Game/soundinfo](../../../Include/Game/soundinfo.md), [polytrak2_decodescalarsamples_data](../../../Include/System/polytrak2_decodescalarsamples_data.md), [types](../../../Include/types.md), [Source/Engine/session](../session.md)
- Used By: [BitArray](BitArray.md), [GAState](GAState.md), [gobjinst](../Instance/gobjinst.md)
- Related Blobs: none
