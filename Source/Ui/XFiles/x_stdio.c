#include "Engine/Cache/cache_requestresource.h"
#include "stdarg.h"
#include "Common/texture.h"
#include "types.h"
#include "Common/resident_event_handler.h"
#include "Menu/Gfx/printf.h"
#include "Ui/XFiles/x_stdio.h"
#include "Scene/cache_allocateresourceat.h"
#include "Resmgr/resmgr_string_memory.h"
#include "System/engine_data_source.h"

/* PrintStream inserts the same carriage return before each newline. The bytes
 * around the two byte string come from other records in each image. */
EngineStdioCarriageReturn g_stdioLineEnding = {
#if defined(VERSION_DE)
    { 0x8E, 0x23, 0, 0x20, 0, 0x43, 0x10, 0x23 },
#elif defined(VERSION_EU)
    { 0, 0, 0, 0, 0x8F, 0xA2, 0, 0 },
#elif defined(VERSION_EU_X)
    " - FIREB",
#elif defined(VERSION_US)
    "\0\010Functi",
#elif defined(VERSION_US_REV1)
    "    ACCL",
#endif
    "\r",
#if defined(VERSION_DE)
    { 0xBC, 0x20, 0x4C, 0xBE, 0xBC, 0x20, 0xCC, 0xBE, 0xBC, 0x20, 0x4C, 0xBE, 0xBC, 0x20 }
#elif defined(VERSION_EU)
    { 0, 4, 0, 3, 0x88, 0x23, 0, 2, 0x10, 0x23, 0, 0x11, 0x20, 0x2B }
#elif defined(VERSION_EU_X)
    "N / DINOSOIDS"
#elif defined(VERSION_US)
    { 'T', 0, 0, 8, 0, 0, 0, 'f', 0, 0, 0, 8, 0, 0 }
#elif defined(VERSION_US_REV1)
    "M STUDIOS AUST"
#endif
};

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1) || defined(VERSION_US)

/**
 * Formats a variable argument list into the shared scratch buffer and records its length.
 * @param fmt0 format string.
 * @return the scratch buffer.
 * @behavior Formats text from a format string and arguments into the shared scratch buffer and returns that buffer.
 */
u8 *XStdio_FormatScratchBuffer(u8 *fmt0, ...) {
    va_list args;
    va_start(args, fmt0);
    g_stdioFormattedLength = Gfx_FormatArgumentList(g_stdioFormatBuffer, fmt0, args);
    va_end(args);
    return g_stdioFormatBuffer;
}
#endif

#if defined(VERSION_DE) || defined(VERSION_EU)

/**
 * Formats a variable argument list into the shared scratch buffer and records its length.
 * @param format format string.
 * @return the scratch buffer.
 * @behavior Formats text into the shared scratch buffer for the German build and returns that buffer.
 */
int *XStdio_FormatGermanScratchBuffer(int format, ...) {
    va_list args;
    va_start(args, format);
    g_stdioFormattedLength = Gfx_FormatArgumentList(g_stdioFormatBuffer, format, (int)args);
    va_end(args);
    return g_stdioFormatBuffer;
}
#endif

/**
 * Formats a variable argument list into the scratch buffer and passes it to the text output callback.
 * @param fmt0 format string.
 * @return the formatted length.
 * @behavior Formats text and hands it to the installed text output callback, such as the on screen log.
 */
s32 XStdio_PrintText(s32 fmt0, ...) {
    char *args;

    args = __builtin_next_arg(fmt0);
    g_stdioFormattedLength = Gfx_FormatArgumentList(g_stdioFormatBuffer, fmt0, (s32) args);
    if (g_stdioScratchCallback != 0) {
        ((s32 (*)(u8 *)) g_stdioScratchCallback)(g_stdioFormatBuffer);
    }
    return g_stdioFormattedLength;
}

