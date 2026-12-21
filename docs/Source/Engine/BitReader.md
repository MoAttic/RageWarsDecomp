<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Animpool) | [Up](Home) | [Next](EngineCache)

# BitReader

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

- Uses: [RuntimeDeclarations](RuntimeDeclarations)
- Used By: none
- Related Blobs: none
