<!-- cakeunbake:generated, do not edit by hand -->

[Prev](curve.md) | [Up](../../Home.md) | [Next](earlier_credits.md)

# defs

Source: `Include/Engine/defs.h`, `Source/Engine/defs.c`

## Data

### struct LightNode

```c
struct LightNode
```

Node of a dynamic light list.

Behavior:

- Holds the light data pointer, the intensity, three position halves and an active flag.

## Functions

### Defs_GetMemorySize

```c
u32 Defs_GetMemorySize(void);
```

Reports the usable memory size.

Behavior:

- Returns the detected memory size, or 0x700000 when it exceeds 8388607 bytes.

Returns: Memory size in bytes.

### Defs_MoveMemory

```c
void Defs_MoveMemory(u8 *split, u8 *source, s32 byteCount);
```

Copies a byte range that may overlap its destination.

Behavior:

- Copies word by word when the addresses and count are all 4-byte aligned, otherwise byte by byte. It copies forward when the destination is below the source and backward otherwise.

Parameters:

- `split`: Destination.
- `source`: Source.
- `byteCount`: Number of bytes.

### Defs_CompareMemory

```c
s32 Defs_CompareMemory(u8 *leftBytes, u8 *rightBytes, s32 byteCount);
```

Compares two byte ranges.

Behavior:

- Compares word by word while both ranges are 4-byte aligned, then byte by byte, and stops at the first difference.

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

- Binary searches the table as unsigned words.

Parameters:

- `entries`: Sorted table.
- `entryCount`: Number of words.
- `value`: Word to find.

Returns: Index of the word, or -1 when absent.

### Defs_FindSortedGroupRange

```c
s32 Defs_FindSortedGroupRange(u32 *keys, s32 entryCount, u32 group, s32 *firstOut, s32 *last);
```

Finds the run of equal keys of one group in a sorted key table.

Behavior:

- Binary searches for the group, then widens to the first and last entry that hold it. Writes the range only when the group is present.

Parameters:

- `keys`: Sorted keys.
- `entryCount`: Number of keys.
- `group`: Key to find.
- `firstOut`: Receives the index of the first entry of the group.
- `last`: Receives the index of the last entry of the group.

Returns: 1 when the group was found, otherwise 0.

### Defs_GetBitArrayByteCount

```c
int Defs_GetBitArrayByteCount(int bitCount);
```

Gives the byte size of a bit array.

Behavior:

- Rounds the bit count up to a whole number of bytes.

Parameters:

- `bitCount`: Number of bits.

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
- `index`: Bit index.

Returns: 1 when the bit is set, otherwise 0.

### Defs_SetBitValue

```c
void Defs_SetBitValue(u8 *bitArray, s32 index, s32 found);
```

Sets or clears one bit of a bit array.

Behavior:

- Sets the bit at the index when found is nonzero and clears it otherwise.

Parameters:

- `bitArray`: Bit array.
- `index`: Bit index, counted from the low bit of byte 0.
- `found`: Nonzero sets the bit.

### Defs_ToggleBit

```c
void Defs_ToggleBit(u8 *bytes, s32 index);
```

Flips one bit of a bit array.

Behavior:

- Inverts the bit at the index, counted from the low bit of byte 0.

Parameters:

- `bytes`: Bit array.
- `index`: Bit index.

### Defs_CosineEase

```c
f32 Defs_CosineEase(f32 fraction);
```

Eases a fraction along a cosine curve.

Behavior:

- Clamps the fraction to the range from 0 up to the upper bound, then returns the output scale times the output offset minus the cosine of the fraction scaled by the angle scale.

Parameters:

- `fraction`: Position along the ease.

Returns: The eased value.

### Defs_IsAddressInStaticRanges

```c
int Defs_IsAddressInStaticRanges(u32 callback);
```

Tells whether an address lies in the static data, jump table or cinema state region.

Behavior:

- Tests the three regions in turn, each given by its start symbol and byte count.

Parameters:

- `callback`: Address to test.

Returns: 1 when the address is in any of the three regions, otherwise 0.

### Defs_IsAddressInBufferRanges

```c
int Defs_IsAddressInBufferRanges(u32 address);
```

Tells whether an address lies in the graphics buffer region or the resident menu region.

Behavior:

- Tests the range from the graphics task yield buffer up to the runtime heap start, then the resident menu region.

Parameters:

- `address`: Address to test.

Returns: 1 when the address is in either range, otherwise 0.

### Defs_IsAddressInCodeRanges

```c
int Defs_IsAddressInCodeRanges(u32 callback);
```

Tells whether an address lies in the main or the overlay code range.

Behavior:

- Compares the address against the main code region and the overlay code region, each offset by its code base address.

Parameters:

- `callback`: Address to test.

Returns: 1 when the address is in a code range, otherwise 0.

