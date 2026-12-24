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

Copies characters to the output and advances it.

Parameters:

- `pp`: Output cursor.
- `p`: Characters to copy.
- `len`: Number of characters.

### pad_gfxFormatargumentlist

```c
static inline void pad_gfxFormatargumentlist(u8 **pp, s32 howmany, const u8 *with);
```

Writes padding to the output, sixteen characters at a time.

Parameters:

- `pp`: Output cursor.
- `howmany`: Number of characters. Zero or less writes none.
- `with`: Sixteen padding characters.

### fetch_gfxFormatargumentlist

```c
static inline s32 fetch_gfxFormatargumentlist(u8 **app);
```

Takes the next word of an argument list.

Parameters:

- `app`: Argument cursor, advanced by the call.

Returns: The word.

### ultoa_gfxFormatargumentlist

```c
static inline u8 *ultoa_gfxFormatargumentlist(u32 val, u8 *endp, s32 base, s32 octzero, const u8 *xdigs);
```

Writes a number backward from the end of a buffer.

Parameters:

- `val`: Number to write.
- `endp`: End of the buffer.
- `base`: Number base.
- `octzero`: Nonzero to begin an octal number with a zero.
- `xdigs`: Digits for base 16.

Returns: Address of the first digit.

### Gfx_FormatArgumentList

```c
s32 Gfx_FormatArgumentList(u8 *out, u8 *fmt0, u8 *ap);
```

Formats an argument list into a buffer using printf style conversions.

Behavior:

- Expands the format into the buffer and ends it with a terminator. Integer, string, character and floating point conversions are supported.

Parameters:

- `out`: destination buffer.
- `fmt0`: format string.
- `ap`: argument list.

Returns: the number of characters written.

### Gfx_FormatFloatingPoint

```c
s32 Gfx_FormatFloatingPoint(u8 *buf, f64 input, s32 ch, s32 width, s32 precision);
```

Converts a double to text for the e, f and g conversions.

Behavior:

- Writes the decimal or exponent form of the value into the buffer, rounded to the requested precision.

Parameters:

- `buf`: destination buffer.
- `input`: value to convert.
- `ch`: conversion character.
- `width`: minimum field width.
- `precision`: digits after the point.

Returns: the number of characters written.

---

## Related

- Uses: [resident_event_handler](../../../Include/Common/resident_event_handler.md), [texture](../../../Include/Common/texture.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
