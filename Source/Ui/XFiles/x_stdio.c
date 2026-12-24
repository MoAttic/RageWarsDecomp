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
 * Formats printf-style arguments into the shared scratch buffer.
 * @behavior Overwrites g_stdioFormatBuffer through Gfx_FormatArgumentList and stores the length in g_stdioFormattedLength.
 * @param fmt0 format string.
 * @return g_stdioFormatBuffer, valid until the next formatting call.
 * @hazard The buffer is 512 bytes and the output length is not checked.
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
 * Formats printf-style arguments into the shared scratch buffer (DE and EU builds).
 * @behavior Overwrites g_stdioFormatBuffer through Gfx_FormatArgumentList and stores the length in g_stdioFormattedLength.
 * @param format address of the format string.
 * @return g_stdioFormatBuffer, valid until the next formatting call.
 * @hazard The buffer is 512 bytes and the output length is not checked.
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
 * Formats text and passes it to the installed scratch text callback.
 * @behavior Overwrites g_stdioFormatBuffer and g_stdioFormattedLength, then calls g_stdioScratchCallback with the buffer when one is installed.
 * @param fmt0 address of the format string.
 * @return the formatted length without the terminator.
 * @hazard The buffer is 512 bytes and the output length is not checked.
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
 * Formats text and passes it with two caller values to the argument write callback.
 * @behavior Overwrites g_stdioFormatBuffer and g_stdioFormattedLength, then calls g_stdioArgumentWriteCallback with the buffer, stream and writeContext.
 * @param stream second argument of the callback.
 * @param writeContext third argument of the callback.
 * @param fmt0 address of the format string.
 * @return the formatted length without the terminator.
 * @hazard The callback is not checked for null; it MUST be installed first. Output past 512 bytes overruns the buffer.
 */
s32 XStdio_PrintTextWithArguments(s32 stream, s32 writeContext, s32 fmt0, ...) {
    char *args;

    args = __builtin_next_arg(fmt0);
    g_stdioFormattedLength = Gfx_FormatArgumentList(g_stdioFormatBuffer, fmt0, (s32) args);
    ((s32 (*)(u8 *, s32, s32)) g_stdioArgumentWriteCallback)(g_stdioFormatBuffer, stream, writeContext);
    return g_stdioFormattedLength;
}

/**
 * Locates the stream initialization counter.
 * @behavior No side effects.
 * @return the address of g_stdioResourceOpenCount.
 */
inline static s32 *guard_address(void) {
    return &g_stdioResourceOpenCount;
}

/**
 * Post-increments a counter.
 * @behavior Adds 1 to the counter in place.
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
 * Loads one word of the resource stream state.
 * @behavior No side effects.
 * @param word address to read.
 * @return the word.
 */
static inline s32 read_resource_word(s32 *word) {
    return *word;
}

/**
 * Stores one word of the resource stream state.
 * @behavior Writes value to the address.
 * @param word address to write.
 * @param value value to store.
 */
static inline void write_resource_word(s32 *word, s32 value) {
    *word = value;
}

/**
 * Stores the data pointer of the resource stream.
 * @behavior Writes allocation through buffer.
 * @param buffer location of the data pointer.
 * @param allocation pointer to store.
 */
static inline void write_resource_buffer(u8 **buffer, void *allocation) {
    *buffer = allocation;
}

/**
 * Marks the resource stream as unloaded.
 * @behavior Zeroes the data pointer, opened flag and ready flag of g_stdioResourceStream; frees nothing.
 */
static inline void clear_resource_state(void) {
    g_stdioResourceStream.data = 0;
    g_stdioResourceStream.opened = 0;
    g_stdioResourceStream.ready = 0;
}


