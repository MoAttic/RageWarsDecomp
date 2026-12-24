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

Copies a block of bytes between buffers that may overlap, like memmove.

Behavior:

- Copies forward when dst is below src and backward otherwise, so overlapping ranges arrive intact. When both addresses share their low two bits it moves single bytes up to a word boundary, then words, then the tail; when they differ it moves every byte singly. Does nothing when length is 0 or dst equals src.

Parameters:

- `dst`: destination buffer of at least length bytes.
- `src`: source buffer of at least length bytes.
- `length`: number of bytes to copy; MUST NOT be negative.

Returns: dst.

### XPlus_ParseDecimalDouble

```c
f64 XPlus_ParseDecimalDouble(u8 *text);
```

Parses a decimal number with optional sign, fraction and exponent from text, like atof.

Behavior:

- Skips leading spaces (not tabs), accepts '-' then '+', reads integer digits, an optional '.' fraction and an optional 'e' or 'E' exponent with its own sign. Parsing stops at the first byte that does not fit. Exponents below 30 are applied by repeated multiplication by 10, larger ones through XMath_PowerDouble.

Parameters:

- `text`: NUL-terminated text to parse.

Returns: the signed value; 0 with the parsed sign when no digits are present.

Note: The number of exponent digits is not limited.

### path_length

```c
static inline s32 path_length(u8 *text);
```

Measures a NUL-terminated byte string.

Behavior:

- Scans forward to the terminator; no side effects.

Parameters:

- `text`: string to measure.

Returns: the number of bytes before the terminator.

### copy_part

```c
static inline void copy_part(u8 *dst, u8 *src, s32 limit);
```

Copies a string into a fixed span of bytes, like strncpy.

Behavior:

- Copies up to limit bytes from src, stopping after a terminator and then filling the rest of the span with zeros. Writes nothing when limit is 0 and adds no terminator when src is not shorter than limit.

Parameters:

- `dst`: destination of at least limit bytes.
- `src`: source string.
- `limit`: number of bytes to write; MUST NOT be negative.

### XPlus_SplitPath

```c
void XPlus_SplitPath(u8 *path, u8 *drive, u8 *dir, u8 *name, u8 *ext);
```

Original bug: A name without an extension is cut to 256 characters instead of 255, so name then takes 257 bytes.

Splits a path into drive, directory, file name and extension, like _splitpath.

Behavior:

- A second character ':' makes the first two characters the drive. The directory runs through the last '/' or '\\', the extension starts at the last '.' after it, and the name lies between. Each requested output is terminated; a missing part yields an empty string.

Parameters:

- `path`: NUL-terminated path to split.
- `drive`: receives the drive (3 bytes), or 0 to skip.
- `dir`: receives the directory with its trailing separator, cut to 255 characters, or 0 to skip.
- `name`: receives the file name, or 0 to skip; see the bug below for its size.
- `ext`: receives the extension including the '.', cut to 255 characters, or 0 to skip.

### XPlus_PartitionSortRange

```c
void XPlus_PartitionSortRange(char *base, char *max);
```

Quick-sorts a range of elements around a median pivot, leaving only short runs unordered.

Behavior:

- Uses the element size, thresholds and comparator that XPlus_SortArray stored in globals. Takes the median of first, middle and last as pivot for spans of at least the median threshold, else the middle element. Swaps elements byte by byte, recurses on the smaller side and loops on the larger while it reaches the partition threshold.

Invariants:

- The sort globals MUST stay unchanged until the call returns.

Parameters:

- `base`: first byte of the range.
- `max`: one past the last byte; max minus base MUST be a positive multiple of the element size.

### XPlus_SortArray

```c
void XPlus_SortArray(char *base, s32 count, s32 elementSize, s32 (*compareElements)(char *left, char *right));
```

Pointer hazard: Not reentrant: compareElements MUST NOT sort. The insertion scan has no lower bound and relies on the sentinel, so an inconsistent comparator can run below base.

Sorts an array in place with a quick-sort pass followed by an insertion sort, like qsort.

Behavior:

- For 2 or more elements stores the element size, comparator and the 4-element and 6-element thresholds in globals. Arrays of 4 or more are partitioned first. The smallest leading element is swapped to the front as a sentinel, then an insertion sort finishes the order. Elements move byte by byte. The sort is not stable.

Parameters:

