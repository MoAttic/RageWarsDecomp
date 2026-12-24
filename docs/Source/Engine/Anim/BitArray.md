<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../volume.md) | [Up](../../../Home.md) | [Next](GAState.md)

# BitArray

Source: `Source/Engine/Anim/BitArray.c`

## Data

None.

## Functions

### Bitarray_ExpandCurveSamples

```c
void Bitarray_ExpandCurveSamples(char **stream, f32 *out, s32 frames);
```

Decodes one packed animation curve into one float per frame, spaced for four-component records.

Behavior:

- Initializes a packed curve from the bit cursor and samples it at every whole frame, writing each value to every fourth float of the output. Then stores into the cursor the bit address past the curve's segment records, segment count times (four value widths plus six) bits. Depends on the motion decode globals that select the range encoding.

Parameters:

- `stream`: Address of the bit cursor of the curve, advanced past the curve on return.
- `out`: Output floats, written with a stride of four floats.
- `frames`: Number of frames to sample, from frame 0.

### Bitarray_ReadStridedFloatSamples

```c
void Bitarray_ReadStridedFloatSamples(s32 bitCursor, CQuatern *sampleRecords, s32 sampleCount);
```

Decodes an uncompressed track of 32-bit floats into the first component of quaternion records.

Behavior:

- Reads 32 bits per sample through the bit cursor, advancing it, and stores each word unchanged as the float at the start of consecutive records.

Parameters:

- `bitCursor`: Address of the bit cursor word, passed as an integer.
- `sampleRecords`: Output records, one float written per record.
- `sampleCount`: Number of samples to read.

### Bitarray_ExpandMotionPack

```c
s32 Bitarray_ExpandMotionPack(void *sourceMotionPack, void *destinationMotionPack);
```

Expands the translation and rotation tracks of a compressed motion pack into sampled form.

Behavior:

- Sets the motion decode globals (mode, value range and frame scale) and decodes pack section 1 as three-channel translation tracks ranged -2000 to 2000. If that succeeds, it decodes section 2 as four-channel rotation tracks with the rotation range. The track decoder is chosen per game version.

Parameters:

- `sourceMotionPack`: Compressed motion pack; section 0 holds the header.
- `destinationMotionPack`: Pack whose sections 1 and 2 receive the decoded samples.

Returns: 1 when both sections decoded, otherwise 0.

### Bitarray_GetCurveBitAddress

```c
int Bitarray_GetCurveBitAddress(char *object);
```

Gets where the segment records of a compressed curve begin in its bit stream.

Behavior:

- Reads the segment bit address field of the stream. No side effects.

Parameters:

- `object`: Stream record of a compressed curve.

Returns: The segment bit address.

### Bitarray_SeekCurveSegment

```c
void Bitarray_SeekCurveSegment(Stream *compressedCurve, u32 sampleIndex);
```

Pointer hazard: The walk has no segment count check: a sample past the last segment reads beyond the stream and can overrun the 64-entry local count array.

Moves a compressed curve stream to the segment that contains a sample.

Behavior:

- Does nothing when the sample is inside the active segment. Otherwise it walks the six-bit sample counts of the segment records, restarting from the first segment when the sample lies before the active one. On reaching the holding segment, if its index differs from the active one, it stores the new start sample and index and decodes that cubic segment.

Parameters:

- `compressedCurve`: Curve stream to reposition.
- `sampleIndex`: Sample index that the curve must cover. The caller MUST keep it within the curve.

### Bitarray_GetQuantizationBitCount

```c
s32 Bitarray_GetQuantizationBitCount(f32 quantizationError);
```

Pointer hazard: A zero error makes the level count infinite and the loop never ends.

Computes how many bits quantize the unit range within an error bound.

Behavior:

- Returns zero when the error is 0.5 or more. Otherwise the level count is 1 / (2 * error) + 1 and it returns the smallest bit count whose power of two reaches it. A negative error also gives zero.

Parameters:

- `quantizationError`: Largest allowed error on a 0 to 1 value. MUST NOT be zero.

Returns: The bit count.

### Bitarray_EvaluateCubicPolynomial

```c
f32 Bitarray_EvaluateCubicPolynomial(s32 constantBits, s32 linearBits, s32 quadraticBits, s32 cubicBits, s32 polynomialDegree, f32 sampleTime);
```

Evaluates a cubic polynomial whose float coefficients are passed as raw words.

Behavior:

- Reinterprets each coefficient word as a float and returns constant plus linear times t plus quadratic times t squared plus cubic times t cubed. No side effects.

Parameters:

- `constantBits`: Constant coefficient as float bits.
- `linearBits`: Linear coefficient as float bits.
- `quadraticBits`: Quadratic coefficient as float bits.
- `cubicBits`: Cubic coefficient as float bits.
- `polynomialDegree`: Ignored.
- `sampleTime`: Time at which to evaluate.

Returns: The polynomial value.

### Bitarray_GetWordBitOffset

```c
unsigned int Bitarray_GetWordBitOffset(unsigned int value);
```

Gets the position of an absolute bit index within its 32-bit word.

Behavior:

- Masks the value with 0x1F. No side effects.

Parameters:

- `value`: Absolute bit index.

Returns: The bit offset, 0 to 31.

### Bitarray_GetRequiredBitCount

```c
u32 Bitarray_GetRequiredBitCount(s32 value);
```

Computes the rounded-up base 2 logarithm of a value, the bits needed to index that many choices.

Behavior:

- Scans all 32 bits. A value with two or more set bits gives the highest set index plus one; a power of two gives its exponent; 0 and 1 give 0. No side effects.

Parameters:

- `value`: Number of choices, read as a bit pattern.

Returns: The bit count, 0 to 32.

---

## Related

- Uses: [rangenode](../../../Include/Render/rangenode.md), [compressed_motion](compressed_motion.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
