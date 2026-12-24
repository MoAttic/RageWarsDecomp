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

Drops bits from the sample bit stream and refills it a byte at a time.

Parameters:

- `width`: Number of bits to drop.

### read_predictor_code

```c
static inline u32 read_predictor_code(void);
```

Takes the next predictor code from the control stream.

Returns: Six bits: a 2 bit coefficient pair index and a 4 bit shift.

### read_scaled_delta

```c
static inline s32 read_scaled_delta(s32 width, s32 shift);
```

Takes a signed delta from the sample stream and scales it.

Parameters:

- `width`: Width of the delta in bits.
- `shift`: Power of two that scales it.

Returns: The scaled delta.

### Curve_DecodeThreeBitSamples

```c
void Curve_DecodeThreeBitSamples(s16 *out, s32 count);
```

Decodes one channel of three-bit delta samples into 16-bit audio.

Behavior:

- Each group of 4 samples takes a 6-bit predictor code (2-bit coefficient pair index, 4-bit shift) from the control stream, and each sample takes a 3-bit delta from the sample stream. The scaled delta plus the two-tap prediction is integrated into a running sample clamped to 16 bits.

Parameters:

- `out`: Destination for count 16-bit samples.
- `count`: Number of samples to decode.

### Curve_DecodePackedChannels

```c
s32 Curve_DecodePackedChannels(s32 *channels, void *encoded, s32 channelCount);
```

Decodes a packed multi-channel curve block.

Behavior:

- Reads the big-endian sample count, starts the shared sample bit stream after the control bits, then restarts the control stream for each channel and decodes it with Curve_DecodeThreeBitSamples.

Parameters:

- `channels`: Array of channelCount output buffer pointers, one per channel.
- `encoded`: Packed block starting with the 16-bit sample count.
- `channelCount`: Number of channels to decode.

Returns: Samples decoded per channel.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
