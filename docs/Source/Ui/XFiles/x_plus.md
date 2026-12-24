<!-- cakeunbake:generated, do not edit by hand -->

[Prev](x_math.md) | [Up](../../../Home.md) | [Next](x_stdio.md)

# x_plus

Source: `Source/Ui/XFiles/x_plus.c`

## Data

None.

## Functions

### XPlus_MoveMemory

```c
char *XPlus_MoveMemory(char *dst, const char *src, s32 length);
```

Copies bytes between possibly overlapping buffers, forward or backward, a word at a time once aligned.

Behavior:

- Copies a block of bytes so the destination ends up equal to the source even when the two ranges overlap.

Parameters:

- `dst`: destination buffer.
- `src`: source buffer.
- `length`: number of bytes to copy.

Returns: the destination.

### XPlus_ParseDecimalDouble

```c
f64 XPlus_ParseDecimalDouble(u8 *text);
```

Parses a decimal number with an optional sign, fraction and exponent from text, skipping leading spaces.

Behavior:

- Reads a decimal number such as minus 1.5e3 from text and returns its value, ignoring leading spaces.

Parameters:

- `text`: text to parse.

Returns: the parsed value.

### path_length

```c
static inline s32 path_length(u8 *text);
```

Counts the bytes of a NUL-terminated string.

Parameters:

- `text`: string to measure.

Returns: the length without the terminator.

### copy_part

```c
static inline void copy_part(u8 *dst, u8 *src, s32 limit);
```

Copies up to a limit of bytes, stopping after the terminator and padding the rest of the limit with zeros.

Parameters:

- `dst`: destination buffer.
- `src`: source string.
- `limit`: maximum number of bytes.

### XPlus_SplitPath

```c
void XPlus_SplitPath(u8 *path, u8 *drive, u8 *dir, u8 *name, u8 *ext);
```

Splits a path into drive, directory, name and extension, each optional and clamped to 256 bytes.

Behavior:

- Breaks a file path into its drive, directory, name and extension parts. Any part may be left out by the caller.

Parameters:

- `path`: path to split.
- `drive`: receives the drive, or 0 to skip.
- `dir`: receives the directory, or 0 to skip.
- `name`: receives the file name, or 0 to skip.
- `ext`: receives the extension, or 0 to skip.

### XPlus_PartitionSortRange

```c
void XPlus_PartitionSortRange(char *base, char *max);
```

Partitions a byte range around a median pivot for the sort and recurses into the smaller side until ranges fall below the threshold.

Behavior:

- Does the splitting step of the array sort, ordering a range around a pivot and recursing on the smaller side.

Parameters:

- `base`: start of the range.
- `max`: end of the range.

### XPlus_SortArray

```c
void XPlus_SortArray(char *base, s32 count, s32 elementSize, s32 (*compareElements)(char *left, char *right));
```

Sorts an array with a quick partition pass followed by an insertion sort, using the given comparison.

Behavior:

- Puts the elements of an array in the order given by the comparison, working in place.

Parameters:

- `base`: array start.
- `count`: number of elements.
- `elementSize`: size of one element in bytes.
- `compareElements`: comparison returning positive when left sorts after right.

### XPlus_FillMemory

```c
void *XPlus_FillMemory(void *destination, int fillValue, u32 byteCount);
```

Fills bytes with a value, byte by byte up to word alignment, then by words, then the tail.

Behavior:

- Sets every byte of a block to one value and returns the block.

Parameters:

- `destination`: buffer to fill.
- `fillValue`: byte value.
- `byteCount`: number of bytes.

Returns: the destination.

### XPlus_SearchSortedArray

```c
s32 XPlus_SearchSortedArray(s32 *index, u8 *base, s32 count, void *key, s32 stride, s32 (*compare)(void *, void *));
```

Binary searches a sorted array and stores the index of the first match or the insertion point.

Behavior:

- Finds a key in an already sorted array and reports where it is, or where it would be inserted when absent.

Parameters:

- `index`: receives the index, or 0 to skip.
- `base`: array start.
- `count`: number of elements.
- `key`: key to find.
- `stride`: element size in bytes.
- `compare`: comparison of the key with an element.

Returns: 1 when a match is found, otherwise 0.

### XPlus_SeedRandomGenerator

```c
void XPlus_SeedRandomGenerator(int seed);
```

Sets the state of the pseudo random generator.

Behavior:

- Starts the random sequence from a seed, so the same seed gives the same numbers again.

Parameters:

- `seed`: new state.

### XPlus_NextRandomInteger

```c
s32 XPlus_NextRandomInteger(void);
```

Advances the linear congruential generator and gives 15 bits of it.

Behavior:

- Gives the next pseudo random number, between 0 and 32767, and moves the sequence on.

Returns: a value from 0 to 32767.