/**
 * Formats printf-style arguments into a caller buffer, like sprintf.
 * @behavior Writes the terminated text to goal and stores its length in g_stdioFormattedLength.
 * @param goal destination large enough for the result; no bounds check.
 * @param fmt0 address of the format string.
 * @return the formatted length without the terminator.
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
 * Formats text and sends it to a stream with a carriage return inserted before each newline.
 * @behavior Overwrites g_stdioFormatBuffer and hands each run and carriage return to XStdio_WriteStreamNoop, which discards them. g_stdioFormattedLength is not updated.
 * @param stream stream handed to the write routine.
 * @param format format string.
 * @return the formatted length plus one for each newline.
 * @hazard The buffer is 512 bytes and the output length is not checked.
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
 * Loads the resource stream from the cartridge and installs the memory stream callbacks on the first call.
 * @behavior Increments g_stdioResourceOpenCount and returns if it was already nonzero. Otherwise sets the ready cookie, loads the data if not ready (allocates a version-specific size, reads it from cartridge address 0x200000 and waits) and installs the seven memory stream functions as callbacks.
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
 * Releases one initialization count and unloads the resource stream.
 * @behavior Decrements g_stdioResourceOpenCount, frees the stream data if present and clears its data pointer, opened and ready flags. The callbacks stay installed.
 * @bug The data is freed on every call, even while the count shows other users, and a later XStdio_InitializeStreams does not reload it until the count is 0.
 */
void XStdio_ShutdownStreams(void) {
    g_stdioResourceOpenCount--;
    if (g_stdioResourceStream.data != 0) {
        Cache_FreeMemory(g_stdioResourceStream.data);
    }
    clear_resource_state();
}

/**
 * Opens a stream through the installed open callback.
 * @behavior Calls g_stdioOpenCallback; with the memory stream installed this rewinds it.
 * @param name stream name.
 * @param mode open mode string.
 * @return the handle the callback returns.
 * @hazard The callback is not checked for null.
 */
s32 XStdio_OpenStream(const void *name, const void *mode) {
    return g_stdioOpenCallback(name, mode);
}

/**
 * Closes a stream through the installed close callback.
 * @behavior Calls g_stdioCloseCallback.
 * @param handle stream handle.
 * @hazard The callback is not checked for null.
 */
void XStdio_CloseStream(s32 handle) {
    g_stdioCloseCallback(handle);
}

/**
 * Reads elements from a stream through the installed read callback, like fread.
 * @behavior Calls g_stdioReadCallback for elementSize * count bytes unless that product is 0.
 * @param destination buffer of at least elementSize * count bytes.
 * @param elementSize size of one element in bytes.
 * @param count number of elements.
 * @param handle stream handle.
 * @return the callback result divided by elementSize, or 0 when nothing is requested.
 * @note XStdio_ReadMemoryStream returns 1 rather than a byte count, so with it the result is 1 only when elementSize is 1 and otherwise 0.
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

/**
 * Discards data written to a stream.
 * @behavior Does nothing.
 * @param data not read.
 * @param size not read.
 * @param count not read.
 * @param stream not read.
 * @return always 0.
 */
s32 XStdio_WriteStreamNoop(const unsigned char *data, s32 size, s32 count, void *stream) {
    return 0;
}

/**
 * Stands in for an unsupported read.
 * @behavior Does nothing.
 * @return always 0.
 */
int XStdio_ReadUnavailable(void) {
    return 0;
}

/**
 * Moves a stream position through the installed seek callback.
 * @behavior Calls g_stdioSeekCallback.
 * @param handle stream handle.
 * @param offset byte offset.
 * @param origin origin code of the callback; 0 is the start for the memory stream.
 * @return the callback's status.
 */
s32 XStdio_SeekStream(s32 handle, s32 offset, s32 origin) {
    return g_stdioSeekCallback(handle, offset, origin);
}

/**
 * Invokes the installed tell callback.
 * @behavior Calls g_stdioTellCallback with no arguments and drops its result.
 * @hazard The callback is not checked for null.
 */
void XStdio_QueryStreamPosition(void) {
    g_stdioTellCallback();
}

/**
 * Invokes the installed end-of-stream callback.
 * @behavior Calls g_stdioEndCallback with no arguments and drops its result.
 * @hazard The callback is not checked for null.
 */
void XStdio_QueryStreamEnd(void) {
    g_stdioEndCallback();
}

/**
 * Reads one byte from a stream, like fgetc.
 * @behavior Calls g_stdioReadCallback for 1 byte.
 * @param stream stream handle.
 * @return the byte, 0 to 255, or -1 when the callback returns 0.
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
 * Stands in for an unsupported write.
 * @behavior Does nothing.
 * @return always 0.
 */
int XStdio_WriteUnavailable(void) {
    return 0;
}