/**
 * Formats a variable argument list into the scratch buffer and passes it to the argument write callback with the stream and context.
 * @param stream stream passed to the callback.
 * @param writeContext context passed to the callback.
 * @param fmt0 format string.
 * @return the formatted length.
 * @behavior Formats text and hands it, with a stream and write context, to the installed argument write callback.
 */
s32 XStdio_PrintTextWithArguments(s32 stream, s32 writeContext, s32 fmt0, ...) {
    char *args;

    args = __builtin_next_arg(fmt0);
    g_stdioFormattedLength = Gfx_FormatArgumentList(g_stdioFormatBuffer, fmt0, (s32) args);
    ((s32 (*)(u8 *, s32, s32)) g_stdioArgumentWriteCallback)(g_stdioFormatBuffer, stream, writeContext);
    return g_stdioFormattedLength;
}

/**
 * Gives the address of the stream open counter.
 * @return the counter address.
 */
inline static s32 *guard_address(void) {
    return &g_stdioResourceOpenCount;
}

/**
 * Increments a counter and gives its previous value.
 * @param counter counter to increment.
 * @return the value before the increment.
 */
inline static s32 increment_guard(s32 *counter) {
    s32 current = *counter;
    s32 previous = current;
    current++;
    *counter = current;
    return previous;
}

/**
 * Reads a word of the resource stream state.
 * @param word word to read.
 * @return the value.
 */
static inline s32 read_resource_word(s32 *word) {
    return *word;
}

/**
 * Writes a word of the resource stream state.
 * @param word word to write.
 * @param value value to store.
 */
static inline void write_resource_word(s32 *word, s32 value) {
    *word = value;
}

/**
 * Stores a buffer pointer in the resource stream state.
 * @param buffer location that receives the pointer.
 * @param allocation buffer to store.
 */
static inline void write_resource_buffer(u8 **buffer, void *allocation) {
    *buffer = allocation;
}

/**
 * Clears the data pointer, opened flag and ready flag of the resource stream.
 */
static inline void clear_resource_state(void) {
    g_stdioResourceStream.data = 0;
    g_stdioResourceStream.opened = 0;
    g_stdioResourceStream.ready = 0;
}


/**
 * Formats a variable argument list into a caller buffer and records the length.
 * @param goal buffer that receives the text.
 * @param fmt0 format string.
 * @return the formatted length.
 * @behavior Formats text into a buffer the caller supplies and reports how long it came out.
 */
s32 XStdio_FormatBuffer(void *goal, s32 fmt0, ...) {
    s32 result;
    char *args;

    args = __builtin_next_arg(fmt0);
    result = Gfx_FormatArgumentList(goal, fmt0, (s32)args);
    g_stdioFormattedLength = result;
    return result;
}

/**
 * Formats a variable argument list and writes it to a stream, inserting a carriage return before each newline.
 * @param stream stream to write to.
 * @param format format string.
 * @return the number of characters written.
 * @behavior Formats text and writes it to a stream, turning each line feed into a carriage return and line feed.
 */
s32 XStdio_PrintStream(void *stream, const char *format, ...) {
    unsigned char *run;
    unsigned char *p;
    s32 length;
    s32 total;

    Gfx_FormatArgumentList(g_stdioFormatBuffer, format, __builtin_next_arg(format));
    run = g_stdioFormatBuffer;
    p = run;
    length = 0;
    total = 0;
    for (; *p != 0; p++, length++) {
        if (*p == '\n') {
            if (length > 0) {
                XStdio_WriteStreamNoop(run, 1, length, stream);
                total += length;
                length = 0;
                run = p;
            }
            XStdio_WriteStreamNoop(g_stdioLineEnding.carriageReturn, 1, 1, stream);
            total++;
        }
    }
    if (length > 0) {
        XStdio_WriteStreamNoop(run, 1, length, stream);
        total += length;
    }
    return total;
}

/**
 * On the first call, loads the resource stream from the cartridge and installs the memory stream callbacks.
 * @behavior Prepares stream input and output once, loading the resource stream from the cartridge. Later calls only count another user.
 */
