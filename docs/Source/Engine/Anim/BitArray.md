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

Decodes one packed animation curve into evenly strided float samples.

Behavior:

- Initializes a packed curve from the stream cursor and samples it at each frame index, writing every fourth float of the output. Then advances the stream cursor past the curve's segment records, stride times keys times four plus six bits each.

Parameters:

- `stream`: Cursor to the packed curve, advanced past it on return.
- `out`: Output float array, written with a stride of four floats.
- `frames`: Number of frames to sample.

### Bitarray_ReadStridedFloatSamples

```c
void Bitarray_ReadStridedFloatSamples(s32 bitCursor, CQuatern *sampleRecords, s32 sampleCount);
```

Reads raw 32-bit floats from a bit cursor into quaternion records.

Behavior:

- Reads 32 bits per sample from the bit cursor and stores each as a float in the first component of consecutive records.

Parameters:

- `bitCursor`: Bit cursor to read from.
- `sampleRecords`: Output records, one float written per record.
- `sampleCount`: Number of samples to read.

### Bitarray_ExpandMotionPack

```c
s32 Bitarray_ExpandMotionPack(void *sourceMotionPack, void *destinationMotionPack);
```

Expands the translation and rotation sections of a compressed motion pack.

Behavior:

- Locates the header and the translation and rotation sections of both packs. It decodes the translation tracks with three channels and the quantization range of the translation scale, and stops with zero if that fails. Then it decodes the rotation tracks with four channels and the rotation range and returns whether that succeeded. The decoder routine is chosen per game version.

Parameters:

- `sourceMotionPack`: Compressed motion pack to read.
- `destinationMotionPack`: Pack whose sections receive the decoded samples.

Returns: Nonzero when both sections decoded.

### Bitarray_GetCurveBitAddress

```c
int Bitarray_GetCurveBitAddress(char *object);
```

Returns the bit address of the stream segment.

Behavior:

- Reads the segment bit address field of the stream.

Parameters:

- `object`: Stream record of a compressed curve.

Returns: The segment bit address.

### Bitarray_SeekCurveSegment

```c
void Bitarray_SeekCurveSegment(Stream *compressedCurve, u32 sampleIndex);
```

Moves a compressed curve stream to the segment that contains a sample.

Behavior:

- Does nothing when the sample is inside the active segment. Otherwise it walks the six-bit sample counts of the segment records, restarting from the first segment when the sample lies before the active one. It stops at the segment holding the sample and decodes its cubic segment when the segment index changed.

Parameters:

- `compressedCurve`: Curve stream to reposition.
- `sampleIndex`: Sample index that the curve must cover.

### Bitarray_GetQuantizationBitCount

```c
s32 Bitarray_GetQuantizationBitCount(f32 quantizationError);
```

Computes how many bits are needed to quantize a value within an error bound.

Behavior:

- Returns zero when the error is at or above the table limit. Otherwise it computes the number of levels as the range over twice the error plus the range, and returns the smallest bit count whose power of two reaches that level count.

Parameters:

- `quantizationError`: Allowed quantization error.

Returns: The bit count.

### Bitarray_EvaluateCubicPolynomial

```c
f32 Bitarray_EvaluateCubicPolynomial(s32 constantBits, s32 linearBits, s32 quadraticBits, s32 cubicBits, s32 polynomialDegree, f32 sampleTime);
```

Evaluates a cubic polynomial from four float coefficients passed as raw bits.

Behavior:

- Reinterprets each coefficient word as a float and returns constant plus linear times t plus quadratic times t squared plus cubic times t cubed. The degree argument is not used.

Parameters:

- `constantBits`: Constant coefficient as float bits.
- `linearBits`: Linear coefficient as float bits.
- `quadraticBits`: Quadratic coefficient as float bits.
- `cubicBits`: Cubic coefficient as float bits.
- `polynomialDegree`: Unused.
- `sampleTime`: Time at which to evaluate.

Returns: The polynomial value.

### Bitarray_GetWordBitOffset

```c
unsigned int Bitarray_GetWordBitOffset(unsigned int value);
```

Return the low five bits of the supplied value.

Behavior:

- Masks the value with 0x1F.

Parameters:

- `value`: Absolute bit index.

Returns: The low five bits.

### Bitarray_GetRequiredBitCount

```c
u32 Bitarray_GetRequiredBitCount(s32 value);
```

Computes the number of bits needed to hold a value.

Behavior:

- Finds the highest set bit. A value with two or more set bits returns that index plus one, while a value with a single bit or none returns the index of that bit, so a power of two returns its exponent.

Parameters:

- `value`: Value to measure.

Returns: The bit count.

---

## Related

- Uses: [rangenode](../../../Include/Render/rangenode.md), [compressed_motion](compressed_motion.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