### XPlus_StringLength

```c
s32 XPlus_StringLength(const char *string);
```

Returns the number of bytes before the terminating NUL.

Behavior:

- Counts the characters of a string, not including its terminator.

Parameters:

- `string`: string to measure.

Returns: the length.

### XPlus_CopyString

```c
u8 *XPlus_CopyString(u8 *destination, u8 *source);
```

Copies a NUL-terminated string including its terminator.

Behavior:

- Duplicates a string, terminator included, into the destination and returns the destination.

Parameters:

- `destination`: buffer that receives the copy.
- `source`: string to copy.

Returns: the destination.

### XPlus_CopyStringBounded

```c
u8 *XPlus_CopyStringBounded(u8 *destination, u8 *source, s32 count);
```

Copies up to a count of bytes from a string, padding the remainder with NUL bytes, like strncpy.

Behavior:

- Copies at most a given number of characters and pads the rest of that span with zero bytes.

Parameters:

- `destination`: buffer that receives the copy.
- `source`: string to copy.
- `count`: maximum number of bytes.

Returns: the destination.

### XPlus_AppendString

```c
u8 *XPlus_AppendString(u8 *destination, u8 *source);
```

Appends a string to the end of another.

Behavior:

- Joins the source string onto the end of the destination string and returns the destination.

Parameters:

- `destination`: string that is extended.
- `source`: string to append.

Returns: the destination.

### XPlus_AppendStringBounded

```c
u8 *XPlus_AppendStringBounded(u8 *destination, u8 *source, s32 count);
```

Appends up to a count of bytes of a string to another and terminates the result.

Behavior:

- Joins at most a given number of characters of the source onto the destination and always terminates the result.

Parameters:

- `destination`: string that is extended.
- `source`: string to append.
- `count`: maximum number of bytes to append.

Returns: the destination.

### XPlus_CompareStrings

```c
s32 XPlus_CompareStrings(const void *leftString, const void *rightString);
```

Compares two strings byte by byte.

Behavior:

- Orders two strings, giving a negative number, zero or a positive number as the first sorts before, equal to or after the second.

Parameters:

- `leftString`: first string.
- `rightString`: second string.

Returns: the difference at the first mismatch, or zero when equal.

### XPlus_CompareStringsBounded

```c
s32 XPlus_CompareStringsBounded(u8 *a, u8 *b, s32 count);
```

Compares at most a count of bytes of two strings.

Behavior:

- Orders two strings by looking at no more than a given number of characters.

Parameters:

- `a`: first string.
- `b`: second string.
- `count`: maximum number of bytes to compare.

Returns: the difference at the first mismatch, or zero when equal.

### XPlus_CompareStringsIgnoreCase

```c
s32 XPlus_CompareStringsIgnoreCase(u8 *a, u8 *b);
```

Compares two strings ignoring ASCII letter case, recursively.

Behavior:

- Orders two strings while treating upper and lower case letters as equal.

Parameters:

- `a`: first string.
- `b`: second string.

Returns: the difference of the first mismatching lowercase bytes, or zero when equal.

### XPlus_FindLastCharacter

```c
u8 *XPlus_FindLastCharacter(u8 *s, int c);
```

Finds the last occurrence of a character in a string, like strrchr.

Behavior:

- Points at the final occurrence of a character in a string, or at nothing when it is absent.

Parameters:

- `s`: string to search.
- `c`: character to find.

Returns: a pointer to it, or 0 when it does not occur.

### XPlus_UppercaseString

```c
u8 *XPlus_UppercaseString(u8 *string);
```

Converts a NUL-terminated string to ASCII upper case in place.

Behavior:

- Turns every lower case letter of a string into upper case where it stands.

Parameters:

- `string`: string to convert, or 0.

Returns: the string, or 0 for a null string.

### XPlus_LowercaseString

```c
u8 *XPlus_LowercaseString(u8 *string);
```

Converts a NUL-terminated string to ASCII lower case in place.

Behavior:

- Turns every upper case letter of a string into lower case where it stands.

Parameters:

- `string`: string to convert, or 0.

Returns: the string, or 0 for a null string.

### XPlus_FindPatternEnd

```c
u8 *XPlus_FindPatternEnd(u8 *text, u8 *pattern);
```

Searches a string for a pattern and gives the position just past the first match.

Behavior:

- Locates a pattern inside a string and points just after its first occurrence, or at nothing when it is absent.

Parameters:

- `text`: string to search.
- `pattern`: pattern to find.

Returns: the position after the match, or 0 when there is none.

### XPlus_UppercaseCharacter

```c
int XPlus_UppercaseCharacter(int c);
```

Converts a lowercase ASCII letter to uppercase.

Behavior:

- Returns the capital form of a letter and any other character unchanged.

Parameters:

- `c`: character to convert.

