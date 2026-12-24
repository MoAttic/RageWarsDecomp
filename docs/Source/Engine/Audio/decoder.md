<!-- cakeunbake:generated, do not edit by hand -->

[Prev](channel.md) | [Up](../../../Home.md) | [Next](sequencer.md)

# decoder

Source: `Source/Engine/Audio/decoder.c`

## Data

### struct HuffmanNode

```c
struct HuffmanNode
```

Node of a Huffman decode tree.

Behavior:

- Holds the two words of one node of the decoder dictionaries.

## Functions

### Audio_LoadDecodedSamples

```c
Acmd *Audio_LoadDecodedSamples(ALLoadFilter48_2 *filter, s16 *outp, s32 byteCount, s32 sampleOffset, Acmd *p);
```

Adds the audio commands that load the next decoded samples of the compressed stream into DMEM.

Behavior:

- Without a table base it only clears the destination. Otherwise it copies the request in chunks, decoding a new 256-sample block through Audio_NextDecodedSampleBlock when the current one is used up (writing it back from the data cache), advancing g_audioTransformInputStream and filter->sample, and emitting aligned load and move commands. When the stream ends the destination is cleared.

Parameters:

- `filter`: Load filter whose table and count of unconsumed block samples are used.
- `outp`: Points to the DMEM destination address.
- `byteCount`: Number of 16-bit samples wanted, despite the name.
- `sampleOffset`: Not read.
- `p`: Next free audio command.

Returns: The position after the commands added.

Note: On the clear paths the length is computed from the full or remaining request.

### Audio_SignExtend

```c
static inline void Audio_SignExtend(u16 *value, u16 width, s16 signExtend);
```

Widens a signed packed value to 16 bits.

Behavior:

- When signExtend is non-zero and the value's sign bit for that width is set, ORs in the upper bits; otherwise leaves it unchanged.

Parameters:

- `value`: Value updated in place.
- `width`: Width of the value in bits, 1 to 16.
- `signExtend`: Non-zero when the value is signed.

### Audio_ReadPackedSamples

```c
u16 Audio_ReadPackedSamples(u16 *out, u16 width, u16 count, s16 signExtend, DecodeState *stream);
```

Pointer hazard: The stream end is not checked.

Reads a run of fixed-width values from the packed 16-bit word stream.

Behavior:

- Loads a word into gPackedWord when no bits are buffered, then extracts count values, continuing into the next word where one straddles a boundary and sign extending on request. Advances stream->cursor and gPackedBitsLeft.

Parameters:

- `out`: Receives count values.
- `width`: Bits per value, up to 16.
- `count`: Number of values.
- `signExtend`: Non-zero to sign extend each value.
- `stream`: Decode state that supplies the words.

Returns: Always 1, so callers' failure checks never fire.

### Audio_CopyPhrase

```c
static inline s16 Audio_CopyPhrase(DecodePhrase *phrase, u16 *out);
```

Expands a dictionary phrase into the output.

Behavior:

- Copies the value of each of the phrase's samples in order.

Parameters:

- `phrase`: Phrase to copy.
- `out`: Output samples; MUST have room for the whole phrase.

Returns: Number of samples copied.

### Audio_DecodeHuffmanSamples

```c
s32 Audio_DecodeHuffmanSamples(DecodeBlock *blocks, u16 *samples, s16 sampleCount, s16 *blocksDone, DecodeState *stream);
```

Pointer hazard: A phrase is copied without checking sampleCount, so it can write past the requested count.

Decodes prefix-coded values from the stream into a sample array.

Behavior:

- Walks each block's tree bit by bit through the global bit buffer. A leaf yields a literal, an escaped raw value, a dictionary phrase, or an end code that zero fills the rest. Moves to the next block's table once a block's sample range is filled.

Parameters:

- `blocks`: Array of blocks, each with a sample range and decode table.
- `samples`: Receives the values.
- `sampleCount`: Number of values wanted.
- `blocksDone`: Receives the number of blocks completed.
- `stream`: Decode state that supplies the words.

Returns: The number of values produced, sampleCount after an end code, or -1 if the bit reader reports failure.

### Audio_DecodeFrame

```c
s16 Audio_DecodeFrame(DecodeState *stream);
```

Decodes one frame of 16 band scales and 256 quantized coefficients.

Behavior:

