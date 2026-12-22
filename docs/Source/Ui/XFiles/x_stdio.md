<!-- cakeunbake:generated, do not edit by hand -->

[Prev](x_plus.md) | [Up](../../../Home.md) | Next

# x_stdio

Source: `Source/Ui/XFiles/x_stdio.c`

## Data

None.

## Functions

### XStdio_FormatScratchBuffer

```c
u8 *XStdio_FormatScratchBuffer(u8 *fmt0, ...);
```

No docblock yet.

### XStdio_FormatGermanScratchBuffer

```c
int *XStdio_FormatGermanScratchBuffer(int format, ...);
```

No docblock yet.

### XStdio_PrintText

```c
s32 XStdio_PrintText(s32 fmt0, ...);
```

No docblock yet.

### XStdio_PrintTextWithArguments

```c
s32 XStdio_PrintTextWithArguments(s32 stream, s32 writeContext, s32 fmt0, ...);
```

No docblock yet.

### guard_address

```c
inline static s32 *guard_address(void);
```

No docblock yet.

### increment_guard

```c
inline static s32 increment_guard(s32 *counter);
```

No docblock yet.

### read_resource_word

```c
static inline s32 read_resource_word(s32 *word);
```

No docblock yet.

### write_resource_word

```c
static inline void write_resource_word(s32 *word, s32 value);
```

No docblock yet.

### write_resource_buffer

```c
static inline void write_resource_buffer(u8 **buffer, void *allocation);
```

No docblock yet.

### clear_resource_state

```c
static inline void clear_resource_state(void);
```

No docblock yet.

### XStdio_FormatBuffer

```c
s32 XStdio_FormatBuffer(void *goal, s32 fmt0, ...);
```

Pass the variadic tail address to the formatter and retain its result.

### XStdio_PrintStream

```c
s32 XStdio_PrintStream(void *stream, const char *format, ...);
```

No docblock yet.

### XStdio_InitializeStreams

```c
void XStdio_InitializeStreams(void);
```

No docblock yet.

### XStdio_ShutdownStreams

```c
void XStdio_ShutdownStreams(void);
```

No docblock yet.

### XStdio_OpenStream

```c
s32 XStdio_OpenStream(const void *name, const void *mode);
```

No docblock yet.

### XStdio_CloseStream

```c
void XStdio_CloseStream(s32 handle);
```

No docblock yet.

### XStdio_ReadStream

```c
s32 XStdio_ReadStream(void *destination, s32 elementSize, s32 count, s32 handle);
```

No docblock yet.

### XStdio_WriteStreamNoop

```c
s32 XStdio_WriteStreamNoop(const unsigned char *data, s32 size, s32 count, void *stream);
```

Return the constant false result used by callers.

### XStdio_ReadUnavailable

```c
int XStdio_ReadUnavailable(void);
```

Return the zero status used by callers.

### XStdio_SeekStream

```c
s32 XStdio_SeekStream(s32 handle, s32 offset, s32 origin);
```

No docblock yet.

### XStdio_QueryStreamPosition

```c
void XStdio_QueryStreamPosition(void);
```

No docblock yet.

### XStdio_QueryStreamEnd

```c
void XStdio_QueryStreamEnd(void);
```

No docblock yet.

### XStdio_ReadCharacter

```c
s32 XStdio_ReadCharacter(s32 stream);
```

No docblock yet.

### XStdio_WriteUnavailable

```c
int XStdio_WriteUnavailable(void);
```

No docblock yet.

### XStdio_FormatScratchArgumentList

```c
s32 *XStdio_FormatScratchArgumentList(s32 fmt0, s32 argumentList);
```

No docblock yet.

### XStdio_SetStreamCallbacks

```c
void XStdio_SetStreamCallbacks(ResourceOpenCallback openCallback, s32 closeCallback, ResourceReadCallback readCallback, s32 writeCallback, ResourceSeekCallback seekCallback, FuncPtr tellCallback, FuncPtr endCallback);
```

No docblock yet.

### XStdio_LoadMemoryStream

```c
void XStdio_LoadMemoryStream(void);
```

No docblock yet.

### XStdio_FreeMemoryStream

```c
void XStdio_FreeMemoryStream(void);
```

No docblock yet.

### XStdio_OpenMemoryStream

```c
s32 XStdio_OpenMemoryStream(const void *name, const void *mode);
```

No docblock yet.

### XStdio_CloseMemoryStream

```c
void XStdio_CloseMemoryStream(void);
```

Clear the global word.

### XStdio_ReadMemoryStream

```c
s32 XStdio_ReadMemoryStream(s32 handle, void *destination, s32 bytes);
```

No docblock yet.

### XStdio_WriteMemoryStreamNoop

```c
int XStdio_WriteMemoryStreamNoop(void);
```

Return the false result used by callers.

### XStdio_SeekMemoryStream

```c
s32 XStdio_SeekMemoryStream(s32 handle, s32 offset, s32 origin);
```

No docblock yet.

### XStdio_TellMemoryStream

```c
unsigned int XStdio_TellMemoryStream(void);
```

Return the first global state word.

### XStdio_IsMemoryStreamAtEnd

```c
int XStdio_IsMemoryStreamAtEnd(void);
```

No docblock yet.

### XStdio_SetTextOutputCallbacks

```c
void XStdio_SetTextOutputCallbacks(int first, int second);
```

Store two values in the paired global words.

---

## Related

- Uses: [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [engine_data_source](../../../Include/System/engine_data_source.md), [stdarg](../../../Include/stdarg.md)
- Used By: none
- Related Blobs: none
