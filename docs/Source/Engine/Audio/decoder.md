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

Loads decoded samples into the audio buffer for the RSP.

Behavior:

- Clears the buffer when the table has no base. Otherwise it serves the request in chunks. When the current 256 sample block is used up it decodes the next one through Audio_NextDecodedSampleBlock, and it clears the buffer for the rest when the stream ends. Each chunk is loaded into the buffer with an aligned DMA load command.

Parameters:

- `filter`: Load filter with the table and stream position.
- `outp`: Output buffer address.
- `byteCount`: Number of bytes to load.
- `sampleOffset`: Starting sample offset.
- `p`: Command list cursor.

Returns: The command list cursor after the new commands.

### Audio_SignExtend

```c
static inline void Audio_SignExtend(u16 *value, u16 width, s16 signExtend);
```

Extends the sign of a packed value over its upper bits.

Parameters:

- `value`: Value to extend in place.
- `width`: Width of the packed value in bits.
- `signExtend`: Nonzero when the value is signed.

### Audio_ReadPackedSamples

```c
u16 Audio_ReadPackedSamples(u16 *out, u16 width, u16 count, s16 signExtend, DecodeState *stream);
```

Reads packed bit fields of a given width from a decode stream.

Behavior:

- Refills the 16-bit bit buffer from the stream cursor when empty. For each of the count values it takes the width in bits, joining two words when needed, and sign extends it when asked.

Parameters:

- `out`: Output values.
- `width`: Bits per value.
- `count`: Number of values.
- `signExtend`: Nonzero to sign extend the values.
- `stream`: Decode stream.

Returns: The number of values read.

### Audio_CopyPhrase

```c
static inline s16 Audio_CopyPhrase(DecodePhrase *phrase, u16 *out);
```

Copies the samples of a dictionary phrase to the output.

Parameters:

- `phrase`: Phrase to copy.
- `out`: Output samples.

Returns: Number of samples copied.

### Audio_DecodeHuffmanSamples

```c
s32 Audio_DecodeHuffmanSamples(DecodeBlock *blocks, u16 *samples, s16 sampleCount, s16 *blocksDone, DecodeState *stream);
```

Decodes Huffman coded samples into a sample array.

Behavior:

- Walks the decode tree bit by bit through the bit buffer, refilling 16 bits at a time, and writes a sample per leaf until the requested count is reached. A bad code returns -1.

Parameters:

- `blocks`: Decode tree blocks.
- `samples`: Output samples.
- `sampleCount`: Number of samples wanted.
- `blocksDone`: Receives the number of blocks used.
- `stream`: Decode stream.

Returns: The number of samples decoded, or -1 on a bad code.

### Audio_DecodeFrame

```c
s16 Audio_DecodeFrame(DecodeState *stream);
```

Decodes one transform frame of 256 samples.

Behavior:

- Reads the frame header with 16 six-bit scale values on the first call and advances the block offset. It then decodes 256 Huffman samples after the header. Returns 1 for a complete frame and -1 otherwise.

Parameters:

- `stream`: Decode stream.

Returns: 1 on success, otherwise -1.

### Audio_InitTransformTables

```c
void Audio_InitTransformTables(void);
```

Builds the cosine and sine tables of the audio transform.

Behavior:

- Fills the 128 entry sine, cosine and zero tables from an angle stepped through the coefficient range. It then fills the sum and difference tables of the cosine and sine of a second angle scale.

### Audio_InitFftTables

```c
FftTables *Audio_InitFftTables(s32 n);
```

Builds the tables of a complex FFT of a given size.

Behavior:

- Fills the global table record with the sine and cosine tables for half the size and the bit reversal order of the indexes. It stores the size in the record and returns it.

Parameters:

- `n`: FFT size.

Returns: The tables.

### Audio_DequantizeTransformCoefficients

```c
s32 Audio_DequantizeTransformCoefficients(f32 *out, s16 *in);
```

Expands the quantized transform coefficients of a frame.

Behavior:

- Walks the bands by their end indexes and scales each coefficient by its band step into floats. Bands above the leading upper band are zeroed.

Parameters:

- `out`: Float coefficients.
- `in`: Quantized frame.

Returns: A status value.

### Audio_ComplexFft

```c
void Audio_ComplexFft(f32 *data, s32 count, s32 sign, f32 *cosines, f32 *sines, s32 *reverse);
```

Runs an in-place complex FFT.

Behavior:

- Swaps the data into bit reversed order first. Then it runs the butterfly stages from the widest group, using the cosine and sine tables, for the given direction sign.

Parameters:

- `data`: Interleaved real and imaginary data.
- `count`: Number of complex points.
- `sign`: Transform direction.
- `cosines`: Cosine table.
- `sines`: Sine table.
- `reverse`: Bit reversal order.

### interleaveMirrored

```c
static inline void interleaveMirrored(f32 *dst, f32 *src);
```

Interleaves the front of a block with its mirrored back: even outputs read forward and odd outputs read backward.

Parameters:

- `dst`: Receives 256 values.
- `src`: Holds 256 values.

### rotatePairs

