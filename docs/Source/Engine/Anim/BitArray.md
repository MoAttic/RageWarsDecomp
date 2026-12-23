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

No docblock yet.

### Bitarray_ReadStridedFloatSamples

```c
void Bitarray_ReadStridedFloatSamples(s32 bitCursor, CQuatern *sampleRecords, s32 sampleCount);
```

No docblock yet.

### Bitarray_ExpandMotionPack

```c
s32 Bitarray_ExpandMotionPack(void *sourceMotionPack, void *destinationMotionPack);
```

No docblock yet.

### Bitarray_GetCurveBitAddress

```c
int Bitarray_GetCurveBitAddress(char *object);
```

Returns the bit address of the stream segment.

### Bitarray_SeekCurveSegment

```c
void Bitarray_SeekCurveSegment(Stream *compressedCurve, u32 sampleIndex);
```

No docblock yet.

### Bitarray_GetQuantizationBitCount

```c
s32 Bitarray_GetQuantizationBitCount(f32 quantizationError);
```

No docblock yet.

### Bitarray_EvaluateCubicPolynomial

```c
f32 Bitarray_EvaluateCubicPolynomial(s32 constantBits, s32 linearBits, s32 quadraticBits, s32 cubicBits, s32 polynomialDegree, f32 sampleTime);
```

No docblock yet.

### Bitarray_GetWordBitOffset

```c
unsigned int Bitarray_GetWordBitOffset(unsigned int value);
```

Return the low five bits of the supplied value.

### Bitarray_GetRequiredBitCount

```c
u32 Bitarray_GetRequiredBitCount(s32 value);
```

No docblock yet.

---

## Related

- Uses: [rangenode](../../../Include/Render/rangenode.md), [compressed_motion](compressed_motion.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
