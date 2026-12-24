<!-- cakeunbake:generated, do not edit by hand -->

[Prev](control.md) | [Up](../../Home.md) | [Next](defs.md)

# curve

Source: `Source/Engine/curve.c`

## Data

None.

## Functions

### skip_sample_bits

```c
static inline void skip_sample_bits(s32 width);
```

Consumes bits of the shared sample delta stream.

Behavior:

- Shifts the sample bit window down and lowers its count. When fewer than 25 bits remain it appends one byte from the sample cursor and advances the cursor.

Parameters:

- `width`: Number of bits to drop, at most 8 so that one byte refills the window.

### read_predictor_code

```c
static inline u32 read_predictor_code(void);
```

Takes the next predictor code from the control stream.

Behavior:

- Removes the low six bits of the predictor window and, when fewer than 25 bits remain, appends one byte from the predictor cursor and advances it.

Returns: Six bits: a 4 bit delta shift in bits 0 to 3 and a 2 bit coefficient pair index in bits 4 and 5.

### read_scaled_delta

```c
static inline s32 read_scaled_delta(s32 width, s32 shift);
```

Takes a signed delta from the sample stream and scales it by a power of two.

Behavior:

- Reads the low bits of the sample window, consumes them, sign-extends the field and multiplies it by two to the shift.

Parameters:

- `width`: Width of the delta in bits.
- `shift`: Power of two that scales it, 0 to 15.

Returns: The scaled signed delta.

### Curve_DecodeThreeBitSamples

```c
void Curve_DecodeThreeBitSamples(s16 *out, s32 count);
```

Pointer hazard: Both bit streams are globals that the caller MUST prime first; the routine is not reentrant.

Decodes one audio channel of three-bit delta samples into 16-bit PCM.

Behavior:

- Takes 8 bits as the signed high byte of the starting sample. Every 4 outputs use one predictor code (coefficient pair and shift), and each takes a 3-bit delta. The scaled delta plus a two-tap Q16 prediction of past differences is added to a running sample, written clamped to 16 bits. Consumes both global streams.

Parameters:

- `out`: Destination for count 16-bit samples.
- `count`: Number of samples to decode.

Note: Only the written value is clamped; the running sample keeps its unclamped value.

### Curve_DecodePackedChannels

```c
s32 Curve_DecodePackedChannels(s32 *channels, void *encoded, s32 channelCount);
```

Pointer hazard: Writes the global bit stream state and reads ahead up to four bytes past the consumed data.

Decodes a packed multi-channel audio block of three-bit deltas.

Behavior:

- Reads the big-endian sample count and primes the sample bit stream just past the control bits (six per group of four samples). Then for each channel it rewinds the control stream, so all channels share the predictor codes, and decodes with Curve_DecodeThreeBitSamples; the sample stream runs on between channels.

Parameters:

- `channels`: Array of channelCount output buffer addresses, each holding the sample count of s16 values.
- `encoded`: Packed block starting with the 16-bit sample count.
- `channelCount`: Number of channels to decode.

Returns: Samples decoded per channel.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