### Defs_NoOperation

```c
void Defs_NoOperation(void);
```

Placeholder hook with no work to do.

Behavior:

- Returns at once and touches no state.

### Defs_FormatIntegerValue

```c
void Defs_FormatIntegerValue(char *buffer, const char *format, s32 value);
```

Formats one integer into a buffer.

Behavior:

- Passes the format and the value to Libc_FormatString.

Parameters:

- `buffer`: Destination text.
- `format`: Format string.
- `value`: Value to format.

### Defs_FormatSingleInteger

```c
void Defs_FormatSingleInteger(char *buffer, const char *format, s32 value);
```

Formats one integer into a buffer.

Behavior:

- Passes the format and the value to Libc_FormatString.

Parameters:

- `buffer`: Destination text.
- `format`: Format string.
- `value`: Value to format.

### Defs_FormatThreeIntegers

```c
void Defs_FormatThreeIntegers(char *buffer, const char *format, s32 first, s32 second, s32 third);
```

Formats three integers into a buffer.

Behavior:

- Passes the format and the three values to Libc_FormatString.

Parameters:

- `buffer`: Destination text.
- `format`: Format string.
- `first`: First value.
- `second`: Second value.
- `third`: Third value.

### Defs_FormatFourIntegers

```c
void Defs_FormatFourIntegers(char *buffer, const char *format, s32 first, s32 second, s32 third, s32 fourth);
```

Formats four integers into a buffer.

Behavior:

- Passes the format and the four values to Libc_FormatString.

Parameters:

- `buffer`: Destination text.
- `format`: Format string.
- `first`: First value.
- `second`: Second value.
- `third`: Third value.
- `fourth`: Fourth value.

### Defs_ReadResourceWord

```c
s32 Defs_ReadResourceWord(s32 byteOffset);
```

Reads one word from the ROM lookup table resource.

Behavior:

- Requests the resource at the cartridge's own lookup table address, because the data before it differs in size between versions. It reads the s32 at the byte offset and unlocks the resource.

Parameters:

- `byteOffset`: Byte offset into the resource.

Returns: The word read.

### Defs_SetupPointLights

```c
void Defs_SetupPointLights(struct GameplayCamera *camera);
```

Loads the scene's point lights into the display list.

Behavior:

- With no light in the dynamic light pool it clears geometry mode bit 0x80. Otherwise it sets that bit and fills eight light slots from the light list. Each enabled light is moved into view space, stores its negated view direction, its color scaled by its fade, its falloff, near value and a fixed range, and a leftover slot is marked off with a falloff of -0x8000. A light-move command is emitted for each slot and the light buffer offset advances by eight.

Parameters:

- `camera`: Gameplay camera that gives the world to view transform.

### Defs_ToggleSavedFlag

```c
void Defs_ToggleSavedFlag(void);
```

Flips the point light buffer between its two halves.

Behavior:

- Makes the saved offset the current point light buffer offset, then sets the saved offset to 32 when it was 0 and to 0 otherwise.

---

## Related

- Uses: [gameplay_camera](../../Include/Common/gameplay_camera.md), [lightdata](../../Include/Common/lightdata.md), [objb](../../Include/Common/objb.md), [types](../../Include/types.md)
- Used By: [Source/Achieve/match](../Achieve/match.md), [Source/Achieve/results](../Achieve/results.md), [actor](../Ai/Nav/actor.md), [nav](../Ai/nav.md), [camera](../Camera/camera.md), [RAXPlayer](Audio/RAXPlayer.md), [audioworld](Audio/audioworld.md), [Source/Engine/Cache/cache](Cache/cache.md), [gobjinst](Instance/gobjinst.md), [vhandler](Virtual/vhandler.md), [particle](particle.md), [Source/Engine/scene](scene.md), [Source/Engine/session](session.md), [volume](volume.md), [focus](../Frontend/focus.md), [menu_choice](../Frontend/menu_choice.md), [Source/Menu/Items/game](../Menu/Items/game.md), [Source/Menu/Items/player](../Menu/Items/player.md), [playerstate](../Menu/Misc/playerstate.md), [button](../Menu/Pak/button.md), [note](../Menu/Pak/note.md), [profile](../Menu/Pak/profile.md), [snapshot](../Menu/Pak/snapshot.md), [timer](../Menu/Pak/timer.md), [character_unlocks](../Menu/character_unlocks.md), [Source/Menu/pak](../Menu/pak.md), [unlocklist](../Menu/unlocklist.md), [Source/Ovlgame/scene](../Ovlgame/scene.md), [scenariosetupscreen](../Ui/Tsmos/Screens/scenariosetupscreen.md), [Source/achieve](../achieve.md), [ai](../ai.md), [linkdata](../linkdata.md), [Source/menu](../menu.md), [options](../options.md)
- Related Blobs: none
