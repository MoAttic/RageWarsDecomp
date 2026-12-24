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

Formats a variable argument list into the shared scratch buffer and records its length.

Behavior:

- Formats text from a format string and arguments into the shared scratch buffer and returns that buffer.

Parameters:

- `fmt0`: format string.

Returns: the scratch buffer.

### XStdio_FormatGermanScratchBuffer

```c
int *XStdio_FormatGermanScratchBuffer(int format, ...);
```

Formats a variable argument list into the shared scratch buffer and records its length.

Behavior:

- Formats text into the shared scratch buffer for the German build and returns that buffer.

Parameters:

- `format`: format string.

Returns: the scratch buffer.

### XStdio_PrintText

```c
s32 XStdio_PrintText(s32 fmt0, ...);
```

Formats a variable argument list into the scratch buffer and passes it to the text output callback.

Behavior:

- Formats text and hands it to the installed text output callback, such as the on screen log.

Parameters:

- `fmt0`: format string.

Returns: the formatted length.

### XStdio_PrintTextWithArguments

```c
s32 XStdio_PrintTextWithArguments(s32 stream, s32 writeContext, s32 fmt0, ...);
```

Formats a variable argument list into the scratch buffer and passes it to the argument write callback with the stream and context.

Behavior:

- Formats text and hands it, with a stream and write context, to the installed argument write callback.

Parameters:

- `stream`: stream passed to the callback.
- `writeContext`: context passed to the callback.
- `fmt0`: format string.

Returns: the formatted length.

### guard_address

```c
inline static s32 *guard_address(void);
```

Gives the address of the stream open counter.

Returns: the counter address.

### increment_guard

```c
inline static s32 increment_guard(s32 *counter);
```

Increments a counter and gives its previous value.

Parameters:

- `counter`: counter to increment.

Returns: the value before the increment.

### read_resource_word

```c
static inline s32 read_resource_word(s32 *word);
```

Reads a word of the resource stream state.

Parameters:

- `word`: word to read.

Returns: the value.

### write_resource_word

```c
static inline void write_resource_word(s32 *word, s32 value);
```

Writes a word of the resource stream state.

Parameters:

- `word`: word to write.
- `value`: value to store.

### write_resource_buffer

```c
static inline void write_resource_buffer(u8 **buffer, void *allocation);
```

Stores a buffer pointer in the resource stream state.

Parameters:

- `buffer`: location that receives the pointer.
- `allocation`: buffer to store.

### clear_resource_state

```c
static inline void clear_resource_state(void);
```

Clears the data pointer, opened flag and ready flag of the resource stream.

### XStdio_FormatBuffer

```c
s32 XStdio_FormatBuffer(void *goal, s32 fmt0, ...);
```

Formats a variable argument list into a caller buffer and records the length.

Behavior:

- Formats text into a buffer the caller supplies and reports how long it came out.

Parameters:

- `goal`: buffer that receives the text.
- `fmt0`: format string.

Returns: the formatted length.

### XStdio_PrintStream

```c
s32 XStdio_PrintStream(void *stream, const char *format, ...);
```

Formats a variable argument list and writes it to a stream, inserting a carriage return before each newline.

Behavior:

- Formats text and writes it to a stream, turning each line feed into a carriage return and line feed.

Parameters:

- `stream`: stream to write to.
- `format`: format string.

Returns: the number of characters written.

### XStdio_InitializeStreams

```c
void XStdio_InitializeStreams(void);
```

On the first call, loads the resource stream from the cartridge and installs the memory stream callbacks.

Behavior:

- Prepares stream input and output once, loading the resource stream from the cartridge. Later calls only count another user.

### XStdio_ShutdownStreams

```c
void XStdio_ShutdownStreams(void);
```

Releases one open count and frees and clears the resource stream.

Behavior:

- Drops one user of stream input and output and frees the resource stream once the last user is gone.

### XStdio_OpenStream

```c
s32 XStdio_OpenStream(const void *name, const void *mode);
```

Opens a stream through the open callback.

Behavior:

- Opens a named stream through the installed open callback and returns its handle.

Parameters:

- `name`: stream name.
- `mode`: open mode.

Returns: the stream handle.

### XStdio_CloseStream

```c
void XStdio_CloseStream(s32 handle);
```

Closes a stream through the close callback.

Behavior:

- Closes an open stream through the installed close callback.

Parameters:

- `handle`: stream handle.

### XStdio_ReadStream

```c
s32 XStdio_ReadStream(void *destination, s32 elementSize, s32 count, s32 handle);
```

Reads count elements of a given size through the read callback.

Behavior:

- Reads elements from an open stream into a buffer through the installed read callback.

Parameters:

- `destination`: buffer that receives the data.
- `elementSize`: size of one element.
- `count`: number of elements.
- `handle`: stream handle.

Returns: the number of elements read, or 0 when nothing is requested.

### XStdio_WriteStreamNoop

```c
s32 XStdio_WriteStreamNoop(const unsigned char *data, s32 size, s32 count, void *stream);
```

Write placeholder that writes nothing.

Behavior:

- Accepts data for a stream and discards it, because writing is not supported.

Parameters:

- `data`: unused data.
- `size`: unused element size.
- `count`: unused element count.
- `stream`: unused stream.

Returns: always zero.

### XStdio_ReadUnavailable

```c
int XStdio_ReadUnavailable(void);
```

Read placeholder that reports nothing.

Behavior:

- Stands in for a read that is not supported and returns nothing.

Returns: always zero.

### XStdio_SeekStream

```c
s32 XStdio_SeekStream(s32 handle, s32 offset, s32 origin);
```

Seeks a stream through the seek callback.