- The first frame of a stream reads 16 six-bit scales, adds 96 to the first block's offset and skips to the block of kind 0. Later frames decode 16 scale deltas and add them to g_audioDecodeScaleTable. Both then decode 256 coefficients into the frame at offset 0xA0.

Parameters:

- `stream`: Decode state whose frame buffer receives the data.

Returns: 1 on success, -1 when a decode step yields too few values.

### Audio_InitTransformTables

```c
void Audio_InitTransformTables(void);
```

Builds the rotation tables used before and after the inverse transform and clears the overlap history.

Behavior:

- For 128 steps stores the cosine of the stepped angle in g_audioTransformSines, its sine in g_audioTransformCosines and 0 in g_audioTransformZeros. For a second angle stores cosine plus sine in g_audioTransformSums and sine minus cosine in g_audioTransformDifferences.

Note: The array names Sines and Cosines are swapped relative to what they hold.

### Audio_InitFftTables

```c
FftTables *Audio_InitFftTables(s32 n);
```

Builds the twiddle and bit-reversal tables for a complex FFT.

Behavior:

- Fills g_audioTransformBandTables: cosines of the first n / 2 angles in sines, negated sines in cosines, the bit-reversed index order and the size.

Parameters:

- `n`: Number of complex points; a power of two that fits the table record.

Returns: The address of g_audioTransformBandTables.

### Audio_DequantizeTransformCoefficients

```c
s32 Audio_DequantizeTransformCoefficients(f32 *out, s16 *in);
```

Converts the quantized coefficients of a frame to floats.

Behavior:

- For each of 16 bands divides the band's coefficients by the step chosen by its scale index and multiplies by g_audioTransformOutputGain. Then zeroes outputs from g_audioTransformLeadingUpperBand to 255.

Parameters:

- `out`: Receives 256 coefficients.
- `in`: Decoded frame: 16 scale indexes first, coefficients at offset 0xA0.

Returns: Always 1.

### Audio_ComplexFft

```c
void Audio_ComplexFft(f32 *data, s32 count, s32 sign, f32 *cosines, f32 *sines, s32 *reverse);
```

Transforms complex data in place with a radix-2 FFT.

Behavior:

- Puts the points in bit-reversed order, then runs butterfly stages from pairs up to the full length with twiddles taken from the two tables.

Parameters:

- `data`: count interleaved real and imaginary pairs.
- `count`: Number of complex points, a power of two.
- `sign`: Multiplier of the imaginary twiddle part; -1 or 1 selects the direction.
- `cosines`: Real twiddle parts, count / 2 entries.
- `sines`: Imaginary twiddle parts, count / 2 entries.
- `reverse`: Bit-reversed index of each point.

### interleaveMirrored

```c
static inline void interleaveMirrored(f32 *dst, f32 *src);
```

Interleaves even-indexed values with the odd-indexed values taken from the far end.

Behavior:

- For 128 pairs writes src[2i] and src[255 - 2i] to dst.

Parameters:

- `dst`: Receives 256 values; MUST NOT overlap src.
- `src`: Holds 256 values.

### rotatePairs

```c
static inline void rotatePairs(f32 *data, f32 *a, f32 *b);
```

Rotates 128 complex pairs in place, each by its own factor.

Behavior:

- Replaces each pair with its complex product with a[i] + i b[i].

Parameters:

- `data`: 128 pairs of real and imaginary parts.
- `a`: 128 real factors.
- `b`: 128 imaginary factors.

### transformFft

```c
static inline void transformFft(f32 *data, FftTables *tables, s32 sign);
```

Runs the complex transform with a table set.

Behavior:

- Calls Audio_ComplexFft with the record's size and tables.

Parameters:

- `data`: Complex samples, transformed in place.
- `tables`: Size, twiddle and order tables.
- `sign`: Direction of the transform.

### roundToSample

```c
static inline s16 roundToSample(f32 value);
```

Rounds a float to the nearest sample within the signed 16-bit range.

Behavior:

- Rounds half away from zero and clamps to -32768 to 32767.

Parameters:

- `value`: Value to round.

Returns: The sample.

### Audio_DecodeTransformBlock

```c
void Audio_DecodeTransformBlock(s16 *out, s16 *input);
```

Turns one decoded frame into 256 PCM samples by inverse transform and overlap with the previous frame.

Behavior:

- On the first call of a stream builds the transform and FFT tables. Dequantizes, interleaves, pre-rotates, runs a 128-point FFT and post-rotates, then combines the result with the history in g_audioTransformZeros, writes the rounded output and saves the new history.

