<!-- cakeunbake:generated, do not edit by hand -->

[Prev](GAState.md) | [Up](../../../Home.md) | [Next](../Audio/AUDIOMGR.md)

# compressed_motion

Source: `Include/Engine/Anim/compressed_motion.h`, `Source/Engine/Anim/compressed_motion.c`

## Data

### struct AnimationSampleTable

```c
struct AnimationSampleTable
```

Offset table that heads a decoded sample buffer.

Behavior:

- Holds the number of tracks followed by the byte offset of each track's samples, in the layout of a pack.

### struct BoneRotationIndexPair

```c
struct BoneRotationIndexPair
```

Per-bone track indices into an animation resource.

Behavior:

- Holds the translation track index and the rotation track index of one bone, with -1 meaning the bone uses its initial value.

### struct PackedBitPair

```c
struct PackedBitPair
```

Two consecutive 32-bit storage words used by the bit packer.

Behavior:

- Names the low word and the high word that a bit field write may straddle.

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

Converts an unsigned word to a float, adding the bias when its top bit is set.

Parameters:

- `value`: Word to convert.
- `bias`: Address of the 2 to the 32 bias.

Returns: The unsigned value as a float.

### Polytrak2_SampleVectorTrack

```c
void Polytrak2_SampleVectorTrack(AnimRef *anim, s32 index, f32 time, CVector3 *out);
```

Samples a translation track of an animation at a time.

Behavior:

- Looks up the track key of the index. A key of -1 copies the constant vector stored for that index. Otherwise it scales the time by the track rate, picks the two surrounding frames, wraps the upper frame back to the loop span at the end, and linearly interpolates the three components.

Parameters:

- `anim`: Animation reference holding the resource.
- `index`: Track index.
- `time`: Time in animation frames.
- `out`: Receives the sampled vector.

### Polytrak2_SampleRotationTrack

```c
void Polytrak2_SampleRotationTrack(AnimRef *anim, s32 index, f32 time, CQuatern *out);
```

Samples a rotation track of an animation at a time.

Behavior:

- Looks up the rotation key of the index. A key of -1 reads the constant quantized quaternion stored for that index. Otherwise it scales the time by the track rate, picks the two surrounding frames, wraps the upper frame to the loop span near the end, and interpolates along the quaternion arc by the fractional part.

Parameters:

- `anim`: Animation reference holding the resource.
- `index`: Track index.
- `time`: Time in animation frames.
- `out`: Receives the sampled quaternion.

### Polytrak2_DecodeScalarSamples

```c
void Polytrak2_DecodeScalarSamples(u32 *stream, ScalarSampleOutput *out, s32 count);
```

Decodes a run of quantized scalar samples from a bit stream.

Behavior:

- Reads the range ends, as two raw floats in translation mode or as two six-bit values scaled into the current decode range otherwise. It then reads the six-bit sample width and decodes count quantized values into the output, spaced one record apart. The advanced cursor is written back.

Parameters:

- `stream`: Bit cursor, advanced past the samples.
- `out`: Output records that receive the decoded values.
- `count`: Number of samples to decode.

### Polytrak2_DecodeAndSmoothSampleTracks

