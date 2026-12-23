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

Fills a two-word value with a starting word and a zero second word.

Behavior:

- Stores word in value[0] and clears value[1]. The live Barrel_FillWordPair uses the same word-array representation.

Parameters:

- `value`: Two-word destination.
- `word`: Word stored in the first slot.

### AnimPool_ReadSignedBits

```c
s32 AnimPool_ReadSignedBits(BitReader *reader, s32 bitCount);
```

Reads a sign-extended bit field from a bitstream.

Behavior:

- Reads bitCount bits through CBitReader_ReadBits. When the top bit of the field is set it fills every higher bit of the 32-bit result with ones.

Parameters:

- `reader`: Bitstream reader, advanced by bitCount bits.
- `bitCount`: Width of the field in bits.

Returns: The field as a signed 32-bit value.

### CBitReader_ReadBits

```c
s32 CBitReader_ReadBits(BitReader *reader, s32 bitCount);
```

Reads an unsigned bit field from a bitstream.

Behavior:

- Reads bitCount bits, least significant bit first, from the data at reader and advances the reader bit position by bitCount.

Parameters:

- `reader`: Bitstream reader holding the data pointer and bit position.
- `bitCount`: Number of bits to read.

Returns: The bits read, first bit in bit 0.

---

## Related

- Uses: [runtime_declarations](../../Include/Common/runtime_declarations.md)
- Used By: none
- Related Blobs: none
