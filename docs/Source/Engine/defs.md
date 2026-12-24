<!-- cakeunbake:generated, do not edit by hand -->

[Prev](curve.md) | [Up](../../Home.md) | [Next](earlier_credits.md)

# defs

Source: `Source/Engine/defs.c`

## Data

None.

## Functions

### Defs_GetMemorySize

```c
u32 Defs_GetMemorySize(void);
```

Reports the memory size the game may use.

Behavior:

- Returns osMemSize, or 0x700000 when osMemSize is 8 MB (0x800000) or more. Changes nothing.

Returns: Usable size in bytes.

### Defs_MoveMemory

```c
void Defs_MoveMemory(u8 *split, u8 *source, s32 byteCount);
```

Copies a byte range that may overlap its destination.

Behavior:

- Copies word by word when both addresses and the count are 4-byte aligned, otherwise byte by byte. It copies forward when the destination is below the source and backward otherwise. A zero count does nothing.

Parameters:

- `split`: Destination.
- `source`: Source.
- `byteCount`: Number of bytes; MUST NOT be negative.

### Defs_CompareMemory

```c
s32 Defs_CompareMemory(u8 *leftBytes, u8 *rightBytes, s32 byteCount);
```

Original bug: A word mismatch rewinds both pointers 4 bytes although they were not advanced. When the first word differs it compares the 4 bytes before each range, so the sign of the result can come from bytes outside the ranges.

Pointer hazard: Out of range reads of up to 4 bytes before each pointer.

Compares two byte ranges in byte order.

Behavior:

- Compares word by word while both pointers are 4-byte aligned and at least 4 bytes long, then byte by byte, and stops at the first differing byte. Reads only.

Parameters:

- `leftBytes`: First range.
- `rightBytes`: Second range.
- `byteCount`: Number of bytes to compare.

Returns: -1 when the first differing byte of the first range is smaller, 1 when larger, 0 when equal.

### Defs_FindSortedValue

```c
s32 Defs_FindSortedValue(void *entries, s32 entryCount, s32 value);
```

Finds a value in a sorted table of words.

Behavior:

- Binary searches the table, ordering words as unsigned. Reads only.

Parameters:

- `entries`: Table of 32-bit words in ascending unsigned order.
- `entryCount`: Number of words; zero or positive.
- `value`: Word to find.

Returns: Index of the first matching word, or -1 when absent or the table is empty.

### Defs_FindSortedGroupRange

```c
s32 Defs_FindSortedGroupRange(u32 *keys, s32 entryCount, u32 group, s32 *firstOut, s32 *last);
```

Finds the run of equal keys of one group in a sorted key table.

Behavior:

- Binary searches for the group, then scans linearly to the first and last entry that hold it. Writes the range only when the group is present.

Parameters:

- `keys`: Keys in ascending unsigned order.
- `entryCount`: Number of keys; zero or positive.
- `group`: Key to find.
- `firstOut`: Receives the index of the first entry of the group.
- `last`: Receives the index of the last entry of the group, inclusive.

Returns: 1 when the group was found, otherwise 0.

### Defs_GetBitArrayByteCount

```c
int Defs_GetBitArrayByteCount(int bitCount);
```

Gives the byte size of a bit array.

Behavior:

- Rounds the bit count up to a whole number of bytes. Changes nothing.

Parameters:

- `bitCount`: Number of bits; zero or positive.

Returns: Number of bytes.

### Defs_TestBit

```c
s32 Defs_TestBit(void *bitArray, s32 index);
```

Tests one bit of a bit array.

Behavior:

- Reads the bit at the index, counted from the low bit of byte 0.

Parameters:

- `bitArray`: Bit array.
- `index`: Bit index; zero or positive and inside the array.

Returns: 1 when the bit is set, otherwise 0.

### Defs_SetBitValue

```c
void Defs_SetBitValue(u8 *bitArray, s32 index, s32 found);
```

Sets or clears one bit of a bit array.

Behavior:

- Sets the bit at the index when found is nonzero and clears it otherwise. Writes one byte of the array.

Parameters:

- `bitArray`: Bit array.
- `index`: Bit index, counted from the low bit of byte 0; zero or positive.
- `found`: Nonzero sets the bit.

### Defs_ToggleBit

```c
void Defs_ToggleBit(u8 *bytes, s32 index);
```

Flips one bit of a bit array.

Behavior:

- Inverts the bit at the index, counted from the low bit of byte 0. Writes one byte of the array.

Parameters:

- `bytes`: Bit array.
- `index`: Bit index; zero or positive.

### Defs_CosineEase

```c
f32 Defs_CosineEase(f32 fraction);
```

Eases a fraction along a half cosine, slow at both ends.

Behavior:

- Clamps the fraction between 0 and g_cosineEaseUpperBound and returns (g_cosineEaseOutputConstants - cos(fraction * g_cosineEaseAngleScale)) times the word after it, which with the retail constants 1, pi, 1 and 0.5 is (1 - cos(pi * fraction)) / 2.

Parameters:

- `fraction`: Position along the ease, nominally 0 to 1.