void XStdio_InitializeStreams(void) {
    void *resourceBuffer;
    s32 one;

    if (increment_guard(guard_address()) != 0) {
        return;
    }
    g_stdioResourceReadyCookie = 0x12345678;
    one = 1;
    if (read_resource_word(&g_stdioResourceStream.ready) != one) {
#if defined(VERSION_DE)
        g_stdioResourceStream.size = 572161;
#elif defined(VERSION_EU_X)
        g_stdioResourceStream.size = 590725;
#else
        g_stdioResourceStream.size = 569925;
#endif
        resourceBuffer = Cache_AllocateMemory(read_resource_word(&g_stdioResourceStream.size));
        write_resource_buffer(&g_stdioResourceStream.data, resourceBuffer);
        Cartridge_ReadChunksAndWait(&g_cartridgeReadWorker, 0x200000, read_resource_word(&g_stdioResourceStream.size), resourceBuffer);
        write_resource_word(&g_stdioResourceStream.opened,0);
        g_stdioResourceStream.ready = one;
    }
    XStdio_SetStreamCallbacks((ResourceOpenCallback)&g_stdioResourceOpenRomEntry, (intptr_t) &g_stdioResourceCloseRomEntry, (ResourceReadCallback)&g_stdioResourceReadRomEntry, (intptr_t) &g_stdioResourceWriteRomEntry, (ResourceSeekCallback)&g_stdioResourceSeekRomEntry, (intptr_t) &g_stdioResourceTellRomEntry, (intptr_t) &g_stdioResourceEndRomEntry);
}

/**
 * Releases one open count and frees and clears the resource stream.
 * @behavior Drops one user of stream input and output and frees the resource stream once the last user is gone.
 */
void XStdio_ShutdownStreams(void) {
    g_stdioResourceOpenCount--;
    if (g_stdioResourceStream.data != 0) {
        Cache_FreeMemory(g_stdioResourceStream.data);
    }
    clear_resource_state();
}

/**
 * Opens a stream through the open callback.
 * @param name stream name.
 * @param mode open mode.
 * @return the stream handle.
 * @behavior Opens a named stream through the installed open callback and returns its handle.
 */
s32 XStdio_OpenStream(const void *name, const void *mode) {
    return g_stdioOpenCallback(name, mode);
}

/**
 * Closes a stream through the close callback.
 * @param handle stream handle.
 * @behavior Closes an open stream through the installed close callback.
 */
void XStdio_CloseStream(s32 handle) {
    g_stdioCloseCallback(handle);
}

/**
 * Reads count elements of a given size through the read callback.
 * @param destination buffer that receives the data.
 * @param elementSize size of one element.
 * @param count number of elements.
 * @param handle stream handle.
 * @return the number of elements read, or 0 when nothing is requested.
 * @behavior Reads elements from an open stream into a buffer through the installed read callback.
 */
s32 XStdio_ReadStream(void *destination, s32 elementSize, s32 count, s32 handle) {
    s32 totalBytes;
    s32 result;

    totalBytes = elementSize * count;
    if (totalBytes == 0) {
        return 0;
    }
    result = g_stdioReadCallback(handle, destination, totalBytes);
    return result / elementSize;
}

/* Allocates the resource once and marks its five-word state ready. */

/**
 * Write placeholder that writes nothing.
 * @param data unused data.
 * @param size unused element size.
 * @param count unused element count.
 * @param stream unused stream.
 * @return always zero.
 * @behavior Accepts data for a stream and discards it, because writing is not supported.
 */
s32 XStdio_WriteStreamNoop(const unsigned char *data, s32 size, s32 count, void *stream) {
    return 0;
}

/**
 * Read placeholder that reports nothing.
 * @return always zero.
 * @behavior Stands in for a read that is not supported and returns nothing.
 */
int XStdio_ReadUnavailable(void) {
    return 0;
}