- `base`: first element.
- `count`: number of elements; nothing happens for 1 or less.
- `elementSize`: size of one element in bytes; MUST be positive.
- `compareElements`: returns positive when left sorts after right, negative or zero otherwise.

### XPlus_FillMemory

```c
void *XPlus_FillMemory(void *destination, int fillValue, u32 byteCount);
```

Sets every byte of a block to one value, like memset.

Behavior:

- Writes single bytes up to a word boundary, then whole words while more than 4 bytes remain, then the last bytes singly.

Parameters:

- `destination`: block to fill.
- `fillValue`: value to store; only the low 8 bits are used.
- `byteCount`: number of bytes; 0 writes nothing.

Returns: destination.

### XPlus_SearchSortedArray

```c
s32 XPlus_SearchSortedArray(s32 *index, u8 *base, s32 count, void *key, s32 stride, s32 (*compare)(void *, void *));
```

Original bug: The backward scan never compares the element at index 0, so when it and element 1 both match, index 1 is reported.

Binary searches a sorted array for a key and reports the match index or insertion point.

Behavior:

- Probes with compare(key, element). On a match steps backward over equal elements to the earliest one it examines. Writes the resulting index through index.

Parameters:

- `index`: receives the match index, or the insertion point when absent; may be 0.
- `base`: first element.
- `count`: number of elements.
- `key`: value passed as the first argument of compare.
- `stride`: size of one element in bytes.
- `compare`: returns negative, zero or positive as key sorts before, equal to or after the element.

Returns: 1 when a match is found, otherwise 0.

### XPlus_SeedRandomGenerator

```c
void XPlus_SeedRandomGenerator(int seed);
```

Sets the state of the pseudo random generator.

Behavior:

- Writes g_xplusRandomState; equal seeds reproduce the same sequence.

Parameters:

- `seed`: new state.

### XPlus_NextRandomInteger

```c
s32 XPlus_NextRandomInteger(void);
```

Advances the linear congruential generator and returns 15 bits of the new state.

Behavior:

- Replaces g_xplusRandomState with state * 0x343FD + 0x269EC3.

Returns: bits 16 to 30 of the new state, 0 to 32767.

### XPlus_StringLength

```c
s32 XPlus_StringLength(const char *string);
```

Counts the bytes of a string, like strlen.

Behavior:

- Scans to the terminating NUL; no side effects.

Parameters:

- `string`: NUL-terminated string.

Returns: the number of bytes before the terminator.

### XPlus_CopyString

```c
u8 *XPlus_CopyString(u8 *destination, u8 *source);
```

Copies a string including its terminator, like strcpy.

Behavior:

- Writes source bytes to destination up to and including the NUL; no bounds check.

Parameters:

- `destination`: buffer large enough for source and its terminator.
- `source`: NUL-terminated string.

Returns: destination.

### XPlus_CopyStringBounded

```c
u8 *XPlus_CopyStringBounded(u8 *destination, u8 *source, s32 count);
```

Copies a string into a span of exactly count bytes, like strncpy.

Behavior:

- Copies up to count bytes and fills the rest of the span with zeros after a terminator. The result is not terminated when source holds count or more characters.

Parameters:

- `destination`: buffer of at least count bytes.
- `source`: NUL-terminated string.
- `count`: number of bytes to write; MUST NOT be negative.

Returns: destination.

### XPlus_AppendString

```c
u8 *XPlus_AppendString(u8 *destination, u8 *source);
```

Appends a string to the end of another, like strcat.

Behavior:

- Writes source, with its terminator, over the terminator of destination; no bounds check.

Parameters:

- `destination`: terminated string with room for the result.
- `source`: NUL-terminated string to append.

Returns: destination.

### XPlus_AppendStringBounded

```c
u8 *XPlus_AppendStringBounded(u8 *destination, u8 *source, s32 count);
```

Appends at most count characters of a string to another, like strncat.

Behavior:

- Writes source over the terminator of destination and always leaves the result terminated.

Parameters:

- `destination`: terminated string with room for count more characters and a terminator.
- `source`: string to append.
- `count`: maximum number of characters to append; MUST NOT be negative.

Returns: destination.

### XPlus_CompareStrings

```c
s32 XPlus_CompareStrings(const void *leftString, const void *rightString);
```

Orders two strings byte by byte, like strcmp.

Behavior:

- Compares unsigned bytes until they differ or both end; no side effects.

Parameters:

- `leftString`: first terminated string.
- `rightString`: second terminated string.

Returns: left byte minus right byte at the first difference, or 0 when equal.

