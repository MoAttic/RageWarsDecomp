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

Pointer hazard: The buffer is 512 bytes and the output length is not checked.

Formats printf-style arguments into the shared scratch buffer.

Behavior:

- Overwrites g_stdioFormatBuffer through Gfx_FormatArgumentList and stores the length in g_stdioFormattedLength.

Parameters:

- `fmt0`: format string.

Returns: g_stdioFormatBuffer, valid until the next formatting call.

### XStdio_FormatGermanScratchBuffer

```c
int *XStdio_FormatGermanScratchBuffer(int format, ...);
```

Pointer hazard: The buffer is 512 bytes and the output length is not checked.

Formats printf-style arguments into the shared scratch buffer (DE and EU builds).

Behavior:

- Overwrites g_stdioFormatBuffer through Gfx_FormatArgumentList and stores the length in g_stdioFormattedLength.

Parameters:

- `format`: address of the format string.

Returns: g_stdioFormatBuffer, valid until the next formatting call.

### XStdio_PrintText

```c
s32 XStdio_PrintText(s32 fmt0, ...);
```

Pointer hazard: The buffer is 512 bytes and the output length is not checked.

Formats text and passes it to the installed scratch text callback.

Behavior:

- Overwrites g_stdioFormatBuffer and g_stdioFormattedLength, then calls g_stdioScratchCallback with the buffer when one is installed.

Parameters:

- `fmt0`: address of the format string.

Returns: the formatted length without the terminator.

### XStdio_PrintTextWithArguments

```c
s32 XStdio_PrintTextWithArguments(s32 stream, s32 writeContext, s32 fmt0, ...);
```

Pointer hazard: The callback is not checked for null; it MUST be installed first. Output past 512 bytes overruns the buffer.

Formats text and passes it with two caller values to the argument write callback.

Behavior:

- Overwrites g_stdioFormatBuffer and g_stdioFormattedLength, then calls g_stdioArgumentWriteCallback with the buffer, stream and writeContext.

Parameters:

- `stream`: second argument of the callback.
- `writeContext`: third argument of the callback.
- `fmt0`: address of the format string.

Returns: the formatted length without the terminator.

### guard_address

```c
inline static s32 *guard_address(void);
```

Locates the stream initialization counter.

Behavior:

- No side effects.

Returns: the address of g_stdioResourceOpenCount.

### increment_guard

```c
inline static s32 increment_guard(s32 *counter);
```

Post-increments a counter.

Behavior:

- Adds 1 to the counter in place.

Parameters:

- `counter`: counter to increment.

Returns: the value before the increment.

### read_resource_word

```c
static inline s32 read_resource_word(s32 *word);
```

Loads one word of the resource stream state.

Behavior:

- No side effects.

Parameters:

- `word`: address to read.

Returns: the word.

### write_resource_word

```c
static inline void write_resource_word(s32 *word, s32 value);
```

Stores one word of the resource stream state.

Behavior:

- Writes value to the address.

Parameters:

- `word`: address to write.
- `value`: value to store.

### write_resource_buffer

```c
static inline void write_resource_buffer(u8 **buffer, void *allocation);
```

Stores the data pointer of the resource stream.

Behavior:

- Writes allocation through buffer.

Parameters:

- `buffer`: location of the data pointer.
- `allocation`: pointer to store.

### clear_resource_state

```c
static inline void clear_resource_state(void);
```

Marks the resource stream as unloaded.

Behavior:

- Zeroes the data pointer, opened flag and ready flag of g_stdioResourceStream; frees nothing.

### XStdio_FormatBuffer

```c
s32 XStdio_FormatBuffer(void *goal, s32 fmt0, ...);
```

Formats printf-style arguments into a caller buffer, like sprintf.

Behavior:

- Writes the terminated text to goal and stores its length in g_stdioFormattedLength.

Parameters:

- `goal`: destination large enough for the result; no bounds check.
- `fmt0`: address of the format string.

Returns: the formatted length without the terminator.

### XStdio_PrintStream

```c
s32 XStdio_PrintStream(void *stream, const char *format, ...);
```

Pointer hazard: The buffer is 512 bytes and the output length is not checked.

Formats text and sends it to a stream with a carriage return inserted before each newline.

Behavior:

- Overwrites g_stdioFormatBuffer and hands each run and carriage return to XStdio_WriteStreamNoop, which discards them. g_stdioFormattedLength is not updated.

Parameters:

- `stream`: stream handed to the write routine.
- `format`: format string.

Returns: the formatted length plus one for each newline.