```c
s32 Polytrak2_DecodeAndSmoothSampleTracks(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

Decodes every track of an animation section into a sample buffer (US build).

Behavior:

- Lays out the buffer offsets, then for each track decodes the curve, scalar or raw float samples by the encoding. Selected channel counts and the filter radius smooth the samples with a weighted window. Four channel tracks are normalized to unit quaternions afterwards.

Parameters:

- `source`: Address of the encoded section.
- `buffer`: Output sample table.
- `tracks`: Number of tracks.
- `channels`: Floats per sample, 3 for translation or 4 for rotation.
- `radius`: Smoothing window radius in frames.
- `encoding`: Sample encoding, 0 curve, 1 scalar, 2 raw float.

Returns: 1 on success.

### Polytrak2_DecodeTrackSectionsEuX

```c
s32 Polytrak2_DecodeTrackSectionsEuX(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

Decodes every track of an animation section into a sample buffer (EU-X build).

Behavior:

- Does the same work as the US decoder with the EU-X decoder entry points. It lays out the buffer, decodes each track by encoding, smooths with the radius window and normalizes four channel tracks.

Parameters:

- `source`: Address of the encoded section.
- `buffer`: Output sample table.
- `tracks`: Number of tracks.
- `channels`: Floats per sample, 3 or 4.
- `radius`: Smoothing window radius in frames.
- `encoding`: Sample encoding, 0 curve, 1 scalar, 2 raw float.

Returns: 1 on success.

### Polytrak2_DecodeTrackSectionsEu

```c
s32 Polytrak2_DecodeTrackSectionsEu(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

Decodes every track of an animation section into a sample buffer (EU build).

Behavior:

- Does the same work as the US decoder with the EU decoder entry points. It lays out the buffer, decodes each track by encoding, smooths with the radius window and normalizes four channel tracks.

Parameters:

- `source`: Address of the encoded section.
- `buffer`: Output sample table.
- `tracks`: Number of tracks.
- `channels`: Floats per sample, 3 or 4.
- `radius`: Smoothing window radius in frames.
- `encoding`: Sample encoding, 0 curve, 1 scalar, 2 raw float.

Returns: 1 on success.

### Polytrak2_DecodeTrackSections

```c
s32 Polytrak2_DecodeTrackSections(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

Decodes every track of an animation section into a sample buffer (DE build).

Behavior:

- Does the same work as the US decoder with the DE decoder entry points. It lays out the buffer, decodes each track by encoding, smooths with the radius window and normalizes four channel tracks.

Parameters:

- `source`: Address of the encoded section.
- `buffer`: Output sample table.
- `tracks`: Number of tracks.
- `channels`: Floats per sample, 3 or 4.
- `radius`: Smoothing window radius in frames.
- `encoding`: Sample encoding, 0 curve, 1 scalar, 2 raw float.

Returns: 1 on success.

### Polytrak2_ExpandAnimationTracks

```c
s32 Polytrak2_ExpandAnimationTracks(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

Decodes every track of an animation section into a sample buffer (US rev 1 build).

Behavior:

- Does the same work as the US decoder with the US rev 1 decoder entry points. It lays out the buffer, decodes each track by encoding, smooths with the radius window and normalizes four channel tracks.

Parameters:

- `source`: Address of the encoded section.
- `buffer`: Output sample table.
- `tracks`: Number of tracks.
- `channels`: Floats per sample, 3 or 4.
- `radius`: Smoothing window radius in frames.
- `encoding`: Sample encoding, 0 curve, 1 scalar, 2 raw float.

Returns: 1 on success.

### round_up

```c
static inline f32 round_up(f32 x, f32 floor);
```

Rounds a float up to a whole number, or truncates it when it does not exceed the floor.

Parameters:

- `x`: Value to round.
- `floor`: Limit up to which the value is only truncated.

Returns: The whole number as a float.

### Polytrak2_ChooseQuantizedTrackRate

```c
f32 Polytrak2_ChooseQuantizedTrackRate(f32 amount, f32 period);
```

Chooses the sample rate used to quantize a track.

Behavior:

- Returns zero for a zero amount or a period at or below the threshold. Otherwise it rounds amount over period times a scale and returns it when it is below the minimum rate, tries a fallback scale the same way, and finally returns the amount unchanged.

Parameters:

- `amount`: Number of samples or duration to cover.
- `period`: Length of the track.

Returns: The chosen rate.

### resource_begin

```c
static inline void resource_begin(ResourceBlock *block, s32 count, s32 bytes);
```

Starts a resource block: stores its section count and first offset and marks every later offset as free.

Parameters:

- `block`: Block to start.
- `count`: Number of sections.
- `bytes`: Offset of the first section.

### resource_reserve

```c
static inline char *resource_reserve(ResourceBlock *block, s32 bytes);
```

Reserves the next free section of a resource block and records where the section after it begins.

Parameters:

- `block`: Block that owns the section.
- `bytes`: Size of the section.

Returns: Address of the reserved section.

### resource_copy

```c
static inline void resource_copy(ResourceBlock *block, void *from, s32 bytes);
```

Reserves the next section of a resource block and fills it from a source when there is one.

Parameters:

- `block`: Block that owns the section.
- `from`: Bytes to copy, or null to leave the section unwritten.
- `bytes`: Size of the section.

### motion_storage

```c
static inline s32 motion_storage(s32 channels, s32 frames);
```

Computes the storage of a motion: an aligned offset table and sixteen bytes per channel and frame.

Parameters:

- `channels`: Number of channels.
- `frames`: Number of frames.

Returns: Size in bytes.

### Polytrak2_RebuildExpandedAnimationResource

```c
void Polytrak2_RebuildExpandedAnimationResource(s32 cacheContext, ResourceHandle **handle);
```

Replaces a packed animation resource with an expanded copy that has its tracks decoded.

Behavior:

- Unpacks the source resource and reads its sections. It builds a new pack with the same sections, decodes the translation and rotation tracks into the new pack with the animation duration as frame scale, and swaps the new block into the handle. If a decode fails it releases the new block and clears the handle instead.

Parameters:

- `cacheContext`: Unused context word.
- `handle`: Handle of the animation resource to rebuild.

### Polytrak2_DecodeCubicSegment

```c
void Polytrak2_DecodeCubicSegment(Curve *compressedCurve);
```

Loads the cubic coefficients of the current curve segment.

Behavior:

- Reads the sample count and four packed samples of the active segment from the bit stream. It derives the constant, linear, quadratic and cubic coefficients from them, scales each by the inverse sample span and the value range, adds the curve's base value to the constant term and stores them on the curve.

Parameters:

- `compressedCurve`: Curve whose active segment is decoded.

### seek

```c
static inline void seek(Stream *compressedCurve, u32 sampleIndex);
```

Moves a compressed curve to the segment that holds a sample and loads that segment's start, length and bit position.

Parameters:

- `compressedCurve`: Curve stream to move.
- `sampleIndex`: Sample to reach.

### evaluate

```c
static inline float evaluate(Poly p,float t);
```

Evaluates a cubic polynomial.

Parameters:

- `p`: Coefficients from constant to cubic.
- `t`: Parameter.

Returns: The value of the polynomial at the parameter.

### Polytrak2_InitializePackedCurve

```c
void Polytrak2_InitializePackedCurve(PackedCurveSegment *curve, u32 *stream);
```

Starts reading a packed curve from a bit stream.

Behavior:

- Reads the segment count and the two range ends, as raw floats in translation mode or as six-bit values scaled into the decode range. It reads the value bit width, resets to the first segment, decodes it and writes the advanced bit cursor back.

Parameters:

- `curve`: Curve record to fill.
- `stream`: Bit cursor, advanced past the header.

### Polytrak2_EvaluateAnimationCurve

```c
float Polytrak2_EvaluateAnimationCurve(Stream *stream, float time);
```

Evaluates a packed curve at a time.

Behavior:

- Seeks the segment holding the integer part of the time and evaluates its cubic at the time offset into that segment.

Parameters:

- `stream`: Packed curve stream.
- `time`: Time in samples.

Returns: The curve value.

### write_bits

```c
inline static void write_bits(u32 value, u32 bitAddress, u32 width);
```

Writes a bit field into packed words, splitting it over two words when it crosses a boundary.

Parameters:

- `value`: Value to store, cut to the field width.
- `bitAddress`: Bit address of the field.
- `width`: Field width in bits.

### writeQuantized

```c
static inline void writeQuantized(u32 bitAddress, Polytrak2QuantizationRange range, f32 value);
```

Quantizes a float into a range, rounds it and writes it as a bit field.

Parameters:

- `bitAddress`: Bit address of the field.
- `range`: Start, span and bit width of the field.
- `value`: Value to store.

### Polytrak2_WriteQuantizedFloatAndAdvance

```c
void Polytrak2_WriteQuantizedFloatAndAdvance(u32 *stream, Polytrak2QuantizationRange range, f32 value);
```

Writes a quantized float to a bit stream and advances the cursor.

Behavior:

- Writes the value at the cursor with the range's bit width, then moves the cursor by that width.

Parameters:

- `stream`: Bit cursor to write at and advance.
- `range`: Quantization range with start, delta and bit width.
- `value`: Float to store.

### Polytrak2_GetResidentResource

```c
void *Polytrak2_GetResidentResource(AnimRef *object);
```

Return the first word of the object referenced.

Behavior:

- Dereferences the resource handle once.

Parameters:

- `object`: Animation reference.

Returns: The resident resource data.

### Polytrak2_InterpolateJointTranslation

```c
void Polytrak2_InterpolateJointTranslation(AnimInfo *animationLinks, s32 jointIndex, Triple *translationOut);
```

Computes the translation of one joint for the current frame pair.

Behavior:

- A translation index of -1 copies the joint's initial position. Otherwise it interpolates between the first and next translation frames of the joint's track by the frame blend.

Parameters:

- `animationLinks`: Frame selection and track tables.
- `jointIndex`: Joint to evaluate.
- `translationOut`: Receives the translation.

### Polytrak2_InterpolateJointQuaternion

```c
void Polytrak2_InterpolateJointQuaternion(AnimInfo *animationLinks, s32 jointIndex, CQuatern *cQuatern);
```

Computes the rotation of one joint for the current frame pair.

Behavior:

- A rotation index of -1 builds the quaternion from the joint's initial orientation scaled to floats. Otherwise it interpolates along the arc between the first and next rotation frames of the joint's track by the frame blend.

Parameters:

- `animationLinks`: Frame selection and track tables.
- `jointIndex`: Joint to evaluate.
- `cQuatern`: Receives the rotation.

### Polytrak2_UnpackUnitValue

```c
float Polytrak2_UnpackUnitValue(float value, int bits);
```

Scale a value by the maximum integer represented by a bit count.

Behavior:

- Divides the value by the largest number the bit width holds.

Parameters:

- `value`: Unsigned field value as a float.
- `bits`: Width of the field in bits.

Returns: The value in the range zero to one.

### Polytrak2_ScaleToRange

```c
f32 Polytrak2_ScaleToRange(f32 value, f32 lower, f32 upper);
```

Maps a unit value into a range.

Behavior:

- Returns value times the range width plus the lower bound.

Parameters:

- `value`: Unit value.
- `lower`: Range start.
- `upper`: Range end.

Returns: The mapped value.

### Polytrak2_ByteAddressToBitAddress

```c
s32 Polytrak2_ByteAddressToBitAddress(s32 byteAddress);
```

Converts a byte address into a bit address.

Behavior:

- Keeps the top segment nibble and multiplies the low 28 bits by eight.

Parameters:

- `byteAddress`: Byte address.

Returns: The bit address.

### Polytrak2_BitAddressToByteAddress

```c
unsigned int Polytrak2_BitAddressToByteAddress(unsigned int value);
```

Preserve the top nibble and shift the lower 28 bits right by three.

Behavior:

- Keeps the top segment nibble and divides the low 28 bits by eight.

Parameters:

- `value`: Bit address.

Returns: The byte address.

### Polytrak2_BitAddressToWordAddress

```c
unsigned int Polytrak2_BitAddressToWordAddress(unsigned int bitAddress);
```

Repack the low address bits while retaining the high nibble.

Behavior:

- Keeps the top segment nibble and takes the low 28 bits with the five bit position cleared, divided by eight.

Parameters:

- `bitAddress`: Bit address.

Returns: The word aligned byte address.

### Polytrak2_ReadBitsAtAddress

```c
int Polytrak2_ReadBitsAtAddress(int bitAddress, unsigned int width);
```

Reads a bit field from a bit address without advancing.

Behavior:

- Fetches the word and the following word, shifts to the bit offset, and masks to the width unless it is 32.

Parameters:

- `bitAddress`: Address of the first bit.
- `width`: Number of bits to read.

Returns: The field value.

### Polytrak2_WriteBitsAtAddress

```c
void Polytrak2_WriteBitsAtAddress(u32 bitAddress, u32 bitCount, u32 fieldValue);
```

Writes a bit field at a bit address.

Behavior:

- Masks the value to the count, merges it into the word at the bit offset, and carries any overflow bits into the next word.

Parameters:

- `bitAddress`: Address of the first bit.
- `bitCount`: Number of bits to write.
- `fieldValue`: Value to store.

### Polytrak2_ReadBitsAndAdvance

```c
u32 Polytrak2_ReadBitsAndAdvance(u32 *stream, u32 width);
```

Reads a bit field from a cursor and advances it.

Behavior:

- Fetches the field at the cursor like Polytrak2_ReadBitsAtAddress and moves the cursor by the width.

Parameters:

- `stream`: Bit cursor, advanced by width.
- `width`: Number of bits to read.

Returns: The field value.

### Polytrak2_WriteBitsAndAdvance

```c
void Polytrak2_WriteBitsAndAdvance(u32 *bitCursor, u32 bitCount, u32 fieldValue);
```

Writes a bit field at a cursor and advances it.

Behavior:

- Merges the masked value into the words at the cursor, carrying overflow into the next word, then moves the cursor by the bit count.

Parameters:

- `bitCursor`: Bit cursor, advanced by bitCount.
- `bitCount`: Number of bits to write.
- `fieldValue`: Value to store.

### Polytrak2_ComputeQuantizationRange

```c
Polytrak2QuantizationRange Polytrak2_ComputeQuantizationRange(f32 minimumValue, f32 maximumValue, f32 maximumError);
```

Chooses the bit width that quantizes a range within a maximum error.

Behavior:

- Stores the minimum as the start and the span as the delta. The span over twice the error, rounded up plus one, gives the level count, and the bit width is the number of bits needed to hold it.

Parameters:

- `minimumValue`: Lowest value of the range.
- `maximumValue`: Highest value of the range.
- `maximumError`: Largest allowed quantization error.

Returns: The range with start, delta and bit width.

### write_bits_polytrak2_decodescalarsamples_data

```c
inline static void write_bits_polytrak2_decodescalarsamples_data(u32 value, u32 bitAddress, u32 bitWidth);
```

Writes a bit field into packed words, splitting it over two words when it crosses a boundary.

Parameters:

- `value`: Value to store, cut to the field width.
- `bitAddress`: Bit address of the field.
- `bitWidth`: Field width in bits.

### decode

```c
static inline f32 decode(s32 bitAddress, Polytrak2QuantizationRange range);
```

Reads a bit field from packed words and scales it into its range.

Parameters:

- `bitAddress`: Bit address of the field.
- `range`: Start, span and bit width of the field.

Returns: The decoded value.

### Polytrak2_ReadQuantizedFloatAtAddress

```c
f32 Polytrak2_ReadQuantizedFloatAtAddress(s32 bitAddress, Polytrak2QuantizationRange range);
```

Reads a quantized float at a bit address.

Behavior:

- Reads the field of the range's width, converts it to a fraction of the largest field value, then scales by the delta and adds the start.

Parameters:

- `bitAddress`: Address of the first bit.
- `range`: Quantization range with start, delta and bit width.

Returns: The decoded float.

### Polytrak2_WriteQuantizedFloatAtAddress

```c
void Polytrak2_WriteQuantizedFloatAtAddress(s32 bitAddress, Polytrak2QuantizationRange range, f32 sourceValue);
```

Writes a float as a quantized field at a bit address.

Behavior:

- Maps the value into the range as a fraction of the delta, scales to the largest field value, rounds, and writes the result with the range's bit width.

Parameters:

- `bitAddress`: Address of the first bit.
- `range`: Quantization range with start, delta and bit width.
- `sourceValue`: Float to store.

### Polytrak2_ReadQuantizedFloatAndAdvance

```c
f32 Polytrak2_ReadQuantizedFloatAndAdvance(u32 *stream, Polytrak2QuantizationRange range);
```

Reads a quantized float from a cursor and advances it.

Behavior:

- Decodes the field like Polytrak2_ReadQuantizedFloatAtAddress and moves the cursor by the range's bit width.

Parameters:

- `stream`: Bit cursor, advanced by the bit width.
- `range`: Quantization range with start, delta and bit width.

Returns: The decoded float.

### Polytrak2_InitializeQuantizedArray

```c
void Polytrak2_InitializeQuantizedArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
```

Initialize a packed array and its decoding range.

Behavior:

- Stores the base bit address, the quantization range and the element count.

Parameters:

- `decodeArray`: Array record to fill.
- `baseBitAddress`: Bit address of the first element.
- `valueRange`: Quantization range shared by the elements.
- `elementCount`: Number of elements.

### Polytrak2_GetQuantizedArrayElement

```c
f32 Polytrak2_GetQuantizedArrayElement(DecodeArray *packedArray, s32 elementIndex);
```

Reads one element of a packed quantized float array.

Behavior:

- Decodes the field at the base plus the element index times the bit width.

Parameters:

- `packedArray`: Array record.
- `elementIndex`: Element to read.

Returns: The decoded float.

### Polytrak2_InitializeUnsignedArray

```c
void Polytrak2_InitializeUnsignedArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
```

Initialize a packed array and its decoding range.

Behavior:

- Stores the base bit address, the range whose value is the bit width, and the element count.

Parameters:

- `decodeArray`: Array record to fill.
- `baseBitAddress`: Bit address of the first element.
- `valueRange`: Range whose bit width is the element width.
- `elementCount`: Number of elements.

### Polytrak2_GetUnsignedArrayElement

```c
int Polytrak2_GetUnsignedArrayElement(BitFieldSource *packedArray, int elementIndex);
```

Reads one element of a packed unsigned integer array.

Behavior:

- Reads width bits at the base plus the element index times the width.

Parameters:

- `packedArray`: Array record with base and width.
- `elementIndex`: Element to read.

Returns: The unsigned value.

### Polytrak2_InitializeHighBitsSetArray

```c
void Polytrak2_InitializeHighBitsSetArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
```

Initialize a packed array and its decoding range.

Behavior:

- Stores the base bit address, the range whose value is the bit width, and the element count.

Parameters:

- `decodeArray`: Array record to fill.
- `baseBitAddress`: Bit address of the first element.
- `valueRange`: Range whose bit width is the element width.
- `elementCount`: Number of elements.

### Polytrak2_GetPackedHighBitsSetElement

```c
int Polytrak2_GetPackedHighBitsSetElement(BitFieldSource *packedArray, int elementIndex);
```

Reads one element of a packed array and fills the bits above its width with ones.

Behavior:

- Reads width bits at the base plus the element index times the width and ORs in every bit above the width.

Parameters:

- `packedArray`: Array record with base and width.
- `elementIndex`: Element to read.

Returns: The element with its high bits set.

### Polytrak2_StoreWordAndTriple

```c
void Polytrak2_StoreWordAndTriple(PolytrakWordAndTripleRecord *destination, int wordValue, Triple tripleValue);
```

Store a scalar word plus a three-word record by value.

Behavior:

- Copies the word and the triple into the record fields.

Parameters:

- `destination`: Record to fill.
- `wordValue`: Word to store.
- `tripleValue`: Vector to store.

### decode_polytrak2_readquantizedstreamvalue

```c
static inline f32 decode_polytrak2_readquantizedstreamvalue(u32 *stream, Polytrak2QuantizationRange range);
```

Reads the next bit field of a stream, scales it into its range and advances the stream by the field width.

Parameters:

- `stream`: Bit address of the stream, advanced by the call.
- `range`: Start, span and bit width of the field.

Returns: The decoded value.

### Polytrak2_ReadQuantizedStreamValue

```c
f32 Polytrak2_ReadQuantizedStreamValue(LocalDecodeRange *valueStream);
```

Reads the next quantized float of a decode stream.

Behavior:

- Decodes a float with the stream's range from its bit address and advances the address.

Parameters:

- `valueStream`: Stream holding the bit address and range.

Returns: The decoded float.

### Polytrak2_SeekArrayElement

```c
void Polytrak2_SeekArrayElement(unsigned int *record, int index);
```

Advance a record pointer by an indexed number of strides.

Behavior:

- Adds the index times the stride held in the second word to the position held in the first word.

Parameters:

- `record`: Cursor record, position then stride.
- `index`: Element offset to advance by.

### Polytrak2_ReadCursorBits

```c
unsigned int Polytrak2_ReadCursorBits(unsigned int *bitCursor, unsigned int bitCount);
```

Reads a bit field from a bit cursor and advances it.

Behavior:

- Reads the field across two words, masks it to the count unless it is 32, and moves the cursor by the count.

Parameters:

- `bitCursor`: Bit cursor, advanced by bitCount.
- `bitCount`: Number of bits to read.

Returns: The field value.

### Polytrak2_SkipCursorBits

```c
void Polytrak2_SkipCursorBits(int *bitCursor, int bitCount);
```

Skips bits of a bit cursor.

Behavior:

- Adds the bit count to the cursor.

Parameters:

- `bitCursor`: Bit cursor to advance.
- `bitCount`: Number of bits to skip.

### Polytrak2_SampleAnimationCurve

```c
f32 Polytrak2_SampleAnimationCurve(TrackBitarrayExpandCurveSamples *track, f32 time, s32 unusedFirst, s32 unusedSecond);
```

Samples the parsed animation track at the supplied frame time.

Behavior:

- Forwards the time to Polytrak2_EvaluateAnimationCurve. The two trailing arguments are not used.

Parameters:

- `track`: Packed curve track.
- `time`: Time in samples.
- `unusedFirst`: Unused.
- `unusedSecond`: Unused.

Returns: The curve value.

### Polytrak2_InitializeOutputPack

```c
void Polytrak2_InitializeOutputPack(Pack *packBuffer, s32 sectionCount);
```

Prepares an empty output pack with a section table.

Behavior:

- Stores the section count and the offset of the first section after the table, aligned to eight bytes, and marks every following offset as unused with 0xDEADBEEF.

Parameters:

- `packBuffer`: Pack buffer to initialize.
- `sectionCount`: Number of sections the pack will hold.

### Polytrak2_AppendOutputPackSection

```c
char *Polytrak2_AppendOutputPackSection(Pack *pack, const void *source, s32 size);
```

Appends a section to an output pack.

Behavior:

- Finds the first unused offset entry, sets the next offset past the new section, and copies the source bytes into place when a source is given.

Parameters:

- `pack`: Pack to append to.
- `source`: Optional bytes to copy.
- `size`: Size of the section in bytes.

Returns: Address of the new section data.

---

## Related

- Uses: [localdecoderange](../../../Include/Common/localdecoderange.md), [small_records](../../../Include/Common/small_records.md), [Include/Common/stream](../../../Include/Common/stream.md), [Include/Engine/cache](../../../Include/Engine/cache.md), [Include/Game/soundinfo](../../../Include/Game/soundinfo.md), [polytrak2_decodescalarsamples_data](../../../Include/System/polytrak2_decodescalarsamples_data.md), [types](../../../Include/types.md), [Source/Engine/session](../session.md)
- Used By: [BitArray](BitArray.md), [GAState](GAState.md), [gobjinst](../Instance/gobjinst.md)
- Related Blobs: none