### XPlus_CompareStringsBounded

```c
s32 XPlus_CompareStringsBounded(u8 *a, u8 *b, s32 count);
```

Orders two strings by at most count characters, like strncmp.

Behavior:

- Compares unsigned bytes until they differ, a terminates or the count is reached; no side effects.

Parameters:

- `a`: first string.
- `b`: second string.
- `count`: maximum number of characters; MUST NOT be negative.

Returns: a byte minus b byte at the stopping position, or 0 when count is 0.

### XPlus_CompareStringsIgnoreCase

```c
s32 XPlus_CompareStringsIgnoreCase(u8 *a, u8 *b);
```

Orders two strings treating ASCII upper and lower case letters as equal.

Behavior:

- Lowercases one byte of each and recurses while they match and b has not ended, so stack depth grows with the length of the common prefix.

Parameters:

- `a`: first terminated string.
- `b`: second terminated string.

Returns: lowercased a byte minus lowercased b byte at the stopping position, 0 when equal.

### XPlus_FindLastCharacter

```c
u8 *XPlus_FindLastCharacter(u8 *s, int c);
```

Finds the last occurrence of a character in a string, like strrchr.

Behavior:

- Walks to the terminator and searches backward; no side effects.

Parameters:

- `s`: NUL-terminated string.
- `c`: character to find, truncated to 8 bits; 0 finds the terminator.

Returns: a pointer to the occurrence, or 0 when there is none.

### XPlus_UppercaseString

```c
u8 *XPlus_UppercaseString(u8 *string);
```

Converts the ASCII lower case letters of a string to upper case in place.

Behavior:

- Rewrites 'a' to 'z' up to the terminator; other bytes stay.

Parameters:

- `string`: NUL-terminated string, or 0.

Returns: string; 0 for a null argument.

### XPlus_LowercaseString

```c
u8 *XPlus_LowercaseString(u8 *string);
```

Converts the ASCII upper case letters of a string to lower case in place.

Behavior:

- Rewrites 'A' to 'Z' up to the terminator; other bytes stay.

Parameters:

- `string`: NUL-terminated string, or 0.

Returns: string; 0 for a null argument.

### XPlus_FindPatternEnd

```c
u8 *XPlus_FindPatternEnd(u8 *text, u8 *pattern);
```

Original bug: The search never backtracks after a partial match, so it misses occurrences that start inside it, such as "aab" in "aaab".

Searches text for a pattern and returns the position just past the match found.

Behavior:

- Skips to the pattern's first character, matches forward and, on a mismatch, resumes at the mismatching byte; no side effects.

Parameters:

- `text`: NUL-terminated string to search.
- `pattern`: NUL-terminated pattern; an empty pattern matches at the end of a non-empty text.

Returns: the byte after the match, or 0 when none is found or text is empty.

### XPlus_UppercaseCharacter

```c
int XPlus_UppercaseCharacter(int c);
```

Converts a lower case ASCII letter to upper case, like toupper.

Behavior:

- Pure computation; no side effects.

Parameters:

- `c`: character code.

Returns: the upper case letter for 'a' to 'z', otherwise c.

### XPlus_LowercaseCharacter

```c
int XPlus_LowercaseCharacter(int c);
```

Converts an upper case ASCII letter to lower case, like tolower.

Behavior:

- Pure computation; no side effects.

Parameters:

- `c`: character code.

Returns: the lower case letter for 'A' to 'Z', otherwise c.

### XPlus_ParseDecimalInteger

```c
s32 XPlus_ParseDecimalInteger(u8 *text);
```

Parses a signed decimal integer from text, like atoi.

Behavior:

- Skips leading spaces, takes one optional '-' or '+' and accumulates digits until the first other byte. Overflow is not detected.

Parameters:

- `text`: NUL-terminated text to parse.

Returns: the parsed value, 0 when no digits follow.

### XPlus_FormatDecimalInteger

```c
void XPlus_FormatDecimalInteger(s32 n, char *s);
```

Original bug: The value -2147483648 cannot be negated and produces a single non-digit character after the '-'.

Writes a signed integer as decimal text.

Behavior:

- Stores the digits in reverse with a leading '-' for negatives, reverses them in place and terminates the string.

Parameters:

- `n`: value to format.
- `s`: destination of at least 12 bytes.

### XPlus_CopyBytes

```c
void *XPlus_CopyBytes(void *destination, const void *source, s32 bytes);
```