### XStdio_InitializeStreams

```c
void XStdio_InitializeStreams(void);
```

Loads the resource stream from the cartridge and installs the memory stream callbacks on the first call.

Behavior:

- Increments g_stdioResourceOpenCount and returns if it was already nonzero. Otherwise sets the ready cookie, loads the data if not ready (allocates a version-specific size, reads it from cartridge address 0x200000 and waits) and installs the seven memory stream functions as callbacks.

### XStdio_ShutdownStreams

```c
void XStdio_ShutdownStreams(void);
```

Original bug: The data is freed on every call, even while the count shows other users, and a later XStdio_InitializeStreams does not reload it until the count is 0.

Releases one initialization count and unloads the resource stream.

Behavior:

- Decrements g_stdioResourceOpenCount, frees the stream data if present and clears its data pointer, opened and ready flags. The callbacks stay installed.

### XStdio_OpenStream

```c
s32 XStdio_OpenStream(const void *name, const void *mode);
```

Pointer hazard: The callback is not checked for null.

Opens a stream through the installed open callback.

Behavior:

- Calls g_stdioOpenCallback; with the memory stream installed this rewinds it.

Parameters:

- `name`: stream name.
- `mode`: open mode string.

Returns: the handle the callback returns.

### XStdio_CloseStream

```c
void XStdio_CloseStream(s32 handle);
```

Pointer hazard: The callback is not checked for null.

Closes a stream through the installed close callback.

Behavior:

- Calls g_stdioCloseCallback.

Parameters:

- `handle`: stream handle.

### XStdio_ReadStream

```c
s32 XStdio_ReadStream(void *destination, s32 elementSize, s32 count, s32 handle);
```

Reads elements from a stream through the installed read callback, like fread.

Behavior:

- Calls g_stdioReadCallback for elementSize * count bytes unless that product is 0.

Parameters:

- `destination`: buffer of at least elementSize * count bytes.
- `elementSize`: size of one element in bytes.
- `count`: number of elements.
- `handle`: stream handle.

Returns: the callback result divided by elementSize, or 0 when nothing is requested.

Note: XStdio_ReadMemoryStream returns 1 rather than a byte count, so with it the result is 1 only when elementSize is 1 and otherwise 0.

### XStdio_WriteStreamNoop

```c
s32 XStdio_WriteStreamNoop(const unsigned char *data, s32 size, s32 count, void *stream);
```

Discards data written to a stream.

Behavior:

- Does nothing.

Parameters:

- `data`: not read.
- `size`: not read.
- `count`: not read.
- `stream`: not read.

Returns: always 0.

### XStdio_ReadUnavailable

```c
int XStdio_ReadUnavailable(void);
```

Stands in for an unsupported read.

Behavior:

- Does nothing.

Returns: always 0.

### XStdio_SeekStream

```c
s32 XStdio_SeekStream(s32 handle, s32 offset, s32 origin);
```

Moves a stream position through the installed seek callback.

Behavior:

- Calls g_stdioSeekCallback.

Parameters:

- `handle`: stream handle.
- `offset`: byte offset.
- `origin`: origin code of the callback; 0 is the start for the memory stream.

Returns: the callback's status.

### XStdio_QueryStreamPosition

```c
void XStdio_QueryStreamPosition(void);
```

Pointer hazard: The callback is not checked for null.

Invokes the installed tell callback.

Behavior:

- Calls g_stdioTellCallback with no arguments and drops its result.

### XStdio_QueryStreamEnd

```c
void XStdio_QueryStreamEnd(void);
```

Pointer hazard: The callback is not checked for null.

Invokes the installed end-of-stream callback.

Behavior:

- Calls g_stdioEndCallback with no arguments and drops its result.

### XStdio_ReadCharacter

```c
s32 XStdio_ReadCharacter(s32 stream);
```

Reads one byte from a stream, like fgetc.

Behavior:

- Calls g_stdioReadCallback for 1 byte.

Parameters:

- `stream`: stream handle.

Returns: the byte, 0 to 255, or -1 when the callback returns 0.

### XStdio_WriteUnavailable

```c
int XStdio_WriteUnavailable(void);
```

Stands in for an unsupported write.

Behavior:

- Does nothing.

Returns: always 0.

### XStdio_FormatScratchArgumentList

```c
s32 *XStdio_FormatScratchArgumentList(s32 fmt0, s32 argumentList);
```

Pointer hazard: The buffer is 512 bytes and the output length is not checked.