```c
static inline void rotatePairs(f32 *data, f32 *a, f32 *b);
```

Rotates 128 complex pairs in place, each by its own cosine and sine.

Parameters:

- `data`: Pairs of real and imaginary parts.
- `a`: Cosine factors.
- `b`: Sine factors.

### transformFft

```c
static inline void transformFft(f32 *data, FftTables *tables, s32 sign);
```

Runs the complex transform with a table set.

Parameters:

- `data`: Complex samples, transformed in place.
- `tables`: Size, sine, cosine and order tables.
- `sign`: Direction of the transform.

### roundToSample

```c
static inline s16 roundToSample(f32 value);
```

Rounds a float to the nearest sample and clamps it to the signed 16 bit range.

Parameters:

- `value`: Value to round.

Returns: The sample.

### Audio_DecodeTransformBlock

```c
void Audio_DecodeTransformBlock(s16 *out, s16 *input);
```

Decodes one transform block into 256 output samples.

Behavior:

- Builds the transform and FFT tables on first use. It dequantizes the block coefficients, interleaves and rotates them, runs the FFT and writes the scaled and rounded 16-bit output while updating the overlap history.

Parameters:

- `out`: Output samples.
- `input`: Frame data.

### Audio_DecodeFrameOk

```c
u32 Audio_DecodeFrameOk(void *stream);
```

Tests whether a frame decoded successfully.

Behavior:

- Decodes a frame and returns 1 when the result is not negative.

Parameters:

- `stream`: Decode stream.

Returns: 1 on success, otherwise 0.

### Audio_InitBitReverseOrder

```c
void Audio_InitBitReverseOrder(s32 *permutation, s32 elementCount);
```

Builds a bit reversal permutation.

Behavior:

- Fills the permutation with the bit reversed order of the element indexes using the usual counter and carry loop.

Parameters:

- `permutation`: Output permutation.
- `elementCount`: Number of elements.

### Audio_ReorderTransformSamples

```c
void Audio_ReorderTransformSamples(float *output, float *input);
```

Interleave the first and mirrored halves of 128 float pairs.

Behavior:

- For 128 pairs copies each even input sample and the mirrored sample from the other end.

Parameters:

- `output`: Output samples.
- `input`: Input samples.

### Audio_RotateComplexSamples

```c
void Audio_RotateComplexSamples(float *samples, float *rotationReal, float *rotationImaginary);
```

Complex-multiply 128 (re,im) pairs in-place by per-element (a,b) factors.

Behavior:

- Multiplies each complex sample by the matching complex rotation.

Parameters:

- `samples`: Interleaved real and imaginary samples.
- `rotationReal`: Real parts of the rotations.
- `rotationImaginary`: Imaginary parts of the rotations.

### Audio_TransformFft

```c
void Audio_TransformFft(f32 *data, FftTables *tables, s32 sign);
```

Runs the FFT with a table record.

Behavior:

- Calls Audio_ComplexFft with the table's size, cosines, sines and order.

Parameters:

- `data`: Interleaved complex data.
- `tables`: FFT tables.
- `sign`: Transform direction.

### Audio_QuantizeSampleS16

```c
s16 Audio_QuantizeSampleS16(f32 sample);
```

Rounds a float sample to a clamped 16-bit value.

Behavior:

- Adds a rounding bias with the sign of the sample, clamps to the sample maximum or minimum and truncates.

Parameters:

- `sample`: Float sample.

Returns: The 16-bit sample.

### Audio_InitDecodeStream

```c
u32 Audio_InitDecodeStream(s32 *source, u32 divisor, s32 *first);
```

Initialize the global decoder state and return its scaled period.

Behavior:

- Stores the source and reads the three header words and the frame count. It resets the frame header, transform table and bit reader state, returns the first header word in first and the frame count scaled to a duration.

Parameters:

- `source`: Compressed stream.
- `divisor`: Rate divisor for the duration.
- `first`: Receives the first header word.

Returns: The stream duration.

### Audio_NextDecodedSampleBlock

```c
void *Audio_NextDecodedSampleBlock(void);
```

Decodes the next block of the stream.

Behavior:

- Returns null when no frames remain. Otherwise it decodes a frame and its transform block into the next of six rotating output slots, lowers the frame count and returns the slot.

Returns: The slot with the decoded samples, or null.

### Audio_GetDecodeFramesRemaining

```c
unsigned int Audio_GetDecodeFramesRemaining(void);
```

Return the global state word.

Behavior:

- Reads the frame count of the decode state.

Returns: The frames remaining.

### Audio_ClearDecodeFramesRemaining

```c
void Audio_ClearDecodeFramesRemaining(void);
```

Reset the count of audio sample blocks still to decode to zero.

Behavior:

- Sets the frame count of the decode state to zero.

---

## Related

- Uses: [audio_loaddecodedsamples](../../../Include/Common/audio_loaddecodedsamples.md), [lldivresult](../../../Include/Common/lldivresult.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [decode](../../../Include/Data/Decode/decode.md), [audio](../../../Include/Engine/Audio/audio.md)
- Used By: none
- Related Blobs: none
