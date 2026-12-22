<!-- cakeunbake:generated, do not edit by hand -->

[Prev](channel.md) | [Up](../../../Home.md) | [Next](sequencer.md)

# decoder

Source: `Source/Engine/Audio/decoder.c`

## Data

### struct HuffmanNode

```c
struct HuffmanNode
```

No docblock yet.

## Functions

### Audio_LoadDecodedSamples

```c
Acmd *Audio_LoadDecodedSamples(ALLoadFilter48_2 *filter, s16 *outp, s32 byteCount, s32 sampleOffset, Acmd *p);
```

No docblock yet.

### Audio_SignExtend

```c
static inline void Audio_SignExtend(u16 *value, u16 width, s16 signExtend);
```

No docblock yet.

### Audio_ReadPackedSamples

```c
u16 Audio_ReadPackedSamples(u16 *out, u16 width, u16 count, s16 signExtend, DecodeState *stream);
```

No docblock yet.

### Audio_CopyPhrase

```c
static inline s16 Audio_CopyPhrase(DecodePhrase *phrase, u16 *out);
```

No docblock yet.

### Audio_DecodeHuffmanSamples

```c
s32 Audio_DecodeHuffmanSamples(DecodeBlock *blocks, u16 *samples, s16 sampleCount, s16 *blocksDone, DecodeState *stream);
```

No docblock yet.

### Audio_DecodeFrame

```c
s16 Audio_DecodeFrame(DecodeState *stream);
```

No docblock yet.

### Audio_InitTransformTables

```c
void Audio_InitTransformTables(void);
```

No docblock yet.

### Audio_InitFftTables

```c
FftTables *Audio_InitFftTables(s32 n);
```

No docblock yet.

### Audio_DequantizeTransformCoefficients

```c
s32 Audio_DequantizeTransformCoefficients(f32 *out, s16 *in);
```

No docblock yet.

### Audio_ComplexFft

```c
void Audio_ComplexFft(f32 *data, s32 count, s32 sign, f32 *cosines, f32 *sines, s32 *reverse);
```

No docblock yet.

### interleaveMirrored

```c
static inline void interleaveMirrored(f32 *dst, f32 *src);
```

No docblock yet.

### rotatePairs

```c
static inline void rotatePairs(f32 *data, f32 *a, f32 *b);
```

No docblock yet.

### transformFft

```c
static inline void transformFft(f32 *data, FftTables *tables, s32 sign);
```

No docblock yet.

### roundToSample

```c
static inline s16 roundToSample(f32 value);
```

No docblock yet.

### Audio_DecodeTransformBlock

```c
void Audio_DecodeTransformBlock(s16 *out, s16 *input);
```

No docblock yet.

### Audio_DecodeFrameOk

```c
u32 Audio_DecodeFrameOk(void *stream);
```

No docblock yet.

### Audio_InitBitReverseOrder

```c
void Audio_InitBitReverseOrder(s32 *permutation, s32 elementCount);
```

No docblock yet.

### Audio_ReorderTransformSamples

```c
void Audio_ReorderTransformSamples(float *output, float *input);
```

Interleave the first and mirrored halves of 128 float pairs.

### Audio_RotateComplexSamples

```c
void Audio_RotateComplexSamples(float *samples, float *rotationReal, float *rotationImaginary);
```

Complex-multiply 128 (re,im) pairs in-place by per-element (a,b) factors.

### Audio_TransformFft

```c
void Audio_TransformFft(f32 *data, FftTables *tables, s32 sign);
```

No docblock yet.

### Audio_QuantizeSampleS16

```c
s16 Audio_QuantizeSampleS16(f32 sample);
```

No docblock yet.

### Audio_InitDecodeStream

```c
u32 Audio_InitDecodeStream(s32 *source, u32 divisor, s32 *first);
```

Initialize the global decoder state and return its scaled period.

### Audio_NextDecodedSampleBlock

```c
void *Audio_NextDecodedSampleBlock(void);
```

No docblock yet.

### Audio_GetDecodeFramesRemaining

```c
unsigned int Audio_GetDecodeFramesRemaining(void);
```

Return the global state word.

### Audio_ClearDecodeFramesRemaining

```c
void Audio_ClearDecodeFramesRemaining(void);
```

Reset the count of audio sample blocks still to decode to zero.

---

## Related

- Uses: [decode](../../../Include/Data/Decode/decode.md), [audio](../../../Include/Engine/Audio/audio.md)
- Used By: none
- Related Blobs: none
