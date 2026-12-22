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

No docblock yet.

### read_predictor_code

```c
static inline u32 read_predictor_code(void);
```

No docblock yet.

### read_scaled_delta

```c
static inline s32 read_scaled_delta(s32 width, s32 shift);
```

No docblock yet.

### Curve_DecodeThreeBitSamples

```c
void Curve_DecodeThreeBitSamples(s16 *out, s32 count);
```

No docblock yet.

### Curve_DecodePackedChannels

```c
s32 Curve_DecodePackedChannels(s32 *channels, void *encoded, s32 channelCount);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
