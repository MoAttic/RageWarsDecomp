<!-- cakeunbake:generated, do not edit by hand -->

[Prev](init.md) | [Up](../../../Home.md) | [Next](../Items/batch.md)

# printf

Source: `Source/Menu/Gfx/printf.c`

## Data

### struct HuffmanNode

```c
struct HuffmanNode
```

No docblock yet.

## Functions

### put_gfxFormatargumentlist

```c
static inline void put_gfxFormatargumentlist(u8 **pp, const u8 *p, s32 len);
```

Copies bytes to the output cursor and advances it.

Behavior:

- Writes len bytes without bounds checking.

Parameters:

- `pp`: Output cursor.
- `p`: Bytes to copy.
- `len`: Number of bytes; zero or less copies none.

### pad_gfxFormatargumentlist

```c
static inline void pad_gfxFormatargumentlist(u8 **pp, s32 howmany, const u8 *with);
```

Writes padding to the output in runs of up to sixteen bytes.

Behavior:

- Writes through put_gfxFormatargumentlist.

Parameters:

- `pp`: Output cursor.
- `howmany`: Number of bytes; zero or less writes none.
- `with`: At least sixteen identical padding bytes.

### fetch_gfxFormatargumentlist

```c
static inline s32 fetch_gfxFormatargumentlist(u8 **app);
```

Takes the next 32 bit word from an argument list.

Behavior:

- Advances the cursor to the next 4 byte aligned slot and past it.

Parameters:

- `app`: Argument cursor.

Returns: The word.

### ultoa_gfxFormatargumentlist

```c
static inline u8 *ultoa_gfxFormatargumentlist(u32 val, u8 *endp, s32 base, s32 octzero, const u8 *xdigs);
```

Writes an unsigned number backward, ending just before a given buffer position.

Behavior:

- Writes only the digits, with no terminator.

Parameters:

- `val`: Number to write.
- `endp`: One past the last digit position.
- `base`: 8, 10 or 16.
- `octzero`: Nonzero to prefix an octal number with 0.
- `xdigs`: Digit characters for base 16.

Returns: Address of the first digit, or 0 for any other base.

### Gfx_FormatArgumentList

```c
s32 Gfx_FormatArgumentList(u8 *out, u8 *fmt0, u8 *ap);
```

Original bug: With + a floating point conversion writes '+' first even for negative values, giving "+-". With - a padded floating point field is left out of the returned count, and 0 padding can put zeros before the minus sign.

Pointer hazard: Floating point text is built in a 128 byte stack buffer with the field width applied, so large widths overflow it. %s does not check for null.

Minimal vsprintf: expands a printf style format and argument list into a buffer.

Behavior:

- Supports flags space # + - 0, width, precision, L h l q, and c d i D u U o x X p s n e E f g G; any other character is copied. Terminates the output.

Parameters:

- `out`: Destination; MUST be large enough, as no length is checked.
- `fmt0`: NUL terminated format.
- `ap`: Argument list; doubles are read at 8 byte alignment.

Returns: Count of characters produced, excluding the terminator.

### Gfx_FormatFloatingPoint

```c
s32 Gfx_FormatFloatingPoint(u8 *buf, f64 input, s32 ch, s32 width, s32 precision);
```

Original bug: The decimal point is written even at precision 0 for f and e, giving "3.".

Pointer hazard: The digit buffers are 128 bytes and unchecked; very large magnitudes, and infinity in particular, can overrun them or loop forever.

Converts a double to text for the e, f and g conversions, right aligned to a minimum width.

Behavior:

- Writes the rounded fixed or exponent form, exponents as e, sign and at least two digits. g uses fixed form only for zero or values from about 0.0001 up to the precision scale, and strips trailing zeros.

Parameters:

- `buf`: Destination; MUST hold the padded result and terminator.
- `input`: Value to convert.
- `ch`: Conversion character; only 'f' and 'g' can give fixed notation.
- `width`: Minimum field width; padded on the left with spaces.
- `precision`: Digits after the point (significant digits for g); capped at 126.

Returns: Number of characters written, excluding the terminator.

Note: E and G produce a lowercase e, and G is formatted like e.

---

## Related

- Uses: [resident_event_handler](../../../Include/Common/resident_event_handler.md), [texture](../../../Include/Common/texture.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