Parameters:

- `out`: Receives 256 samples.
- `input`: Decode state; the frame starts 12 half words in.

### Audio_DecodeFrameOk

```c
u32 Audio_DecodeFrameOk(void *stream);
```

Decodes a frame and reports success as a boolean.

Behavior:

- Calls Audio_DecodeFrame, with all its stream state effects.

Parameters:

- `stream`: Decode state.

Returns: 1 when the decode result is not negative, otherwise 0.

### Audio_InitBitReverseOrder

```c
void Audio_InitBitReverseOrder(s32 *permutation, s32 elementCount);
```

Builds the bit-reversed index order for an FFT.

Behavior:

- Writes the indices 0 to elementCount - 1 and swaps them into bit-reversed order.

Parameters:

- `permutation`: Receives elementCount words.
- `elementCount`: Number of elements, a power of two.

### Audio_ReorderTransformSamples

```c
void Audio_ReorderTransformSamples(float *output, float *input);
```

Out-of-line form of the sample interleave of the transform.

Behavior:

- For 128 pairs writes input[2i] and input[255 - 2i] to output.

Parameters:

- `output`: Receives 256 values; MUST NOT overlap input.
- `input`: Holds 256 values.

### Audio_RotateComplexSamples

```c
void Audio_RotateComplexSamples(float *samples, float *rotationReal, float *rotationImaginary);
```

Out-of-line form of the per-element complex rotation of the transform.

Behavior:

- Multiplies each of 128 complex pairs in place by its factor.

Parameters:

- `samples`: Interleaved real and imaginary parts.
- `rotationReal`: Real parts of the 128 factors.
- `rotationImaginary`: Imaginary parts of the 128 factors.

### Audio_TransformFft

```c
void Audio_TransformFft(f32 *data, FftTables *tables, s32 sign);
```

Out-of-line form of the table-driven FFT call.

Behavior:

- Calls Audio_ComplexFft with the record's size and tables.

Parameters:

- `data`: Interleaved complex data, transformed in place.
- `tables`: FFT tables.
- `sign`: Transform direction.

### Audio_QuantizeSampleS16

```c
s16 Audio_QuantizeSampleS16(f32 sample);
```

Out-of-line form of the float to 16-bit sample rounding, using the unit's constants.

Behavior:

- Adds or subtracts a rounding bias by the sign, clamps to the sample limits and truncates.

Parameters:

- `sample`: Value to convert.

Returns: The 16-bit sample.

### Audio_InitDecodeStream

```c
u32 Audio_InitDecodeStream(s32 *source, u32 divisor, s32 *first);
```

Starts decoding a compressed stream and reports its sample rate and duration.

Behavior:

- Points g_audioSampleDecodeState at the source and reads its header words (rate, frame count, a third word), then resets the frame header, transform table and bit reader state.

Parameters:

- `source`: Compressed stream; MUST stay valid while it is decoded.
- `divisor`: Playback sample rate in Hz used for the duration; MUST NOT be zero.
- `first`: Receives the header's first word, the stream sample rate.

Returns: Duration in microseconds: frames * 256000000 / divisor.

### Audio_NextDecodedSampleBlock

```c
void *Audio_NextDecodedSampleBlock(void);
```

Decodes the next frame of the current stream into an output slot.

Behavior:

- With frames remaining, decodes a frame, advances the slot counter modulo 6, transforms into that 512-byte slot and lowers the frame count.

Returns: The slot holding 256 samples, or null when no frames remain.

Note: A decode failure is ignored. A slot is reused after six further blocks.

### Audio_GetDecodeFramesRemaining

```c
unsigned int Audio_GetDecodeFramesRemaining(void);
```

Reports how many frames of the current stream remain to be decoded.

Behavior:

- Reads the count in g_audioSampleDecodeState.

Returns: The frames remaining.

### Audio_ClearDecodeFramesRemaining

```c
void Audio_ClearDecodeFramesRemaining(void);
```

Ends the current stream so no further frames are decoded.

Behavior:

- Sets the count in g_audioSampleDecodeState to 0.

---

## Related

- Uses: [audio_loaddecodedsamples](../../../Include/Common/audio_loaddecodedsamples.md), [lldivresult](../../../Include/Common/lldivresult.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [decode](../../../Include/Data/Decode/decode.md), [audio](../../../Include/Engine/Audio/audio.md)
- Used By: none
- Related Blobs: none
