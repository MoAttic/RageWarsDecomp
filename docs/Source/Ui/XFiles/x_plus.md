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

No docblock yet.

### XPlus_ParseDecimalDouble

```c
f64 XPlus_ParseDecimalDouble(u8 *text);
```

No docblock yet.

### path_length

```c
static inline s32 path_length(u8 *text);
```

No docblock yet.

### copy_part

```c
static inline void copy_part(u8 *dst, u8 *src, s32 limit);
```

No docblock yet.

### XPlus_SplitPath

```c
void XPlus_SplitPath(u8 *path, u8 *drive, u8 *dir, u8 *name, u8 *ext);
```

No docblock yet.

### XPlus_PartitionSortRange

```c
void XPlus_PartitionSortRange(char *base, char *max);
```

No docblock yet.

### XPlus_SortArray

```c
void XPlus_SortArray(char *base, s32 count, s32 elementSize, s32 (*compareElements)(char *left, char *right));
```

No docblock yet.

### XPlus_FillMemory

```c
void *XPlus_FillMemory(void *destination, int fillValue, u32 byteCount);
```

No docblock yet.

### XPlus_SearchSortedArray

```c
s32 XPlus_SearchSortedArray(s32 *index, u8 *base, s32 count, void *key, s32 stride, s32 (*compare)(void *, void *));
```

No docblock yet.

### XPlus_SeedRandomGenerator

```c
void XPlus_SeedRandomGenerator(int seed);
```

No docblock yet.

### XPlus_NextRandomInteger

```c
s32 XPlus_NextRandomInteger(void);
```

No docblock yet.

### XPlus_StringLength

```c
s32 XPlus_StringLength(const char *string);
```

Return strlen(string) (byte count not including the terminating NUL).

### XPlus_CopyString

```c
u8 *XPlus_CopyString(u8 *destination, u8 *source);
```

No docblock yet.

### XPlus_CopyStringBounded

```c
u8 *XPlus_CopyStringBounded(u8 *destination, u8 *source, s32 count);
```

strncpy: copy up to count bytes from source to destination, NUL-padding the remainder.

### XPlus_AppendString

```c
u8 *XPlus_AppendString(u8 *destination, u8 *source);
```

No docblock yet.

### XPlus_AppendStringBounded

```c
u8 *XPlus_AppendStringBounded(u8 *destination, u8 *source, s32 count);
```

No docblock yet.

### XPlus_CompareStrings

```c
s32 XPlus_CompareStrings(const void *leftString, const void *rightString);
```

No docblock yet.

### XPlus_CompareStringsBounded

```c
s32 XPlus_CompareStringsBounded(u8 *a, u8 *b, s32 count);
```

No docblock yet.

### XPlus_CompareStringsIgnoreCase

```c
s32 XPlus_CompareStringsIgnoreCase(u8 *a, u8 *b);
```

No docblock yet.

### XPlus_FindLastCharacter

```c
u8 *XPlus_FindLastCharacter(u8 *s, int c);
```

No docblock yet.

### XPlus_UppercaseString

```c
u8 *XPlus_UppercaseString(u8 *string);
```

In-place ASCII-uppercase a NUL-terminated string; NULL-safe.

### XPlus_LowercaseString

```c
u8 *XPlus_LowercaseString(u8 *string);
```

In-place ASCII-lowercase a NUL-terminated string; NULL-safe.

### XPlus_FindPatternEnd

```c
u8 *XPlus_FindPatternEnd(u8 *text, u8 *pattern);
```

No docblock yet.

### XPlus_UppercaseCharacter

```c
int XPlus_UppercaseCharacter(int c);
```

Convert a lowercase ASCII letter to uppercase.

### XPlus_LowercaseCharacter

```c
int XPlus_LowercaseCharacter(int c);
```

Convert an uppercase ASCII letter to lowercase.

### XPlus_ParseDecimalInteger

```c
s32 XPlus_ParseDecimalInteger(u8 *text);
```

No docblock yet.

### XPlus_FormatDecimalInteger

```c
void XPlus_FormatDecimalInteger(s32 n, char *s);
```

No docblock yet.

### XPlus_CopyBytes

```c
void *XPlus_CopyBytes(void *destination, const void *source, s32 bytes);
```

No docblock yet.

### XPlus_FillBytes

```c
void *XPlus_FillBytes(void *destination, int value, u32 count);
```

No docblock yet.

### XPlus_FindByte

```c
u8 *XPlus_FindByte(u8 *buffer, s32 value, s32 length);
```

No docblock yet.

### XPlus_CompareMemory

```c
s32 XPlus_CompareMemory(u8 *a, u8 *b, s32 count);
```

No docblock yet.

### XPlus_UpdateCrc32

```c
u32 XPlus_UpdateCrc32(u8 *data, u32 length, u32 crc);
```

Compute a CRC-32 over length bytes, continuing from crc.

### XPlus_BuildPath

```c
void XPlus_BuildPath(u8 *path, u8 *drive, u8 *directory, u8 *name, u8 *extensionArg);
```

No docblock yet.

### XPlus_InitializeSemaphore

```c
void XPlus_InitializeSemaphore(void *messageSemaphore);
```

No docblock yet.

### XPlus_AcquireSemaphore

```c
void XPlus_AcquireSemaphore(s32 queue);
```

No docblock yet.

### XPlus_ReleaseSemaphore

```c
void XPlus_ReleaseSemaphore(s32 *queue);
```

No docblock yet.

---

## Related

- Uses: [rest_source_records](../../../Include/Data/rest_source_records.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
