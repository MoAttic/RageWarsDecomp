<!-- cakeunbake:generated, do not edit by hand -->

[Prev](animpool.md) | [Up](../../Home.md) | [Next](contpad.md)

# bit_reader

Source: `Source/Engine/bit_reader.c`

## Data

None.

## Functions

### AnimPool_InitializeBitReader

```c
void AnimPool_InitializeBitReader(s32 *value, s32 word);
```

Points a bit reader at the start of a data stream.

Behavior:

- Stores the data address in the first word of the reader and clears the second, the bit position.

Parameters:

- `value`: BitReader viewed as two words.
- `word`: Address of the stream data.

### AnimPool_ReadSignedBits

```c
s32 AnimPool_ReadSignedBits(BitReader *reader, s32 bitCount);
```

Reads a two's complement bit field from a bitstream.

Behavior:

- Reads bitCount bits through CBitReader_ReadBits, advancing the reader, and fills every bit above the field with its top bit.

Parameters:

- `reader`: Bitstream reader.
- `bitCount`: Width of the field in bits, 1 to 32.

Returns: The field as a signed 32-bit value.

### CBitReader_ReadBits

```c
s32 CBitReader_ReadBits(BitReader *reader, s32 bitCount);
```

Pointer hazard: No end-of-stream check.

Reads an unsigned bit field from a bitstream, least significant bit first.

Behavior:

- Gathers bitCount bits, taking each byte from its low bit up, and advances the reader bit position by bitCount. A count of zero or less reads nothing.

Parameters:

- `reader`: Bitstream reader holding the data pointer and bit position.
- `bitCount`: Number of bits to read, at most 32.

Returns: The bits read, first bit in bit 0.

---

## Related

- Uses: [runtime_declarations](../../Include/Common/runtime_declarations.md)
- Used By: none
- Related Blobs: none
