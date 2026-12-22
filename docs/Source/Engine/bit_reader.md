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

No docblock yet.

### AnimPool_ReadSignedBits

```c
s32 AnimPool_ReadSignedBits(BitReader *reader, s32 bitCount);
```

No docblock yet.

### CBitReader_ReadBits

```c
s32 CBitReader_ReadBits(BitReader *reader, s32 bitCount);
```

Reads bitCount bits (LSB first) from the bitstream at reader, advancing its bit position.

---

## Related

- Uses: [runtime_declarations](../../Include/Common/runtime_declarations.md)
- Used By: none
- Related Blobs: none