Copies bytes between possibly overlapping blocks through XPlus_MoveMemory.

Behavior:

- Does nothing when bytes is 0.

Parameters:

- `destination`: destination block.
- `source`: source block.
- `bytes`: number of bytes; MUST NOT be negative.

Returns: destination.

### XPlus_FillBytes

```c
void *XPlus_FillBytes(void *destination, int value, u32 count);
```

Sets a number of bytes of a block to one value, like memset.

Behavior:

- Writes single bytes up to a word boundary, then whole words while more than 4 bytes remain, then the last bytes singly.

Parameters:

- `destination`: block to fill.
- `value`: value to store; only the low 8 bits are used.
- `count`: number of bytes; 0 writes nothing.

Returns: destination.

### XPlus_FindByte

```c
u8 *XPlus_FindByte(u8 *buffer, s32 value, s32 length);
```

Finds the first byte of a buffer equal to a value, like memchr.

Behavior:

- Scans forward; no side effects.

Parameters:

- `buffer`: bytes to search.
- `value`: byte to find; only the low 8 bits are used.
- `length`: number of bytes to search; MUST NOT be negative.

Returns: a pointer to the match, or 0 when there is none.

### XPlus_CompareMemory

```c
s32 XPlus_CompareMemory(u8 *a, u8 *b, s32 count);
```

Original bug: On a word mismatch both pointers are moved back one word before the byte comparison. A mismatch in the first word therefore compares the 4 bytes before each buffer, and a difference there decides the result.

Pointer hazard: Such a mismatch reads memory before a and b.

Orders two blocks of bytes, like memcmp.

Behavior:

- When count is at least 4 and both pointers are word aligned, skips equal words first, then compares the remaining bytes unsigned; otherwise compares byte by byte.

Parameters:

- `a`: first block.
- `b`: second block.
- `count`: number of bytes to compare.

Returns: -1 when a sorts first, 1 when b does, 0 when equal.

### XPlus_UpdateCrc32

```c
u32 XPlus_UpdateCrc32(u8 *data, u32 length, u32 crc);
```

Computes the reflected CRC-32 (polynomial 0xEDB88320) of a buffer, continuing a previous value.

Behavior:

- Rebuilds the 256-entry table on the stack (1 KB) on every call and inverts crc on entry and exit, so results chain across calls.

Parameters:

- `data`: bytes to checksum.
- `length`: number of bytes.
- `crc`: result of the previous call, or 0 to start.

Returns: the updated CRC.

### XPlus_BuildPath

```c
void XPlus_BuildPath(u8 *path, u8 *drive, u8 *directory, u8 *name, u8 *extensionArg);
```

Assembles a path from drive, directory, file name and extension, like _makepath.

Behavior:

- Writes the first drive character and ':', the directory followed by '\\' unless it ends in '/' or '\\', the name, then '.' unless the extension begins with one, and the extension. Null or empty parts are skipped and the result is terminated.

Parameters:

- `path`: destination large enough for all parts; no bounds check.
- `drive`: drive string, or 0; only its first character is used.
- `directory`: directory string, or 0.
- `name`: file name, or 0.
- `extensionArg`: extension, or 0.

### XPlus_InitializeSemaphore

```c
void XPlus_InitializeSemaphore(void *messageSemaphore);
```

Sets up a message queue as a binary semaphore that starts free.

Behavior:

- Creates a one-slot queue using the message word inside the structure and sends it the message 1.

Parameters:

- `messageSemaphore`: MessageSemaphore storage, which MUST outlive every use.

### XPlus_AcquireSemaphore

```c
void XPlus_AcquireSemaphore(s32 queue);
```

Takes the semaphore, waiting until it is free.

Behavior:

- Blocks the calling thread on the queue and stores the received message 24 bytes past its start.

Parameters:

- `queue`: address of an initialized MessageSemaphore.

### XPlus_ReleaseSemaphore

```c
void XPlus_ReleaseSemaphore(s32 *queue);
```

Gives the semaphore back.

Behavior:

- Sends the message 1 with blocking, which may wake a waiting thread. Releasing a semaphore that is already free blocks the caller until it is taken.

Parameters:

- `queue`: initialized semaphore queue.

---

## Related

- Uses: [navigation_graph](../../../Include/Common/navigation_graph.md), [particle_lighting](../../../Include/Common/particle_lighting.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [rest_source_records](../../../Include/Data/rest_source_records.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