Formats a prepared argument list into the shared scratch buffer, like vsprintf.

Behavior:

- Overwrites g_stdioFormatBuffer and g_stdioFormattedLength.

Parameters:

- `fmt0`: address of the format string.
- `argumentList`: address of the variable arguments.

Returns: g_stdioFormatBuffer.

### XStdio_SetStreamCallbacks

```c
void XStdio_SetStreamCallbacks(ResourceOpenCallback openCallback, s32 closeCallback, ResourceReadCallback readCallback, s32 writeCallback, ResourceSeekCallback seekCallback, FuncPtr tellCallback, FuncPtr endCallback);
```

Installs the functions that implement stream access.

Behavior:

- Overwrites the seven stream callback globals.

Parameters:

- `openCallback`: open function.
- `closeCallback`: address of the close function.
- `readCallback`: read function.
- `writeCallback`: address of the write function.
- `seekCallback`: seek function.
- `tellCallback`: tell function.
- `endCallback`: end-of-stream function.

### XStdio_LoadMemoryStream

```c
void XStdio_LoadMemoryStream(void);
```

Loads the resource stream from the cartridge when it is not already ready.

Behavior:

- Allocates a version-specific number of bytes, reads them from cartridge address 0x200000, waits, clears the opened flag and sets ready. Does not change the open count or the callbacks.

### XStdio_FreeMemoryStream

```c
void XStdio_FreeMemoryStream(void);
```

Unloads the resource stream.

Behavior:

- Frees the data if present and clears the data pointer, opened and ready flags.

### XStdio_OpenMemoryStream

```c
s32 XStdio_OpenMemoryStream(const void *name, const void *mode);
```

Rewinds the single memory stream and marks it open.

Behavior:

- Sets the cursor to 0 and the opened flag to 1. Scans mode without using the result and does not check that data is loaded.

Parameters:

- `name`: not read.
- `mode`: NUL-terminated mode string; its content has no effect.

Returns: always 1, the handle.

### XStdio_CloseMemoryStream

```c
void XStdio_CloseMemoryStream(void);
```

Marks the memory stream closed.

Behavior:

- Clears the opened flag; the data stays loaded.

### XStdio_ReadMemoryStream

```c
s32 XStdio_ReadMemoryStream(s32 handle, void *destination, s32 bytes);
```

Pointer hazard: Neither the loaded state nor the end of the data is checked.

Copies bytes from the memory stream at its cursor.

Behavior:

- Copies bytes into destination and advances the cursor by that amount.

Parameters:

- `handle`: not read.
- `destination`: buffer of at least bytes bytes.
- `bytes`: number of bytes to copy; MUST NOT be negative.

Returns: always 1, not a byte count.

### XStdio_WriteMemoryStreamNoop

```c
int XStdio_WriteMemoryStreamNoop(void);
```

Discards writes to the read-only memory stream.

Behavior:

- Does nothing.

Returns: always 0.

### XStdio_SeekMemoryStream

```c
s32 XStdio_SeekMemoryStream(s32 handle, s32 offset, s32 origin);
```

Moves the memory stream cursor.

Behavior:

- Resets the cursor first when origin is 0, then adds offset. Every other origin seeks from the current position. No range check.

Parameters:

- `handle`: not read.
- `offset`: signed byte offset.
- `origin`: 0 for the start of the data, anything else for the current position.

Returns: always 0.

### XStdio_TellMemoryStream

```c
unsigned int XStdio_TellMemoryStream(void);
```

Reports the memory stream position.

Behavior:

- No side effects.

Returns: the cursor in bytes from the start.

### XStdio_IsMemoryStreamAtEnd

```c
int XStdio_IsMemoryStreamAtEnd(void);
```

Tests whether the cursor sits exactly at the end of the data.

Behavior:

- No side effects.

Returns: 1 when the cursor equals the size, otherwise 0, including past the end.

### XStdio_SetTextOutputCallbacks

```c
void XStdio_SetTextOutputCallbacks(int first, int second);
```

Installs the two receivers of printed text.

Behavior:

- Writes g_stdioScratchCallback and g_stdioArgumentWriteCallback.

Parameters:

- `first`: address of the callback used by XStdio_PrintText, or 0.
- `second`: address of the callback used by XStdio_PrintTextWithArguments.

---

## Related

- Uses: [resident_event_handler](../../../Include/Common/resident_event_handler.md), [texture](../../../Include/Common/texture.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [engine_data_source](../../../Include/System/engine_data_source.md), [stdarg](../../../Include/stdarg.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