/**
 * Seeks a stream through the seek callback.
 * @param handle stream handle.
 * @param offset seek offset.
 * @param origin seek origin.
 * @return the callback's status.
 * @behavior Moves the position of an open stream through the installed seek callback.
 */
s32 XStdio_SeekStream(s32 handle, s32 offset, s32 origin) {
    return g_stdioSeekCallback(handle, offset, origin);
}

/**
 * Queries the stream position through the tell callback.
 * @behavior Asks the stream where its position is through the installed tell callback.
 */
void XStdio_QueryStreamPosition(void) {
    g_stdioTellCallback();
}

/**
 * Queries the stream end through the end callback.
 * @behavior Asks the stream whether it has reached its end through the installed end callback.
 */
void XStdio_QueryStreamEnd(void) {
    g_stdioEndCallback();
}

/**
 * Reads one byte from a stream.
 * @param stream stream handle.
 * @return the byte, or -1 when nothing was read.
 * @behavior Takes one byte from a stream and returns it.
 */
s32 XStdio_ReadCharacter(s32 stream) {
    u8 readByte;
    s32 result;

    if (g_stdioReadCallback(stream, &readByte, 1) != 0) {
        result = readByte;
    } else {
        result = -1;
    }
    return result;
}

/**
 * Write placeholder that reports nothing.
 * @return always zero.
 * @behavior Stands in for a write that is not supported and returns nothing.
 */
int XStdio_WriteUnavailable(void) {
    return 0;
}

/**
 * Formats an argument list into the shared scratch buffer and records its length.
 * @param fmt0 format string.
 * @param argumentList argument list address.
 * @return the scratch buffer.
 * @behavior Formats text from a prepared argument list into the shared scratch buffer and returns that buffer.
 */
s32 *XStdio_FormatScratchArgumentList(s32 fmt0, s32 argumentList) {
    g_stdioFormattedLength = Gfx_FormatArgumentList(g_stdioFormatBuffer, fmt0, argumentList);
    return g_stdioFormatBuffer;
}

/**
 * Installs the open, close, read, write, seek, tell and end callbacks.
 * @param openCallback open callback.
 * @param closeCallback close callback.
 * @param readCallback read callback.
 * @param writeCallback write callback.
 * @param seekCallback seek callback.
 * @param tellCallback tell callback.
 * @param endCallback end callback.
 * @behavior Chooses the functions that stream open, close, read, write, seek, tell and end calls are routed to.
 */
void XStdio_SetStreamCallbacks(ResourceOpenCallback openCallback, s32 closeCallback, ResourceReadCallback readCallback, s32 writeCallback, ResourceSeekCallback seekCallback, FuncPtr tellCallback, FuncPtr endCallback) {
    g_stdioOpenCallback = openCallback;
    g_stdioCloseCallback = (ResourceCloseCallback)closeCallback;
    g_stdioReadCallback = readCallback;
    g_stdioWriteCallback = writeCallback;
    g_stdioSeekCallback = seekCallback;
    g_stdioTellCallback = tellCallback;
    g_stdioEndCallback = endCallback;
}

/**
 * Loads the resource stream from the cartridge into memory when it is not ready, by version size.
 * @behavior Makes the resource stream readable from memory, reading it from the cartridge when it is not loaded yet.
 */
void XStdio_LoadMemoryStream(void) {
    void *buffer;
    MemoryStreamBuffer *stream;
    if (g_stdioResourceStream.ready != 1) {
#if defined(VERSION_DE)
        g_stdioResourceStream.size = 572161;
        buffer = Cache_AllocateMemory(572161);
#elif defined(VERSION_EU) || defined(VERSION_US) || defined(VERSION_US_REV1)
        g_stdioResourceStream.size = 569925;
        buffer = Cache_AllocateMemory(569925);
#elif defined(VERSION_EU_X)
        g_stdioResourceStream.size = 590725;
        buffer = Cache_AllocateMemory(590725);
#endif
        g_stdioResourceStream.data = buffer;
        Cartridge_ReadChunksAndWait(&g_cartridgeReadWorker, 0x200000, g_stdioResourceStream.size, buffer);
        stream = &g_stdioResourceStream;
        stream->opened = 0;
        g_stdioResourceStream.ready = 1;
    }
}