Returns: the converted character, or c unchanged.

### XPlus_LowercaseCharacter

```c
int XPlus_LowercaseCharacter(int c);
```

Converts an uppercase ASCII letter to lowercase.

Behavior:

- Returns the small form of a letter and any other character unchanged.

Parameters:

- `c`: character to convert.

Returns: the converted character, or c unchanged.

### XPlus_ParseDecimalInteger

```c
s32 XPlus_ParseDecimalInteger(u8 *text);
```

Parses a signed decimal integer, skipping leading spaces and one optional sign, like atoi.

Behavior:

- Reads a whole number, with an optional sign, from the start of a string and returns its value.

Parameters:

- `text`: text to parse.

Returns: the parsed value.

### XPlus_FormatDecimalInteger

```c
void XPlus_FormatDecimalInteger(s32 n, char *s);
```

Formats a signed integer as a NUL-terminated decimal string.

Behavior:

- Writes a whole number as decimal text with a terminator into the caller's buffer.

Parameters:

- `n`: value to format.
- `s`: buffer that receives the text.

### XPlus_CopyBytes

```c
void *XPlus_CopyBytes(void *destination, const void *source, s32 bytes);
```

Copies bytes through the overlap-safe move, doing nothing for a zero count.

Behavior:

- Copies a number of bytes from one block to another and returns the destination. A zero count copies nothing.

Parameters:

- `destination`: destination buffer.
- `source`: source buffer.
- `bytes`: number of bytes to copy.

Returns: the destination.

### XPlus_FillBytes

```c
void *XPlus_FillBytes(void *destination, int value, u32 count);
```

Fills bytes with a value, byte by byte up to word alignment, then by words, then the tail.

Behavior:

- Sets a number of bytes of a block to one value and returns the block.

Parameters:

- `destination`: buffer to fill.
- `value`: byte value.
- `count`: number of bytes.

Returns: the destination.

### XPlus_FindByte

```c
u8 *XPlus_FindByte(u8 *buffer, s32 value, s32 length);
```

Searches a buffer for a byte.

Behavior:

- Points at the first byte of a buffer that equals the value, or at nothing when it is absent.

Parameters:

- `buffer`: buffer to search.
- `value`: byte to find.
- `length`: number of bytes to search.

Returns: a pointer to the first match, or 0 when none is found.

### XPlus_CompareMemory

```c
s32 XPlus_CompareMemory(u8 *a, u8 *b, s32 count);
```

Compares two buffers, by words while both are aligned and then by bytes.

Behavior:

- Orders two byte blocks, giving zero when they hold the same bytes.

Parameters:

- `a`: first buffer.
- `b`: second buffer.
- `count`: number of bytes to compare.

Returns: -1, 0 or 1 by the first differing byte.

### XPlus_UpdateCrc32

```c
u32 XPlus_UpdateCrc32(u8 *data, u32 length, u32 crc);
```

Computes a CRC-32 over a buffer, continuing from a previous value.

Behavior:

- Folds a buffer into a running CRC-32 checksum, so data can be checked in several pieces.

Parameters:

- `data`: bytes to checksum.
- `length`: number of bytes.
- `crc`: previous CRC value.

Returns: the updated CRC.

### XPlus_BuildPath

```c
void XPlus_BuildPath(u8 *path, u8 *drive, u8 *directory, u8 *name, u8 *extensionArg);
```

Builds a path from drive, directory, file name and extension, adding the separator and dot when they are missing.

Behavior:

- Assembles a file path from its parts, adding the separators between them where they are missing.

Parameters:

- `path`: buffer that receives the path.
- `drive`: drive letter string, or 0.
- `directory`: directory string, or 0.
- `name`: file name, or 0.
- `extensionArg`: extension, or 0.

### XPlus_InitializeSemaphore

```c
void XPlus_InitializeSemaphore(void *messageSemaphore);
```

Creates a one slot message queue and posts one message, so it starts available.

Behavior:

- Creates a semaphore that is free to take straight away.

Parameters:

- `messageSemaphore`: semaphore storage.

### XPlus_AcquireSemaphore

```c
void XPlus_AcquireSemaphore(s32 queue);
```

Waits for and takes the semaphore's message.

Behavior:

- Blocks the calling thread until the semaphore is free, then takes it.

Parameters:

- `queue`: semaphore storage address.

### XPlus_ReleaseSemaphore

```c
void XPlus_ReleaseSemaphore(s32 *queue);
```

Posts a message to the semaphore.

Behavior:

- Gives the semaphore back so a waiting thread can take it.

Parameters:

- `queue`: semaphore queue.

---

## Related

- Uses: [navigation_graph](../../../Include/Common/navigation_graph.md), [particle_lighting](../../../Include/Common/particle_lighting.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [rest_source_records](../../../Include/Data/rest_source_records.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
