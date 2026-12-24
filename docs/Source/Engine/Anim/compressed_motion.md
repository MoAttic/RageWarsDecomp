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

Sectioned resource block.

Behavior:

- Offsets MUST be measured from the block start.

### struct ResourceHandle

```c
struct ResourceHandle
```

Resident block of a resource.

Behavior:

- The block MUST be replaced through the resource cache.

## Functions

### unsignedFloat

```c
static __inline__ f32 unsignedFloat(u32 value,const f64 *bias);
```

Converts an unsigned word to a float.

Behavior:

- Converts the word as signed and adds the bias when its top bit is set.

Parameters:

- `value`: Word to convert.
- `bias`: Address of the 2 to the 32 constant.

Returns: The unsigned value as a float.

### Polytrak2_SampleVectorTrack

```c
void Polytrak2_SampleVectorTrack(AnimRef *anim, s32 index, f32 time, CVector3 *out);
```

Samples a translation track of an animation at a time.

Behavior:

- A key of -1 copies the constant vector of the index. Otherwise it scales time by the track rate and blends the two surrounding frames of three floats; a frame at or past the length is replaced by the loop span frame (span 0xFFFF counts as 0).

Parameters:

- `anim`: Animation reference holding the resource.
- `index`: Bone or track index into the key table.
- `time`: Animation time, multiplied by the track rate.
- `out`: Receives the sampled vector.

### Polytrak2_SampleRotationTrack

```c
void Polytrak2_SampleRotationTrack(AnimRef *anim, s32 index, f32 time, CQuatern *out);
```

Samples a rotation track of an animation at a time.

Behavior:

- A key of -1 scales the stored 16 bit quaternion of the index. Otherwise it scales time by the track rate and interpolates the arc between two frames. Past the end, frames wrap to 0 for span 0xFFFF, else frames near the length move to the loop span.

Parameters:

- `anim`: Animation reference holding the resource.
- `index`: Bone or track index into the key table.
- `time`: Animation time, multiplied by the track rate.
- `out`: Receives the quaternion.

### Polytrak2_DecodeScalarSamples

```c
void Polytrak2_DecodeScalarSamples(u32 *stream, ScalarSampleOutput *out, s32 count);
```

Decodes a run of quantized scalar samples from a bit stream.

Behavior:

- Reads the range ends (raw floats when g_motionTrackDecodeTranslation is set, else 6 bit values mapped into the decode range) and a 6 bit width, then stores count values, one per 16 byte record. Writes the advanced cursor back.

Parameters:

- `stream`: Bit cursor, advanced past the samples.
- `out`: First output record.
- `count`: Number of samples.

### Polytrak2_DecodeAndSmoothSampleTracks