/**
 * Frees the resource stream data and clears its opened and ready flags.
 * @behavior Discards the in memory resource stream so it must be loaded again before use.
 */
void XStdio_FreeMemoryStream(void) {
    if (g_stdioResourceStream.data != 0) {
        Cache_FreeMemory(g_stdioResourceStream.data);
    }
    g_stdioResourceStream.data = 0;
    g_stdioResourceStream.opened = 0;
    g_stdioResourceStream.ready = 0;
}

/**
 * Resets the memory stream cursor and marks it opened.
 * @param name unused stream name.
 * @param mode open mode string.
 * @return always 1, the only valid handle.
 * @behavior Starts reading the memory stream from its beginning.
 */
s32 XStdio_OpenMemoryStream(const void *name, const void *mode) {
    const u8 *modeCursor = mode;
    while (*modeCursor != 0) {
        modeCursor++;
    }
    modeCursor++;
    g_stdioResourceStream.cursor = 0;
    g_stdioResourceStream.opened = 1;
    return 1;
}

/**
 * Clears the global word that marks the memory stream as in use.
 * @behavior Ends a read of the memory stream so a later open starts afresh.
 */
void XStdio_CloseMemoryStream(void) {
    g_stdioResourceStream.opened = 0;
}

/**
 * Copies bytes from the memory stream at its cursor and advances the cursor.
 * @param handle unused stream handle.
 * @param destination buffer that receives the data.
 * @param bytes number of bytes to copy.
 * @return always 1.
 * @behavior Copies the next bytes of the memory stream to the destination and moves the read position past them.
 */
s32 XStdio_ReadMemoryStream(s32 handle, void *destination, s32 bytes) {
    MemoryStreamBuffer *stream = &g_stdioResourceStream;
    XPlus_CopyBytes(destination, stream->data + stream->cursor, bytes);
    stream->cursor = stream->cursor + bytes;
    return 1;
}

/**
 * Write placeholder for the memory stream.
 * @return always zero.
 * @behavior Accepts a write to the memory stream and discards it, because that stream is read only.
 */
int XStdio_WriteMemoryStreamNoop(void) {
    return 0;
}

/**
 * Moves the memory stream cursor by an offset, from the start when the origin is 0.
 * @param handle unused stream handle.
 * @param offset seek offset.
 * @param origin seek origin, 0 resets the cursor first.
 * @return always zero.
 * @behavior Moves the read position of the memory stream, counting from the start for origin zero.
 */
s32 XStdio_SeekMemoryStream(s32 handle, s32 offset, s32 origin) {

    if (origin == 0) {
        g_stdioResourceStream.cursor = 0;
    }
    g_stdioResourceStream.cursor = g_stdioResourceStream.cursor + offset;
    return 0;
}

/**
 * Returns the memory stream cursor.
 * @return the cursor.
 * @behavior Reports how far into the memory stream the read position is.
 */
unsigned int XStdio_TellMemoryStream(void) {
    return g_stdioResourceStream.cursor;
}

/**
 * Tells whether the memory stream cursor has reached its size.
 * @return nonzero at the end.
 * @behavior Answers whether the read position has reached the end of the memory stream.
 */
int XStdio_IsMemoryStreamAtEnd(void) {
    return g_stdioResourceStream.cursor == g_stdioResourceStream.size;
}

/**
 * Stores the scratch text output callback and the argument write callback.
 * @param first scratch text callback.
 * @param second argument write callback.
 * @behavior Chooses where printed text goes, by installing the plain text callback and the argument write callback.
 */
void XStdio_SetTextOutputCallbacks(int first, int second) {
    g_stdioScratchCallback = first;
    g_stdioArgumentWriteCallback = second;
}