Returns: The eased value, 0 to 1.

### Defs_IsAddressInStaticRanges

```c
int Defs_IsAddressInStaticRanges(u32 callback);
```

Tells whether an address lies in the static data, jump table or cinema state region.

Behavior:

- Tests the three half-open regions, each given by its start symbol and byte count. Changes nothing.

Parameters:

- `callback`: Address to test.

Returns: 1 when the address is in any of the three regions, otherwise 0.

### Defs_IsAddressInBufferRanges

```c
int Defs_IsAddressInBufferRanges(u32 address);
```

Tells whether an address lies in the graphics buffer region or the resident menu region.

Behavior:

- Tests the half-open range from g_graphicsTaskYieldBuffer to g_runtimeHeapStart, then the resident menu region. Changes nothing.

Parameters:

- `address`: Address to test.

Returns: 1 when the address is in either range, otherwise 0.

### Defs_IsAddressInCodeRanges

```c
int Defs_IsAddressInCodeRanges(u32 callback);
```

Tells whether an address lies in the main or the overlay code range.

Behavior:

- Compares the address with two half-open ranges. They start at the addresses of Libsn_DisableInterrupts and Track_SolveSplineSecondDerivatives, each less 0x80000000, and span the main and overlay code byte counts.

Parameters:

- `callback`: Address to test, in the form without the 0x80000000 base.

Returns: 1 when the address is in a code range, otherwise 0.

### Defs_NoOperation

```c
void Defs_NoOperation(void);
```

Serves as an empty hook.

Behavior:

- Returns at once and touches no state.

### Defs_FormatIntegerValue

```c
void Defs_FormatIntegerValue(char *buffer, const char *format, s32 value);
```

Pointer hazard: The buffer size is not checked.

Formats one integer into a buffer.

Behavior:

- Passes the format and the value to Libc_FormatString, which writes the buffer.

Parameters:

- `buffer`: Destination text.
- `format`: Format string that consumes one integer.
- `value`: Value to format.

### Defs_FormatSingleInteger

```c
void Defs_FormatSingleInteger(char *buffer, const char *format, s32 value);
```

Pointer hazard: The buffer size is not checked.

Formats one integer into a buffer; identical to Defs_FormatIntegerValue.

Behavior:

- Passes the format and the value to Libc_FormatString, which writes the buffer.

Parameters:

- `buffer`: Destination text.
- `format`: Format string that consumes one integer.
- `value`: Value to format.

### Defs_FormatThreeIntegers

```c
void Defs_FormatThreeIntegers(char *buffer, const char *format, s32 first, s32 second, s32 third);
```

Pointer hazard: The buffer size is not checked.

Formats three integers into a buffer.

Behavior:

- Passes the format and the three values to Libc_FormatString, which writes the buffer.

Parameters:

- `buffer`: Destination text.
- `format`: Format string that consumes three integers.
- `first`: First value.
- `second`: Second value.
- `third`: Third value.

### Defs_FormatFourIntegers

```c
void Defs_FormatFourIntegers(char *buffer, const char *format, s32 first, s32 second, s32 third, s32 fourth);
```

Pointer hazard: The buffer size is not checked.

Formats four integers into a buffer.

Behavior:

- Passes the format and the four values to Libc_FormatString, which writes the buffer.

Parameters:

- `buffer`: Destination text.
- `format`: Format string that consumes four integers.
- `first`: First value.
- `second`: Second value.
- `third`: Third value.
- `fourth`: Fourth value.

### Defs_ReadResourceWord

```c
s32 Defs_ReadResourceWord(s32 byteOffset);
```

Pointer hazard: The resource request is not checked for failure.

Reads one word from the ROM lookup table resource.

Behavior:

- Requests a 32-byte resource at this version's fixed ROM address of the table, reads the word at the byte offset and unlocks the resource.

Parameters:

- `byteOffset`: Offset of the word; MUST be 4-byte aligned and below 32.

Returns: The word read.

### Defs_SetupPointLights

```c
void Defs_SetupPointLights(struct GameplayCamera *camera);
```

Loads the dynamic lights as eight point lights into the display list.

Behavior:

- With no dynamic light it clears geometry mode bit 0x80. Otherwise it sets the bit and fills eight g_pointLightBuffer slots from g_pointLightBufferOffset: enabled lights get their view-space position (x and z negated), ROM color with red and blue swapped and alpha, scaled by fade, falloff, near and range 32640; the rest get falloff -0x8000. Emits one light move per slot. Both paths advance the offset by eight.

Parameters:

- `camera`: Gameplay camera that gives the world to view transform.

### Defs_ToggleSavedFlag

```c
void Defs_ToggleSavedFlag(void);
```

Flips the point light buffer between its two halves.

Behavior:

- Copies g_pointLightSavedBufferOffset into g_pointLightBufferOffset, then sets the saved offset to 32 when it was 0 and to 0 otherwise.

---

## Related

- Uses: [gameplay_camera](../../Include/Common/gameplay_camera.md)
- Used By: none
- Related Blobs: none