```c
s32 Polytrak2_DecodeAndSmoothSampleTracks(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

Pointer hazard: An encoding outside 0 to 2 calls a null decoder.

Decodes every track of an animation section into a sample table (US build).

Behavior:

- Writes the track count and 16 byte per frame offsets, then decodes each channel from the bit stream after skipping 31 bits. Four channel tracks get a circular mean over frames -radius to radius when radius is nonzero, then are normalized as quaternions.

Parameters:

- `source`: Byte address of the encoded track data.
- `buffer`: Output sample table; MUST hold tracks sections of g_motionTrackRotationFrameCount records.
- `tracks`: Number of tracks.
- `channels`: Floats decoded per record, 3 for translation or 4 for rotation.
- `radius`: Smoothing window radius in frames; used only with four channels.
- `encoding`: 0 packed curve, 1 quantized scalar, 2 raw float.

Returns: Always 1.

### Polytrak2_DecodeTrackSectionsEuX

```c
s32 Polytrak2_DecodeTrackSectionsEuX(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

Pointer hazard: An encoding outside 0 to 2 calls a null decoder.

Decodes every track of an animation section into a sample table (EU-X build).

Behavior:

- Writes the track count and 16 byte per frame offsets, then decodes each channel from the bit stream after skipping 31 bits. Four channel tracks get a circular mean over frames -radius to radius when radius is nonzero, then are normalized as quaternions.

Parameters:

- `source`: Byte address of the encoded track data.
- `buffer`: Output sample table; MUST hold tracks sections of g_motionTrackRotationFrameCount records.
- `tracks`: Number of tracks.
- `channels`: Floats decoded per record, 3 for translation or 4 for rotation.
- `radius`: Smoothing window radius in frames; used only with four channels.
- `encoding`: 0 packed curve, 1 quantized scalar, 2 raw float.

Returns: Always 1.

### Polytrak2_DecodeTrackSectionsEu

```c
s32 Polytrak2_DecodeTrackSectionsEu(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

Pointer hazard: An encoding outside 0 to 2 calls a null decoder.

Decodes every track of an animation section into a sample table (EU build).

Behavior:

- Writes the track count and 16 byte per frame offsets, then decodes each channel from the bit stream after skipping 31 bits. Four channel tracks get a circular mean over frames -radius to radius when radius is nonzero, then are normalized as quaternions.

Parameters:

- `source`: Byte address of the encoded track data.
- `buffer`: Output sample table; MUST hold tracks sections of g_motionTrackRotationFrameCount records.
- `tracks`: Number of tracks.
- `channels`: Floats decoded per record, 3 for translation or 4 for rotation.
- `radius`: Smoothing window radius in frames; used only with four channels.
- `encoding`: 0 packed curve, 1 quantized scalar, 2 raw float.

Returns: Always 1.

### Polytrak2_DecodeTrackSections

```c
s32 Polytrak2_DecodeTrackSections(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

Pointer hazard: An encoding outside 0 to 2 calls a null decoder.

Decodes every track of an animation section into a sample table (DE build).

Behavior:

- Writes the track count and 16 byte per frame offsets, then decodes each channel from the bit stream after skipping 31 bits. Four channel tracks get a circular mean over frames -radius to radius when radius is nonzero, then are normalized as quaternions.

Parameters:

- `source`: Byte address of the encoded track data.
- `buffer`: Output sample table; MUST hold tracks sections of g_motionTrackRotationFrameCount records.
- `tracks`: Number of tracks.
- `channels`: Floats decoded per record, 3 for translation or 4 for rotation.
- `radius`: Smoothing window radius in frames; used only with four channels.
- `encoding`: 0 packed curve, 1 quantized scalar, 2 raw float.

Returns: Always 1.

### Polytrak2_ExpandAnimationTracks

```c
s32 Polytrak2_ExpandAnimationTracks(s32 source, AnimationSampleTable *buffer, s32 tracks, s32 channels, s32 radius, s32 encoding);
```

Pointer hazard: An encoding outside 0 to 2 calls a null decoder.

Decodes every track of an animation section into a sample table (US rev 1 build).

Behavior:

- Writes the track count and 16 byte per frame offsets, then decodes each channel from the bit stream after skipping 31 bits. Four channel tracks get a circular mean over frames -radius to radius when radius is nonzero, then are normalized as quaternions.

Parameters:

- `source`: Byte address of the encoded track data.
- `buffer`: Output sample table; MUST hold tracks sections of g_motionTrackRotationFrameCount records.
- `tracks`: Number of tracks.
- `channels`: Floats decoded per record, 3 for translation or 4 for rotation.
- `radius`: Smoothing window radius in frames; used only with four channels.
- `encoding`: 0 packed curve, 1 quantized scalar, 2 raw float.

Returns: Always 1.

### round_up

```c
static inline f32 round_up(f32 x, f32 floor);
```

Rounds a float up to a whole number unless it does not exceed the floor.

Behavior:

- Truncates values not above the floor and returns the ceiling of the others; no side effects.

Parameters:

- `x`: Value to round.
- `floor`: Limit up to which the value is only truncated.

Returns: The whole number as a float.

### Polytrak2_ChooseQuantizedTrackRate

```c
f32 Polytrak2_ChooseQuantizedTrackRate(f32 amount, f32 period);
```

Chooses the rate used to quantize a track.

Behavior:

- Computes amount over period times g_motionQuantizedRateScale, rounded up, then retries with the fallback scale; reads the rate globals only.

Parameters:

- `amount`: Quantity to cover.
- `period`: Length it covers.

Returns: g_motionQuantizedRateZero[0] when amount equals it or period is at or below the threshold; else the first rounded ratio below g_motionMinimumQuantizedRate, or amount.

### resource_begin

```c
static inline void resource_begin(ResourceBlock *block, s32 count, s32 bytes);
```

Starts a resource block with an empty section table.

Behavior:

- Stores the count and first offset and writes 0xDEADBEEF into offsets 1 to count.

Parameters:

- `block`: Block to start; MUST hold count + 1 offsets.
- `count`: Number of sections, at least 1.
- `bytes`: Offset of the first section.

### resource_reserve

```c
static inline char *resource_reserve(ResourceBlock *block, s32 bytes);
```

Pointer hazard: The caller MUST NOT reserve more sections than the block count.

Reserves the next section of a resource block.

Behavior:

- Finds the first 0xDEADBEEF offset and sets it to the previous offset plus the size.

Parameters:

- `block`: Block that owns the section.
- `bytes`: Size of the section.

Returns: Address of the reserved section.

### resource_copy

```c
static inline void resource_copy(ResourceBlock *block, void *from, s32 bytes);
```

Reserves the next section of a block and fills it from a source.

Behavior:

- Reserves the section and copies bytes into it when from is non-null.

Parameters:

- `block`: Block that owns the section.
- `from`: Source bytes, or null to leave the section unwritten.
- `bytes`: Size of the section.

### motion_storage

```c
static inline s32 motion_storage(s32 channels, s32 frames);
```

Computes the storage of a decoded sample table.

Behavior:

- Adds an 8 byte aligned offset table to sixteen bytes per track and frame.

Parameters:

- `channels`: Number of tracks.
- `frames`: Frames per track.

Returns: Size in bytes.

### Polytrak2_RebuildExpandedAnimationResource

```c
void Polytrak2_RebuildExpandedAnimationResource(s32 cacheContext, ResourceHandle **handle);
```

Cache load callback that replaces a packed animation resource with a decoded copy.

Behavior:

- Unpacks the resource, sets the frame globals and header frame count and step, allocates a new pack and decodes the translation and rotation tracks into its motion section. The handle gets the new block, or null if allocation or decoding fails.

Parameters:

- `cacheContext`: Not used.
- `handle`: Handle of the animation resource.

Note: The frame step is (frames - 1) / (frames - 1), so it is always 1.

### Polytrak2_DecodeCubicSegment

```c
void Polytrak2_DecodeCubicSegment(Curve *compressedCurve);
```

Loads the cubic coefficients of the curve's current segment.

Behavior:

- Reads a 6 bit sample count and four values, derives the cubic coefficients, scales them by the value range and sample span and stores them on the curve. A zero value width moves half the range into the base value and zeroes the range.

Parameters:

- `compressedCurve`: Curve whose segmentIndex selects the segment.

### seek

```c
static inline void seek(Stream *compressedCurve, u32 sampleIndex);
```

Pointer hazard: There is no check against the segment count; a sample past the curve reads beyond it.

Moves a curve stream to the segment holding a sample.

Behavior:

- Walks the 6 bit sample counts forward from the current segment, or from the first for an earlier sample, and decodes the segment reached.

Parameters:

- `compressedCurve`: Curve stream to move.
- `sampleIndex`: Sample to reach.

### evaluate

```c
static inline float evaluate(Poly p,float t);
```

Evaluates a cubic polynomial.

Behavior:

- Returns a + bt + ct^2 + dt^3; no side effects.

Parameters:

- `p`: Coefficients from constant to cubic.
- `t`: Parameter.

Returns: The value of the polynomial.

### Polytrak2_InitializePackedCurve

```c
void Polytrak2_InitializePackedCurve(PackedCurveSegment *curve, u32 *stream);
```

Reads a packed curve header and decodes its first segment.

Behavior:

- Reads a 6 bit segment count, the range ends (raw floats in translation mode, else 6 bit values mapped into the decode range) and a 6 bit value width, then decodes segment 0. Writes the cursor, at the first segment, back.

Parameters:

- `curve`: Curve record to fill.
- `stream`: Bit cursor, advanced past the header.

### Polytrak2_EvaluateAnimationCurve

```c
float Polytrak2_EvaluateAnimationCurve(Stream *stream, float time);
```

Evaluates a packed curve at a time.

Behavior:

- Seeks the segment holding the integer part of the time, updating the stream, and evaluates its cubic at the offset into it.

Parameters:

- `stream`: Packed curve stream.
- `time`: Time in samples, not negative.

Returns: The curve value.

### write_bits

```c
inline static void write_bits(u32 value, u32 bitAddress, u32 width);
```

Writes a bit field into packed words.

Behavior:

- Merges the masked value into the addressed word and the following word.

Parameters:

- `value`: Value to store, cut to the width.
- `bitAddress`: Bit address of the field.
- `width`: Field width in bits, below 32.

### writeQuantized

```c
static inline void writeQuantized(u32 bitAddress, Polytrak2QuantizationRange range, f32 value);
```

Quantizes a float into a range and writes it as a bit field.

Behavior:

- Scales the value by the range, adds the rounding bias, floors it and writes it at the address.

Parameters:

- `bitAddress`: Bit address of the field.
- `range`: Start, span and bit width.
- `value`: Value to store.

### Polytrak2_WriteQuantizedFloatAndAdvance

```c
void Polytrak2_WriteQuantizedFloatAndAdvance(u32 *stream, Polytrak2QuantizationRange range, f32 value);
```

Writes a quantized float to a bit stream and advances the cursor.

Behavior:

- Writes the value at the cursor with the range's bit width, then adds that width to the cursor.

Parameters:

- `stream`: Bit cursor.
- `range`: Start, span and bit width.
- `value`: Float to store.

### Polytrak2_GetResidentResource

```c
void *Polytrak2_GetResidentResource(AnimRef *object);
```

Returns the resident data of an animation resource.

Behavior:

- Dereferences the data handle once; no side effects.

Parameters:

- `object`: Animation reference.

Returns: The resource data pointer.

### Polytrak2_InterpolateJointTranslation

```c
void Polytrak2_InterpolateJointTranslation(AnimInfo *animationLinks, s32 jointIndex, Triple *translationOut);
```

Computes one joint's translation for the current frame pair.

Behavior:

- A translation index of -1 copies the joint's initial position. Otherwise it blends the two selected frames of the joint's track by frameBlend.

Parameters:

- `animationLinks`: Frame selection and track tables.
- `jointIndex`: Joint to evaluate.
- `translationOut`: Receives the translation.

### Polytrak2_InterpolateJointQuaternion

```c
void Polytrak2_InterpolateJointQuaternion(AnimInfo *animationLinks, s32 jointIndex, CQuatern *cQuatern);
```

Computes one joint's rotation for the current frame pair.

Behavior:

- A rotation index of -1 scales the joint's 16 bit initial orientation to floats. Otherwise it interpolates the arc between the two selected frames of the joint's track by frameBlend.

Parameters:

- `animationLinks`: Frame selection and track tables.
- `jointIndex`: Joint to evaluate.
- `cQuatern`: Receives the rotation.

### Polytrak2_UnpackUnitValue

```c
float Polytrak2_UnpackUnitValue(float value, int bits);
```

Scales a bit field value to the range zero to one.

Behavior:

- Divides by the largest number the width holds.

Parameters:

- `value`: Unsigned field value as a float.
- `bits`: Field width, 1 to 31.

Returns: The fraction.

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

Pointer hazard: High address bits above 1/8 of the 28 bit space are lost.

Converts a byte address into a bit address.

Behavior:

- Keeps the top nibble and multiplies the low 28 bits by eight.

Parameters:

- `byteAddress`: Byte address.

Returns: The bit address.

### Polytrak2_BitAddressToByteAddress

```c
unsigned int Polytrak2_BitAddressToByteAddress(unsigned int value);
```

Converts a bit address back into a byte address.

Behavior:

- Keeps the top nibble and divides the low 28 bits by eight.

Parameters:

- `value`: Bit address.

Returns: The byte address.

### Polytrak2_BitAddressToWordAddress

```c
unsigned int Polytrak2_BitAddressToWordAddress(unsigned int bitAddress);
```

Converts a bit address into the byte address of its 32 bit word.

Behavior:

- Keeps the top nibble, clears the five bit position and divides the low bits by eight.

Parameters:

- `bitAddress`: Bit address.

Returns: The word address.

### Polytrak2_ReadBitsAtAddress

```c
int Polytrak2_ReadBitsAtAddress(int bitAddress, unsigned int width);
```

Reads a bit field from a bit address.

Behavior:

- Reads the addressed word and the next, shifts to the offset and masks widths below 32.

Parameters:

- `bitAddress`: Address of the first bit.
- `width`: Number of bits, up to 32.

Returns: The field value.

### Polytrak2_WriteBitsAtAddress

```c
void Polytrak2_WriteBitsAtAddress(u32 bitAddress, u32 bitCount, u32 fieldValue);
```

Writes a bit field at a bit address.

Behavior:

- Merges the masked value into the addressed word and carries overflow bits into the next one.

Parameters:

- `bitAddress`: Address of the first bit.
- `bitCount`: Number of bits, below 32.
- `fieldValue`: Value to store.

### Polytrak2_ReadBitsAndAdvance

```c
u32 Polytrak2_ReadBitsAndAdvance(u32 *stream, u32 width);
```

Reads a bit field from a cursor and advances it.

Behavior:

- Reads two words at the cursor, extracts the field and adds the width to the cursor.

Parameters:

- `stream`: Bit cursor.
- `width`: Number of bits, up to 32.

Returns: The field value.

### Polytrak2_WriteBitsAndAdvance

```c
void Polytrak2_WriteBitsAndAdvance(u32 *bitCursor, u32 bitCount, u32 fieldValue);
```

Writes a bit field at a cursor and advances it.

Behavior:

- Merges the masked value into the words at the cursor, then adds the bit count to the cursor.

Parameters:

- `bitCursor`: Bit cursor.
- `bitCount`: Number of bits, below 32.
- `fieldValue`: Value to store.

### Polytrak2_ComputeQuantizationRange

```c
Polytrak2QuantizationRange Polytrak2_ComputeQuantizationRange(f32 minimumValue, f32 maximumValue, f32 maximumError);
```

Chooses the bit width that quantizes a range within a maximum error.

Behavior:

- Takes span over twice the error, rounded up, plus one as the level count and uses the bits needed to index that many levels.

Parameters:

- `minimumValue`: Lowest value.
- `maximumValue`: Highest value.
- `maximumError`: Largest allowed error, above 0.

Returns: Range with start, span and bit width.

### write_bits_polytrak2_decodescalarsamples_data

```c
inline static void write_bits_polytrak2_decodescalarsamples_data(u32 value, u32 bitAddress, u32 bitWidth);
```

Writes a bit field into packed words.

Behavior:

- Merges the masked value into the addressed word and the following word.

Parameters:

- `value`: Value to store, cut to the width.
- `bitAddress`: Bit address of the field.
- `bitWidth`: Field width, below 32.

### decode

```c
static inline f32 decode(s32 bitAddress, Polytrak2QuantizationRange range);
```

Reads a bit field and scales it into its range.

Behavior:

- Reads two words at the address and maps the unsigned field linearly onto the range.

Parameters:

- `bitAddress`: Bit address of the field.
- `range`: Start, span and bit width.

Returns: The decoded value.

### Polytrak2_ReadQuantizedFloatAtAddress

```c
f32 Polytrak2_ReadQuantizedFloatAtAddress(s32 bitAddress, Polytrak2QuantizationRange range);
```

Reads a quantized float at a bit address.

Behavior:

- Reads a field of the range width, divides by the largest field value, scales by the span and adds the start.

Parameters:

- `bitAddress`: Address of the first bit.
- `range`: Start, span and bit width.

Returns: The decoded float.

### Polytrak2_WriteQuantizedFloatAtAddress

```c
void Polytrak2_WriteQuantizedFloatAtAddress(s32 bitAddress, Polytrak2QuantizationRange range, f32 sourceValue);
```

Pointer hazard: Values outside the range are not clamped.

Writes a float as a quantized field at a bit address.

Behavior:

- Scales the value to the largest field value, adds 0.5, floors it and writes the range's bit width.

Parameters:

- `bitAddress`: Address of the first bit.
- `range`: Start, span and bit width.
- `sourceValue`: Float to store.

### Polytrak2_ReadQuantizedFloatAndAdvance

```c
f32 Polytrak2_ReadQuantizedFloatAndAdvance(u32 *stream, Polytrak2QuantizationRange range);
```

Reads a quantized float from a cursor and advances it.

Behavior:

- Decodes the field at the cursor and adds the range's bit width to it.

Parameters:

- `stream`: Bit cursor.
- `range`: Start, span and bit width.

Returns: The decoded float.

### Polytrak2_InitializeQuantizedArray

```c
void Polytrak2_InitializeQuantizedArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
```

Initialises a packed array of quantized floats.

Behavior:

- Stores the base bit address, the range and the element count.

Parameters:

- `decodeArray`: Record to fill.
- `baseBitAddress`: Bit address of element 0.
- `valueRange`: Range shared by the elements.
- `elementCount`: Number of elements.

### Polytrak2_GetQuantizedArrayElement

```c
f32 Polytrak2_GetQuantizedArrayElement(DecodeArray *packedArray, s32 elementIndex);
```

Reads one element of a packed quantized float array.

Behavior:

- Decodes the field at base plus index times width; the index is not checked.

Parameters:

- `packedArray`: Array record.
- `elementIndex`: Element to read.

Returns: The decoded float.

### Polytrak2_InitializeUnsignedArray

```c
void Polytrak2_InitializeUnsignedArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
```

Initialises a packed array of unsigned integers.

Behavior:

- Stores the base bit address, the range whose value is the bit width and the element count.

Parameters:

- `decodeArray`: Record to fill.
- `baseBitAddress`: Bit address of element 0.
- `valueRange`: Range whose bit width is the element width.
- `elementCount`: Number of elements.

### Polytrak2_GetUnsignedArrayElement

```c
int Polytrak2_GetUnsignedArrayElement(BitFieldSource *packedArray, int elementIndex);
```

Reads one element of a packed unsigned integer array.

Behavior:

- Reads width bits at base plus index times width; the index is not checked.

Parameters:

- `packedArray`: Array record.
- `elementIndex`: Element to read.

Returns: The unsigned field value.

### Polytrak2_InitializeHighBitsSetArray

```c
void Polytrak2_InitializeHighBitsSetArray(DecodeArray *decodeArray, int baseBitAddress, Polytrak2QuantizationRange valueRange, int elementCount);
```

Initialises a packed array whose elements read with their high bits set.

Behavior:

- Stores the base bit address, the range whose value is the bit width and the element count.

Parameters:

- `decodeArray`: Record to fill.
- `baseBitAddress`: Bit address of element 0.
- `valueRange`: Range whose bit width is the element width.
- `elementCount`: Number of elements.

### Polytrak2_GetPackedHighBitsSetElement

```c
int Polytrak2_GetPackedHighBitsSetElement(BitFieldSource *packedArray, int elementIndex);
```

Reads one packed element with every bit above its width set.

Behavior:

- Reads width bits at base plus index times width and ORs in -1 shifted by the width.

Parameters:

- `packedArray`: Array record; width MUST be below 32.
- `elementIndex`: Element to read.

Returns: The element with its high bits set.

### Polytrak2_StoreWordAndTriple

```c
void Polytrak2_StoreWordAndTriple(PolytrakWordAndTripleRecord *destination, int wordValue, Triple tripleValue);
```

Stores a word and a vector into a record.

Behavior:

- Copies both values into the record fields.

Parameters:

- `destination`: Record to fill.
- `wordValue`: Word to store.
- `tripleValue`: Vector to store.

### decode_polytrak2_readquantizedstreamvalue

```c
static inline f32 decode_polytrak2_readquantizedstreamvalue(u32 *stream, Polytrak2QuantizationRange range);
```

Reads the next quantized field of a stream and advances it.

Behavior:

- Decodes the field into the range and adds the bit width to the cursor.

Parameters:

- `stream`: Bit cursor.
- `range`: Start, span and bit width.

Returns: The decoded value.

### Polytrak2_ReadQuantizedStreamValue

```c
f32 Polytrak2_ReadQuantizedStreamValue(LocalDecodeRange *valueStream);
```

Reads the next quantized float of a decode stream.

Behavior:

- Decodes with the stream's range at its bit address and advances the address.

Parameters:

- `valueStream`: Stream holding the bit address and range.

Returns: The decoded float.

### Polytrak2_SeekArrayElement

```c
void Polytrak2_SeekArrayElement(unsigned int *record, int index);
```

Advances a cursor by a number of strides.

Behavior:

- Adds index times the stride (second word) to the position (first word).

Parameters:

- `record`: Cursor record of position and stride.
- `index`: Number of strides.

### Polytrak2_ReadCursorBits

```c
unsigned int Polytrak2_ReadCursorBits(unsigned int *bitCursor, unsigned int bitCount);
```

Reads a bit field from a bit cursor and advances it.

Behavior:

- Reads two words at the cursor, extracts the field and adds the count to the cursor.

Parameters:

- `bitCursor`: Bit cursor.
- `bitCount`: Number of bits, up to 32.

Returns: The field value.

### Polytrak2_SkipCursorBits

```c
void Polytrak2_SkipCursorBits(int *bitCursor, int bitCount);
```

Skips bits of a bit cursor.

Behavior:

- Adds the bit count to the cursor.

Parameters:

- `bitCursor`: Bit cursor.
- `bitCount`: Number of bits.

### Polytrak2_SampleAnimationCurve

```c
f32 Polytrak2_SampleAnimationCurve(TrackBitarrayExpandCurveSamples *track, f32 time, s32 unusedFirst, s32 unusedSecond);
```

Samples a packed animation curve at a frame time.

Behavior:

- Forwards to Polytrak2_EvaluateAnimationCurve, which may advance the track's current segment.

Parameters:

- `track`: Packed curve track.
- `time`: Time in samples.
- `unusedFirst`: Not used.
- `unusedSecond`: Not used.

Returns: The curve value.

### Polytrak2_InitializeOutputPack

```c
void Polytrak2_InitializeOutputPack(Pack *packBuffer, s32 sectionCount);
```

Prepares an empty output pack with a section table.

Behavior:

- Stores the count, the 8 byte aligned offset of the first section and 0xDEADBEEF in the other offsets.

Parameters:

- `packBuffer`: Pack to initialize; MUST hold sectionCount + 1 offsets.
- `sectionCount`: Number of sections.

### Polytrak2_AppendOutputPackSection

```c
char *Polytrak2_AppendOutputPackSection(Pack *pack, const void *source, s32 size);
```

Pointer hazard: Appending past the section count overwrites memory after the offset table.

Appends a section to an output pack.

Behavior:

- Finds the first unused offset, sets it past the new section without alignment and copies the source when given.

Parameters:

- `pack`: Pack to append to.
- `source`: Bytes to copy, or null.
- `size`: Size of the section in bytes.

Returns: Address of the new section.

---

## Related

- Uses: [localdecoderange](../../../Include/Common/localdecoderange.md), [small_records](../../../Include/Common/small_records.md), [Include/Common/stream](../../../Include/Common/stream.md), [Include/Engine/cache](../../../Include/Engine/cache.md), [Include/Game/soundinfo](../../../Include/Game/soundinfo.md), [polytrak2_decodescalarsamples_data](../../../Include/System/polytrak2_decodescalarsamples_data.md), [types](../../../Include/types.md), [Source/Engine/session](../session.md)
- Used By: [BitArray](BitArray.md), [GAState](GAState.md), [gobjinst](../Instance/gobjinst.md)
- Related Blobs: none