/**
 * Formats a prepared argument list into the shared scratch buffer, like vsprintf.
 * @behavior Overwrites g_stdioFormatBuffer and g_stdioFormattedLength.
 * @param fmt0 address of the format string.
 * @param argumentList address of the variable arguments.
 * @return g_stdioFormatBuffer.
 * @hazard The buffer is 512 bytes and the output length is not checked.
 */
s32 *XStdio_FormatScratchArgumentList(s32 fmt0, s32 argumentList) {
    g_stdioFormattedLength = Gfx_FormatArgumentList(g_stdioFormatBuffer, fmt0, argumentList);
    return g_stdioFormatBuffer;
}

/**
 * Installs the functions that implement stream access.
 * @behavior Overwrites the seven stream callback globals.
 * @param openCallback open function.
 * @param closeCallback address of the close function.
 * @param readCallback read function.
 * @param writeCallback address of the write function.
 * @param seekCallback seek function.
 * @param tellCallback tell function.
 * @param endCallback end-of-stream function.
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
 * Loads the resource stream from the cartridge when it is not already ready.
 * @behavior Allocates a version-specific number of bytes, reads them from cartridge address 0x200000, waits, clears the opened flag and sets ready. Does not change the open count or the callbacks.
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
 * Unloads the resource stream.
 * @behavior Frees the data if present and clears the data pointer, opened and ready flags.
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
 * Rewinds the single memory stream and marks it open.
 * @behavior Sets the cursor to 0 and the opened flag to 1. Scans mode without using the result and does not check that data is loaded.
 * @param name not read.
 * @param mode NUL-terminated mode string; its content has no effect.
 * @return always 1, the handle.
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
 * Marks the memory stream closed.
 * @behavior Clears the opened flag; the data stays loaded.
 */
void XStdio_CloseMemoryStream(void) {
    g_stdioResourceStream.opened = 0;
}

/**
 * Copies bytes from the memory stream at its cursor.
 * @behavior Copies bytes into destination and advances the cursor by that amount.
 * @param handle not read.
 * @param destination buffer of at least bytes bytes.
 * @param bytes number of bytes to copy; MUST NOT be negative.
 * @return always 1, not a byte count.
 * @hazard Neither the loaded state nor the end of the data is checked.
 */
s32 XStdio_ReadMemoryStream(s32 handle, void *destination, s32 bytes) {
    MemoryStreamBuffer *stream = &g_stdioResourceStream;
    XPlus_CopyBytes(destination, stream->data + stream->cursor, bytes);
    stream->cursor = stream->cursor + bytes;
    return 1;
}

/**
 * Discards writes to the read-only memory stream.
 * @behavior Does nothing.
 * @return always 0.
 */
int XStdio_WriteMemoryStreamNoop(void) {
    return 0;
}

/**
 * Moves the memory stream cursor.
 * @behavior Resets the cursor first when origin is 0, then adds offset. Every other origin seeks from the current position. No range check.
 * @param handle not read.
 * @param offset signed byte offset.
 * @param origin 0 for the start of the data, anything else for the current position.
 * @return always 0.
 */
s32 XStdio_SeekMemoryStream(s32 handle, s32 offset, s32 origin) {

    if (origin == 0) {
        g_stdioResourceStream.cursor = 0;
    }
    g_stdioResourceStream.cursor = g_stdioResourceStream.cursor + offset;
    return 0;
}

/**
 * Reports the memory stream position.
 * @behavior No side effects.
 * @return the cursor in bytes from the start.
 */
unsigned int XStdio_TellMemoryStream(void) {
    return g_stdioResourceStream.cursor;
}

/**
 * Tests whether the cursor sits exactly at the end of the data.
 * @behavior No side effects.
 * @return 1 when the cursor equals the size, otherwise 0, including past the end.
 */
int XStdio_IsMemoryStreamAtEnd(void) {
    return g_stdioResourceStream.cursor == g_stdioResourceStream.size;
}

/**
 * Installs the two receivers of printed text.
 * @behavior Writes g_stdioScratchCallback and g_stdioArgumentWriteCallback.
 * @param first address of the callback used by XStdio_PrintText, or 0.
 * @param second address of the callback used by XStdio_PrintTextWithArguments.
 */
void XStdio_SetTextOutputCallbacks(int first, int second) {
    g_stdioScratchCallback = first;
    g_stdioArgumentWriteCallback = second;
}