Behavior:

- Moves the position of an open stream through the installed seek callback.

Parameters:

- `handle`: stream handle.
- `offset`: seek offset.
- `origin`: seek origin.

Returns: the callback's status.

### XStdio_QueryStreamPosition

```c
void XStdio_QueryStreamPosition(void);
```

Queries the stream position through the tell callback.

Behavior:

- Asks the stream where its position is through the installed tell callback.

### XStdio_QueryStreamEnd

```c
void XStdio_QueryStreamEnd(void);
```

Queries the stream end through the end callback.

Behavior:

- Asks the stream whether it has reached its end through the installed end callback.

### XStdio_ReadCharacter

```c
s32 XStdio_ReadCharacter(s32 stream);
```

Reads one byte from a stream.

Behavior:

- Takes one byte from a stream and returns it.

Parameters:

- `stream`: stream handle.

Returns: the byte, or -1 when nothing was read.

### XStdio_WriteUnavailable

```c
int XStdio_WriteUnavailable(void);
```

Write placeholder that reports nothing.

Behavior:

- Stands in for a write that is not supported and returns nothing.

Returns: always zero.

### XStdio_FormatScratchArgumentList

```c
s32 *XStdio_FormatScratchArgumentList(s32 fmt0, s32 argumentList);
```

Formats an argument list into the shared scratch buffer and records its length.

Behavior:

- Formats text from a prepared argument list into the shared scratch buffer and returns that buffer.

Parameters:

- `fmt0`: format string.
- `argumentList`: argument list address.

Returns: the scratch buffer.

### XStdio_SetStreamCallbacks

```c
void XStdio_SetStreamCallbacks(ResourceOpenCallback openCallback, s32 closeCallback, ResourceReadCallback readCallback, s32 writeCallback, ResourceSeekCallback seekCallback, FuncPtr tellCallback, FuncPtr endCallback);
```

Installs the open, close, read, write, seek, tell and end callbacks.

Behavior:

- Chooses the functions that stream open, close, read, write, seek, tell and end calls are routed to.

Parameters:

- `openCallback`: open callback.
- `closeCallback`: close callback.
- `readCallback`: read callback.
- `writeCallback`: write callback.
- `seekCallback`: seek callback.
- `tellCallback`: tell callback.
- `endCallback`: end callback.

### XStdio_LoadMemoryStream

```c
void XStdio_LoadMemoryStream(void);
```

Loads the resource stream from the cartridge into memory when it is not ready, by version size.

Behavior:

- Makes the resource stream readable from memory, reading it from the cartridge when it is not loaded yet.

### XStdio_FreeMemoryStream

```c
void XStdio_FreeMemoryStream(void);
```

Frees the resource stream data and clears its opened and ready flags.

Behavior:

- Discards the in memory resource stream so it must be loaded again before use.

### XStdio_OpenMemoryStream

```c
s32 XStdio_OpenMemoryStream(const void *name, const void *mode);
```

Resets the memory stream cursor and marks it opened.

Behavior:

- Starts reading the memory stream from its beginning.

Parameters:

- `name`: unused stream name.
- `mode`: open mode string.

Returns: always 1, the only valid handle.

### XStdio_CloseMemoryStream

```c
void XStdio_CloseMemoryStream(void);
```

Clears the global word that marks the memory stream as in use.

Behavior:

- Ends a read of the memory stream so a later open starts afresh.

### XStdio_ReadMemoryStream

```c
s32 XStdio_ReadMemoryStream(s32 handle, void *destination, s32 bytes);
```

Copies bytes from the memory stream at its cursor and advances the cursor.

Behavior:

- Copies the next bytes of the memory stream to the destination and moves the read position past them.

Parameters:

- `handle`: unused stream handle.
- `destination`: buffer that receives the data.
- `bytes`: number of bytes to copy.

Returns: always 1.

### XStdio_WriteMemoryStreamNoop

```c
int XStdio_WriteMemoryStreamNoop(void);
```

Write placeholder for the memory stream.

Behavior:

- Accepts a write to the memory stream and discards it, because that stream is read only.

Returns: always zero.

### XStdio_SeekMemoryStream

```c
s32 XStdio_SeekMemoryStream(s32 handle, s32 offset, s32 origin);
```

Moves the memory stream cursor by an offset, from the start when the origin is 0.

Behavior:

- Moves the read position of the memory stream, counting from the start for origin zero.

Parameters:

- `handle`: unused stream handle.
- `offset`: seek offset.
- `origin`: seek origin, 0 resets the cursor first.

Returns: always zero.

### XStdio_TellMemoryStream

```c
unsigned int XStdio_TellMemoryStream(void);
```

Returns the memory stream cursor.

Behavior:

- Reports how far into the memory stream the read position is.

Returns: the cursor.

### XStdio_IsMemoryStreamAtEnd

```c
int XStdio_IsMemoryStreamAtEnd(void);
```

Tells whether the memory stream cursor has reached its size.

Behavior:

- Answers whether the read position has reached the end of the memory stream.

Returns: nonzero at the end.

### XStdio_SetTextOutputCallbacks

```c
void XStdio_SetTextOutputCallbacks(int first, int second);
```

Stores the scratch text output callback and the argument write callback.

Behavior:

- Chooses where printed text goes, by installing the plain text callback and the argument write callback.

Parameters:

- `first`: scratch text callback.
- `second`: argument write callback.

---

## Related

- Uses: [resident_event_handler](../../../Include/Common/resident_event_handler.md), [texture](../../../Include/Common/texture.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [engine_data_source](../../../Include/System/engine_data_source.md), [stdarg](../../../Include/stdarg.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
