#include "Common/matrixrecord.h"
#include "Math/math_double.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/navigation_graph.h"
#include "Common/particle_lighting.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Data/rest_source_records.h"
#include "Ui/XFiles/x_plus.h"

/**
 * Copies a block of bytes between buffers that may overlap, like memmove.
 * @behavior Copies forward when dst is below src and backward otherwise, so overlapping ranges arrive intact. When both addresses share their low two bits it moves single bytes up to a word boundary, then words, then the tail; when they differ it moves every byte singly. Does nothing when length is 0 or dst equals src.
 * @param dst destination buffer of at least length bytes.
 * @param src source buffer of at least length bytes.
 * @param length number of bytes to copy; MUST NOT be negative.
 * @return dst.
 */
char *XPlus_MoveMemory(char *dst, const char *src, s32 length) {
    char *dstCursor;
    s32 count;

    dstCursor = dst;
    if (length == 0 || dst == src) {
        return dst;
    }
    if (dst < src) {
        count = (s32)src;
        if ((count | (s32)dst) & 3) {
            if ((count ^ (s32)dst) & 3) {
                count = length;
            } else if (length < 4) {
                count = length;
            } else {
                count = 4 - (count & 3);
            }
            length -= count;
            do {
                *dstCursor++ = *src++;
            } while (--count != 0);
        }
        count = (u32)length >> 2;
        if (count != 0) {
            do {
                *(s32 *)dstCursor = *(const s32 *)src;
                src += 4;
                dstCursor += 4;
            } while (--count != 0);
        }
        count = length & 3;
        if (count != 0) {
            do {
                *dstCursor++ = *src++;
            } while (--count != 0);
        }
    } else {
        src += length;
        dstCursor = dst + length;
        count = (s32)src;
        if ((count | (s32)dstCursor) & 3) {
            if ((count ^ (s32)dstCursor) & 3) {
                count = length;
            } else if (length < 5) {
                count = length;
            } else {
                count &= 3;
            }
            length -= count;
            do {
                *--dstCursor = *--src;
            } while (--count != 0);
        }
        count = (u32)length >> 2;
        if (count != 0) {
            do {
                src -= 4;
                dstCursor -= 4;
                *(s32 *)dstCursor = *(const s32 *)src;
            } while (--count != 0);
        }
        count = length & 3;
        if (count != 0) {
            do {
                *--dstCursor = *--src;
            } while (--count != 0);
        }
    }
    return dst;
}

/**
 * Parses a decimal number with optional sign, fraction and exponent from text, like atof.
 * @behavior Skips leading spaces (not tabs), accepts '-' then '+', reads integer digits, an optional '.' fraction and an optional 'e' or 'E' exponent with its own sign. Parsing stops at the first byte that does not fit. Exponents below 30 are applied by repeated multiplication by 10, larger ones through XMath_PowerDouble.
 * @param text NUL-terminated text to parse.
 * @return the signed value; 0 with the parsed sign when no digits are present.
 * @note The number of exponent digits is not limited.
 */
f64 XPlus_ParseDecimalDouble(u8 *text) {
    f64 sign;
    f64 divisor;
    f64 value;
    f64 fraction;
    f64 exponentSign;
    f64 exponent;
    f64 scale;
    f64 threshold;

    sign = k_decimalInitialSign;
    fraction = k_decimalInitialFraction;
    divisor = sign;
    if (*text == 32) {
        do {
            text++;
        } while (*text == 32);
    }
    if (*text == 45) {
        text++;
        sign = k_decimalNegativeSign;
    }
    if (*text == 43) {
        text++;
    }

    value = k_decimalInitialInteger;
    if ((u32)(*text - 48) < 10) {
        do {
            value = value * k_decimalIntegerRadix + (f64)(*text - 48);
            text++;
        } while ((u32)(*text - 48) < 10);
    }

    if (*text == 46) {
        text++;
        fraction = k_decimalFractionZero;
        if ((u32)(*text - 48) < 10) {
            do {
                divisor *= k_decimalFractionRadix;
                fraction = fraction * k_decimalFractionRadix + (f64)(*text - 48);
                text++;
            } while ((u32)(*text - 48) < 10);
        }
    }

    if (*text == 101 || *text == 69) {
        text++;
        exponentSign = k_decimalInitialExponentSign;
        if (*text == 45) {
            text++;
            exponentSign = k_decimalNegativeExponentSign;
        }
        if (*text == 43) {
            text++;
        }
        exponent = k_decimalInitialExponent;
        if ((u32)(*text - 48) < 10) {
            do {
                exponent = exponent * k_decimalExponentRadix + (f64)(*text - 48);
                text++;
            } while ((u32)(*text - 48) < 10);
        }
        if (exponent < k_decimalDirectExponentLimit) {
            threshold = k_decimalExponentLoopLimit;
            scale = k_decimalInitialExponentScale;
            if (exponent == threshold) {
                goto compare_sign;
            } else {
                do {
                    scale *= k_decimalExponentScaleRadix;
                    exponent -= k_decimalInitialExponentScale;
                } while (exponent != threshold);
            }
            goto set_threshold;
        } else {
            scale = XMath_PowerDouble(k_decimalPowerRadix, exponent);
        }
set_threshold:
        threshold = k_decimalOverflowExponentLimit;
compare_sign:
        if (exponentSign < threshold) {
            return sign * (value + fraction / divisor) / scale;
        }
        return sign * (value + fraction / divisor) * scale;
    }
    return sign * (value + fraction / divisor);
}

/**
 * Measures a NUL-terminated byte string.
 * @behavior Scans forward to the terminator; no side effects.
 * @param text string to measure.
 * @return the number of bytes before the terminator.
 */
static inline s32 path_length(u8 *text) {
    u8 *end = text;

    while (*end++) {
    }
    return end - text - 1;
}

/**
 * Copies a string into a fixed span of bytes, like strncpy.
 * @behavior Copies up to limit bytes from src, stopping after a terminator and then filling the rest of the span with zeros. Writes nothing when limit is 0 and adds no terminator when src is not shorter than limit.
 * @param dst destination of at least limit bytes.
 * @param src source string.
 * @param limit number of bytes to write; MUST NOT be negative.
 */
static inline void copy_part(u8 *dst, u8 *src, s32 limit) {
    if (limit != 0) {
    copy:
        if ((*dst++ = *src++) != 0) {
            if (--limit != 0) {
                goto copy;
            }
        }
        if (limit != 0) {
            while (--limit != 0) {
                *dst++ = 0;
            }
        }
    }
}

/**
 * Splits a path into drive, directory, file name and extension, like _splitpath.
 * @behavior A second character ':' makes the first two characters the drive. The directory runs through the last '/' or '\\', the extension starts at the last '.' after it, and the name lies between. Each requested output is terminated; a missing part yields an empty string.
 * @param path NUL-terminated path to split.
 * @param drive receives the drive (3 bytes), or 0 to skip.
 * @param dir receives the directory with its trailing separator, cut to 255 characters, or 0 to skip.
 * @param name receives the file name, or 0 to skip; see the bug below for its size.
 * @param ext receives the extension including the '.', cut to 255 characters, or 0 to skip.
 * @bug A name without an extension is cut to 256 characters instead of 255, so name then takes 257 bytes.
 */
void XPlus_SplitPath(u8 *path, u8 *drive, u8 *dir, u8 *name, u8 *ext) {
    u8 *dot;
    u8 *slash;
    u8 *scan;
    s32 length;

    slash = 0;
    dot = 0;
    if (path_length(path) > 0 && path[1] == ':') {
        if (drive != 0) {
            copy_part(drive, path, 2);
            drive[2] = 0;
        }
        path += 2;
    } else if (drive != 0) {
        *drive = 0;
    }
    for (scan = path; *scan != 0; scan++) {
        if (*scan == '/' || *scan == '\\') {
            slash = scan + 1;
        } else if (*scan == '.') {
            dot = scan;
        }
    }
    if (slash != 0) {
        if (dir != 0) {
            length = slash - path;
            if (length >= 0x100) {
                length = 0xFF;
            }
            copy_part(dir, path, length);
            dir[length] = 0;
        }
        path = slash;
    } else if (dir != 0) {
        *dir = 0;
    }
    if (dot != 0 && dot >= path) {
        if (name != 0) {
            length = dot - path;
            if (length >= 0x100) {
                length = 0xFF;
            }
            copy_part(name, path, length);
            name[length] = 0;
        }
        if (ext != 0) {
            length = scan - dot;
            if (length >= 0x100) {
                length = 0xFF;
            }
            copy_part(ext, dot, length);
            ext[length] = 0;
        }
    } else {
        if (name != 0) {
            length = scan - path;
            if (length >= 257) {
                length = 0x100;
            }
            copy_part(name, path, length);
            name[length] = 0;
        }
        if (ext != 0) {
            *ext = 0;
        }
    }
}

/**
 * Quick-sorts a range of elements around a median pivot, leaving only short runs unordered.
 * @behavior Uses the element size, thresholds and comparator that XPlus_SortArray stored in globals. Takes the median of first, middle and last as pivot for spans of at least the median threshold, else the middle element. Swaps elements byte by byte, recurses on the smaller side and loops on the larger while it reaches the partition threshold.
 * @param base first byte of the range.
 * @param max one past the last byte; max minus base MUST be a positive multiple of the element size.
 * @invariant The sort globals MUST stay unchanged until the call returns.
 */
void XPlus_PartitionSortRange(char *base, char *max) {
    char swapByte;
    char *lowScan;
    char *highScan;
    char *swapTarget;
    s32 swapCount;
    char *pivot;
    char *nextLowScan;
    s32 spanBytes;
    s32 upperSpanBytes;

    spanBytes = max - base;
    do {
        pivot = lowScan = base + g_xplusSortElementSize * ((unsigned)(spanBytes / g_xplusSortElementSize) >> 1);
        if (spanBytes >= g_xplusSortMedianThreshold) {
            highScan = (g_xplusSortComparator((swapTarget = base), lowScan) > 0 ? swapTarget : lowScan);
            if (g_xplusSortComparator(highScan, (nextLowScan = max - g_xplusSortElementSize)) > 0) {
                highScan = (highScan == swapTarget ? lowScan : swapTarget);
                if (g_xplusSortComparator(highScan, nextLowScan) < 0) {
                    highScan = nextLowScan;
                }
            }
            if (highScan != lowScan) {
                swapCount = g_xplusSortElementSize;
                do {
                    swapByte = *lowScan;
                    *lowScan++ = *highScan;
                    *highScan++ = swapByte;
                } while (--swapCount);
            }
        }
        for (lowScan = base, highScan = max - g_xplusSortElementSize;;) {
            while (lowScan < pivot && g_xplusSortComparator(lowScan, pivot) <= 0) {
                lowScan += g_xplusSortElementSize;
            }
            while (highScan > pivot) {
                if (g_xplusSortComparator(pivot, highScan) <= 0) {
                    highScan -= g_xplusSortElementSize;
                    continue;
                }
                nextLowScan = lowScan + g_xplusSortElementSize;
                if (lowScan == pivot) {
                    pivot = swapTarget = highScan;
                } else {
                    swapTarget = highScan;
                    highScan -= g_xplusSortElementSize;
                }
                goto swap;
            }
            if (lowScan == pivot) {
                break;
            } else {
                swapTarget = pivot;
                nextLowScan = pivot = lowScan;
                highScan -= g_xplusSortElementSize;
            }
swap:
            swapCount = g_xplusSortElementSize;
            do {
                swapByte = *lowScan;
                *lowScan++ = *swapTarget;
                *swapTarget++ = swapByte;
            } while (--swapCount);
            lowScan = nextLowScan;
        }
        lowScan = (highScan = pivot) + g_xplusSortElementSize;
        if ((spanBytes = highScan - base) <= (upperSpanBytes = max - lowScan)) {
            if (spanBytes >= g_xplusSortPartitionThreshold) {
                XPlus_PartitionSortRange(base, highScan);
            }
            base = lowScan;
            spanBytes = upperSpanBytes;
        } else {
            if (upperSpanBytes >= g_xplusSortPartitionThreshold) {
                XPlus_PartitionSortRange(lowScan, max);
            }
            max = highScan;
        }
    } while (spanBytes >= g_xplusSortPartitionThreshold);
}

/**
 * Sorts an array in place with a quick-sort pass followed by an insertion sort, like qsort.
 * @behavior For 2 or more elements stores the element size, comparator and the 4-element and 6-element thresholds in globals. Arrays of 4 or more are partitioned first. The smallest leading element is swapped to the front as a sentinel, then an insertion sort finishes the order. Elements move byte by byte. The sort is not stable.
 * @param base first element.
 * @param count number of elements; nothing happens for 1 or less.
 * @param elementSize size of one element in bytes; MUST be positive.
 * @param compareElements returns positive when left sorts after right, negative or zero otherwise.
 * @hazard Not reentrant: compareElements MUST NOT sort. The insertion scan has no lower bound and relies on the sentinel, so an inconsistent comparator can run below base.
 */
void XPlus_SortArray(char *base, s32 count, s32 elementSize, s32 (*compareElements)(char *left, char *right)) {
    char swapByte;
    char *dstScan;
    char *minScan;
    char *probe;
    char *insertionLimit;
    char *sortedEnd;
    char *arrayEnd;

    if (count <= 1) {
        return;
    }
    g_xplusSortPartitionThreshold = elementSize * 4;
    g_xplusSortMedianThreshold = elementSize * 6;
    g_xplusSortElementSize = elementSize;
    g_xplusSortComparator = compareElements;
    arrayEnd = base + count * elementSize;
    if (count >= 4) {
        XPlus_PartitionSortRange(base, arrayEnd);
        insertionLimit = base + g_xplusSortPartitionThreshold;
    } else {
        insertionLimit = arrayEnd;
    }
    for (minScan = probe = base; (probe += g_xplusSortElementSize) < insertionLimit;) {
        if (g_xplusSortComparator(minScan, probe) > 0) {
            minScan = probe;
        }
    }
    if (minScan != base) {
        for (dstScan = base, insertionLimit = base + g_xplusSortElementSize; dstScan < insertionLimit;) {
            swapByte = *minScan;
            *minScan++ = *dstScan;
            *dstScan++ = swapByte;
        }
    }
    for (sortedEnd = base; (insertionLimit = sortedEnd += g_xplusSortElementSize) < arrayEnd;) {
        while (g_xplusSortComparator(insertionLimit -= g_xplusSortElementSize, sortedEnd) > 0) {
        }
        if ((insertionLimit += g_xplusSortElementSize) != sortedEnd) {
            for (probe = sortedEnd + g_xplusSortElementSize; --probe >= sortedEnd;) {
                swapByte = *probe;
                for (dstScan = minScan = probe; (minScan -= g_xplusSortElementSize) >= insertionLimit; dstScan = minScan) {
                    *dstScan = *minScan;
                }
                *dstScan = swapByte;
            }
        }
    }
}

/**
 * Sets every byte of a block to one value, like memset.
 * @behavior Writes single bytes up to a word boundary, then whole words while more than 4 bytes remain, then the last bytes singly.
 * @param destination block to fill.
 * @param fillValue value to store; only the low 8 bits are used.
 * @param byteCount number of bytes; 0 writes nothing.
 * @return destination.
 */
void *XPlus_FillMemory(void *destination, int fillValue, u32 byteCount) {
    u8 *start;
    u8 *end;
    u8 *cur;
    u8 *next;
    u32 byte;
    u32 word;

    start = destination;
    end = start + byteCount;
    byte = fillValue & 0xFF;
    word = (byte << 24) | (byte << 16) | (byte << 8) | byte;
    cur = start;

    if (cur >= end) {
        goto word_test;
    }
align_test:
    if (!((u32)cur & 3)) {
        goto word_test;
    }
    *cur = fillValue;
    cur += 1;
    if (cur < end) {
        goto align_test;
    }
    goto word_test;

word_test:
    next = cur + 4;
    while (next < end) {
        *(u32 *)cur = word;
        cur = next;
        next = cur + 4;
    }

    if (cur < end) {
        do {
            *cur++ = fillValue;
        } while (cur < end);
    }
    return start;
}

/**
 * Binary searches a sorted array for a key and reports the match index or insertion point.
 * @behavior Probes with compare(key, element). On a match steps backward over equal elements to the earliest one it examines. Writes the resulting index through index.
 * @param index receives the match index, or the insertion point when absent; may be 0.
 * @param base first element.
 * @param count number of elements.
 * @param key value passed as the first argument of compare.
 * @param stride size of one element in bytes.
 * @param compare returns negative, zero or positive as key sorts before, equal to or after the element.
 * @return 1 when a match is found, otherwise 0.
 * @bug The backward scan never compares the element at index 0, so when it and element 1 both match, index 1 is reported.
 */
s32 XPlus_SearchSortedArray(s32 *index, u8 *base, s32 count, void *key,
                     s32 stride, s32 (*compare)(void *, void *)) {
    s32 low = 0;
    s32 half = 0;
    s32 high = count - 1;
    s32 result;
    u8 *entry;
    if (index != 0) {
        *index = 0;
    }
    if (count != 0) {
        while (low <= high) {
            half = (high - low) >> 1;
            entry = base + (low + half) * stride;
            result = compare(key, entry);
            if (result < 0) {
                goto less;
            }
            if (result != 0) {
                goto more;
            }

            while ((entry -= stride) > base && compare(key, entry) == 0) {
                half--;
            }
            if (index != 0) {
                *index = low + half;
            }
            return 1;
more:
            low += half + 1;
            continue;
less:
            high -= half + 1;
        }
        if (index != 0) {
            *index = low + half;
        }
    }
    return 0;
}

/**
 * Sets the state of the pseudo random generator.
 * @behavior Writes g_xplusRandomState; equal seeds reproduce the same sequence.
 * @param seed new state.
 */
void XPlus_SeedRandomGenerator(int seed) {
    g_xplusRandomState = seed;
}

/**
 * Advances the linear congruential generator and returns 15 bits of the new state.
 * @behavior Replaces g_xplusRandomState with state * 0x343FD + 0x269EC3.
 * @return bits 16 to 30 of the new state, 0 to 32767.
 */
s32 XPlus_NextRandomInteger(void) {
    s32 nextState;

    nextState = (g_xplusRandomState * 0x343FD) + 0x269EC3;
    g_xplusRandomState = nextState;
    return (nextState >> 16) & 0x7FFF;
}

/**
 * Counts the bytes of a string, like strlen.
 * @behavior Scans to the terminating NUL; no side effects.
 * @param string NUL-terminated string.
 * @return the number of bytes before the terminator.
 */
s32 XPlus_StringLength(const char *string) {
    const u8 *cursor;
    u8 c;

    cursor = (const u8 *)&string[1];
    if (*(const u8 *)string != 0) {
        do {
            c = *cursor;
            cursor += 1;
        } while (c != 0);
    }
    return (cursor - (const u8 *)string) - 1;
}

/**
 * Copies a string including its terminator, like strcpy.
 * @behavior Writes source bytes to destination up to and including the NUL; no bounds check.
 * @param destination buffer large enough for source and its terminator.
 * @param source NUL-terminated string.
 * @return destination.
 */
u8 *XPlus_CopyString(u8 *destination, u8 *source) {
    u8 *destCursor;
    u8 c;

    c = *source;
    source++;
    *destination = c;
    destCursor = destination + 1;
    if (c != 0) {
        do {
            c = *source;
            source++;
            *destCursor = c;
            destCursor++;
        } while (c != 0);
    }
    return destination;
}

/**
 * Copies a string into a span of exactly count bytes, like strncpy.
 * @behavior Copies up to count bytes and fills the rest of the span with zeros after a terminator. The result is not terminated when source holds count or more characters.
 * @param destination buffer of at least count bytes.
 * @param source NUL-terminated string.
 * @param count number of bytes to write; MUST NOT be negative.
 * @return destination.
 */
u8 *XPlus_CopyStringBounded(u8 *destination, u8 *source, s32 count) {
    s32 remaining;
    u8 *start;
    u8 *destCursor;
    u8 *sourceCursor;
    u8 c;

    destCursor = destination;
    sourceCursor = source;
    remaining = count;
    start = destCursor;
    if (remaining != 0) {
    copyNextCharacter:
        c = *sourceCursor;
        sourceCursor += 1;
        *destCursor = c;
        destCursor += 1;
        if (c & 0xFF) {
            remaining -= 1;
            if (remaining != 0) {
                goto copyNextCharacter;
            }
        }
        if (remaining != 0) {
            remaining -= 1;
            if (remaining != 0) {
                do {
                    *destCursor = 0;
                    remaining -= 1;
                    destCursor += 1;
                } while (remaining != 0);
            }
        }
    }
    return start;
}

/**
 * Appends a string to the end of another, like strcat.
 * @behavior Writes source, with its terminator, over the terminator of destination; no bounds check.
 * @param destination terminated string with room for the result.
 * @param source NUL-terminated string to append.
 * @return destination.
 */
u8 *XPlus_AppendString(u8 *destination, u8 *source) {
    u8 *sourceCursor;
    u8 *destCursor;
    u8 c;
    sourceCursor = source;
    destCursor = destination;
    if (*destination != 0) {
        do {
            destCursor += 1;
        } while (*destCursor != 0);
    }
    do {
        c = *sourceCursor;
        sourceCursor += 1;
        *destCursor = c;
        destCursor += 1;
    } while (c & 0xFF);
    return destination;
}

/**
 * Appends at most count characters of a string to another, like strncat.
 * @behavior Writes source over the terminator of destination and always leaves the result terminated.
 * @param destination terminated string with room for count more characters and a terminator.
 * @param source string to append.
 * @param count maximum number of characters to append; MUST NOT be negative.
 * @return destination.
 */
u8 *XPlus_AppendStringBounded(u8 *destination, u8 *source, s32 count) {
    u8 *end = destination + 1;
    u8 byte;
    if (*destination != 0) {
        do { } while (*end++ != 0);
    }
    --end;
    while (count-- != 0) {
        byte = *source++;
        *end++ = byte;
        if (!(byte & 0xFF)) return destination;
    }
    *end = 0;
    return destination;
}

/**
 * Orders two strings byte by byte, like strcmp.
 * @behavior Compares unsigned bytes until they differ or both end; no side effects.
 * @param leftString first terminated string.
 * @param rightString second terminated string.
 * @return left byte minus right byte at the first difference, or 0 when equal.
 */
s32 XPlus_CompareStrings(const void *leftString, const void *rightString) {
    const u8 *a = leftString;
    const u8 *b = rightString;
    s32 difference;

    while ((difference = *a - *b) == 0) {
        if (*b == 0) {
            break;
        }
        a++;
        b++;
    }
    return difference;
}

/**
 * Orders two strings by at most count characters, like strncmp.
 * @behavior Compares unsigned bytes until they differ, a terminates or the count is reached; no side effects.
 * @param a first string.
 * @param b second string.
 * @param count maximum number of characters; MUST NOT be negative.
 * @return a byte minus b byte at the stopping position, or 0 when count is 0.
 */
s32 XPlus_CompareStringsBounded(u8 *a, u8 *b, s32 count) {
    u8 *aCursor;
    u8 *bCursor;
    u8 c;
    aCursor = a;
    bCursor = b;
    if (count == 0) {
        return 0;
    }
    count -= 1;
    while (count != 0 && (c = *aCursor) != 0 && c == *bCursor) {
        count -= 1;
        aCursor += 1;
        bCursor += 1;
    }
    return *aCursor - *bCursor;
}

/**
 * Orders two strings treating ASCII upper and lower case letters as equal.
 * @behavior Lowercases one byte of each and recurses while they match and b has not ended, so stack depth grows with the length of the common prefix.
 * @param a first terminated string.
 * @param b second terminated string.
 * @return lowercased a byte minus lowercased b byte at the stopping position, 0 when equal.
 */
s32 XPlus_CompareStringsIgnoreCase(u8 *a, u8 *b)
{
  s32 c2;
  int letterA;
  s32 c1;
  c2 = *b;
  b += 1;
  letterA = 65;
  if (c2 >= letterA)
  {
    if (c2 < 91)
    {
      c2 += 32;
    }
  }
  c1 = *a;
  a += 1;
  if (c1 >= letterA)
  {
    if (c1 < 91)
    {
      c1 += 32;
    }
  }
  if (c2 != 0)
  {
    if (c2 == c1)
    {
      return XPlus_CompareStringsIgnoreCase(a, b);
    }
  }
  return c1 - c2;
}

/**
 * Finds the last occurrence of a character in a string, like strrchr.
 * @behavior Walks to the terminator and searches backward; no side effects.
 * @param s NUL-terminated string.
 * @param c character to find, truncated to 8 bits; 0 finds the terminator.
 * @return a pointer to the occurrence, or 0 when there is none.
 */
u8 *XPlus_FindLastCharacter(u8 *s, int c) {
    u8 *start = s;
    while (*s++ != 0) {
    }
    s--;
    for (; s != start; s--) {
        if (*s == (u8)c) {
            break;
        }
    }
    if (*s == (u8)c) {
        return s;
    }
    return 0;
}

/**
 * Converts the ASCII lower case letters of a string to upper case in place.
 * @behavior Rewrites 'a' to 'z' up to the terminator; other bytes stay.
 * @param string NUL-terminated string, or 0.
 * @return string; 0 for a null argument.
 */
u8 *XPlus_UppercaseString(u8 *string) {
    u8 *cursor;
    u8 c;
    cursor = string;
    if (string == 0) {
        return 0;
    }
    if (*string != 0) {
        do {
            c = *cursor;
            if ((u32)(c - 97) < 26U) {
                *cursor = c - 32;
            }
            cursor += 1;
        } while (*cursor != 0);
    }
    return string;
}

/**
 * Converts the ASCII upper case letters of a string to lower case in place.
 * @behavior Rewrites 'A' to 'Z' up to the terminator; other bytes stay.
 * @param string NUL-terminated string, or 0.
 * @return string; 0 for a null argument.
 */
u8 *XPlus_LowercaseString(u8 *string) {
    u8 *cursor;
    u8 c;
    cursor = string;
    if (string == 0) {
        return 0;
    }
    if (*string != 0) {
        do {
            c = *cursor;
            if ((u32)(c - 65) < 26U) {
                *cursor = c + 32;
            }
            cursor += 1;
        } while (*cursor != 0);
    }
    return string;
}

/**
 * Searches text for a pattern and returns the position just past the match found.
 * @behavior Skips to the pattern's first character, matches forward and, on a mismatch, resumes at the mismatching byte; no side effects.
 * @param text NUL-terminated string to search.
 * @param pattern NUL-terminated pattern; an empty pattern matches at the end of a non-empty text.
 * @return the byte after the match, or 0 when none is found or text is empty.
 * @bug The search never backtracks after a partial match, so it misses occurrences that start inside it, such as "aab" in "aaab".
 */
u8 *XPlus_FindPatternEnd(u8 *text, u8 *pattern) {
    u8 *match;
    while (*text != 0) {
        while (*text != 0 && *text != *pattern) {
            text++;
        }
        match = pattern;
        while (*match != 0 && *text == *match) {
            match++;
            text++;
        }
        if (*match == 0) {
            return text;
        }
    }
    return 0;
}

/**
 * Converts a lower case ASCII letter to upper case, like toupper.
 * @behavior Pure computation; no side effects.
 * @param c character code.
 * @return the upper case letter for 'a' to 'z', otherwise c.
 */
int XPlus_UppercaseCharacter(int c) {
    if ((unsigned int)(c - 'a') < 26) {
        c -= 'a' - 'A';
    }
    return c;
}

/**
 * Converts an upper case ASCII letter to lower case, like tolower.
 * @behavior Pure computation; no side effects.
 * @param c character code.
 * @return the lower case letter for 'A' to 'Z', otherwise c.
 */
int XPlus_LowercaseCharacter(int c) {
    if ((unsigned int)(c - 'A') < 26) {
        c += 'a' - 'A';
    }
    return c;
}

/**
 * Parses a signed decimal integer from text, like atoi.
 * @behavior Skips leading spaces, takes one optional '-' or '+' and accumulates digits until the first other byte. Overflow is not detected.
 * @param text NUL-terminated text to parse.
 * @return the parsed value, 0 when no digits follow.
 */
s32 XPlus_ParseDecimalInteger(u8 *text) {
    s32 value;
    s32 digit;
    u8 sign;
    while (*text == ' ') {
        text++;
    }
    digit = *text;
    sign = digit;
    text++;
    if (sign == '-' || sign == '+') {
        digit = *text;
        text++;
    }
    value = 0;
    while (digit >= '0' && digit <= '9') {
        value = (digit - '0') + value * 10;
        digit = *text;
        text++;
    }
    if (sign == '-') {
        return -value;
    }
    return value;
}

/**
 * Writes a signed integer as decimal text.
 * @behavior Stores the digits in reverse with a leading '-' for negatives, reverses them in place and terminates the string.
 * @param n value to format.
 * @param s destination of at least 12 bytes.
 * @bug The value -2147483648 cannot be negated and produces a single non-digit character after the '-'.
 */
void XPlus_FormatDecimalInteger(s32 n, char *s) {
    s32 i;
    s32 j;
    s32 sign;
    s32 len;
    char c;
    if ((sign = n) < 0) {
        n = -n;
    }
    i = 0;
    do {
        s[i++] = n % 10 + '0';
    } while ((n /= 10) > 0);
    if (sign < 0) {
        s[i++] = '-';
    }
    len = i;
    for (i = 0, j = len - 1; i < j; i++, j--) {
        c = s[i];
        s[i] = s[j];
        s[j] = c;
    }
    s[len] = '\0';
}

/**
 * Copies bytes between possibly overlapping blocks through XPlus_MoveMemory.
 * @behavior Does nothing when bytes is 0.
 * @param destination destination block.
 * @param source source block.
 * @param bytes number of bytes; MUST NOT be negative.
 * @return destination.
 */
void *XPlus_CopyBytes(void *destination, const void *source, s32 bytes) {
    void *result = destination;
    if (bytes != 0) {
        result = XPlus_MoveMemory(destination, source, bytes);
    }
    return result;
}

/**
 * Sets a number of bytes of a block to one value, like memset.
 * @behavior Writes single bytes up to a word boundary, then whole words while more than 4 bytes remain, then the last bytes singly.
 * @param destination block to fill.
 * @param value value to store; only the low 8 bits are used.
 * @param count number of bytes; 0 writes nothing.
 * @return destination.
 */
void *XPlus_FillBytes(void *destination, int value, u32 count) {
    u8 *start;
    u8 *end;
    u8 *cur;
    u8 *next;
    u32 fillByte;
    u32 fillWord;
    start = destination;
    end = start + count;
    fillByte = value & 0xFF;
    fillWord = (fillByte << 24) | (fillByte << 16) | (fillByte << 8) | fillByte;
    cur = start;
    if (cur >= end) {
        goto word_test;
    }
align_test:
    if (!((u32)cur & 3)) {
        goto word_test;
    }
    *cur = value;
    cur += 1;
    if (cur < end) {
        goto align_test;
    }
    goto word_test;
word_test:
    next = cur + 4;
    while (next < end) {
        *(u32 *)cur = fillWord;
        cur = next;
        next = cur + 4;
    }
    if (cur < end) {
        do {
            *cur++ = value;
        } while (cur < end);
    }
    return start;
}

/**
 * Finds the first byte of a buffer equal to a value, like memchr.
 * @behavior Scans forward; no side effects.
 * @param buffer bytes to search.
 * @param value byte to find; only the low 8 bits are used.
 * @param length number of bytes to search; MUST NOT be negative.
 * @return a pointer to the match, or 0 when there is none.
 */
u8 *XPlus_FindByte(u8 *buffer, s32 value, s32 length) {
    u8 *cursor;
    s32 count;
    cursor = buffer;
    count = length;
    if (count != 0) {
        value = value & 0xFF;
loop:
        if (*cursor != value) {
            count -= 1;
            cursor += 1;
            if (count != 0) {
                goto loop;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    return cursor;
}

/**
 * Orders two blocks of bytes, like memcmp.
 * @behavior When count is at least 4 and both pointers are word aligned, skips equal words first, then compares the remaining bytes unsigned; otherwise compares byte by byte.
 * @param a first block.
 * @param b second block.
 * @param count number of bytes to compare.
 * @return -1 when a sorts first, 1 when b does, 0 when equal.
 * @bug On a word mismatch both pointers are moved back one word before the byte comparison. A mismatch in the first word therefore compares the 4 bytes before each buffer, and a difference there decides the result.
 * @hazard Such a mismatch reads memory before a and b.
 */
s32 XPlus_CompareMemory(u8 *a, u8 *b, s32 count) {
    u8 *aCursor;
    u8 *bCursor;
    u8 *end;
    u8 bByte;
    u8 aByte;
    aCursor = a;
    bCursor = b;
    end = aCursor + count;
    if (count < 4) {
        goto checkBytesLeft;
    }
    if ((u32)aCursor & 3) {
        goto checkBytesLeft;
    }
    if ((u32)bCursor & 3) {
        goto checkBytesLeft;
    }
    end -= 4;
    if (end < aCursor) {
        end += 4;
        goto checkBytesLeft;
    }
compareNextWord:
    if (*(u32 *)aCursor != *(u32 *)bCursor) {
        aCursor -= 4;
        bCursor -= 4;
        goto compareRemainingBytes;
    }
    aCursor += 4;
    bCursor += 4;
    if (end >= aCursor) {
        goto compareNextWord;
    }
compareRemainingBytes:
    end += 4;
    goto checkBytesLeft;
compareNextByte:
    aByte = *aCursor;
    bByte = *bCursor;
    if (aByte == bByte) {
        aCursor += 1;
        bCursor += 1;
        goto checkBytesLeft;
    }
    if (aByte < bByte) {
        return -1;
    }
    return 1;
checkBytesLeft:
    if (aCursor < end) {
        goto compareNextByte;
    }
    return 0;
}

/**
 * Computes the reflected CRC-32 (polynomial 0xEDB88320) of a buffer, continuing a previous value.
 * @behavior Rebuilds the 256-entry table on the stack (1 KB) on every call and inverts crc on entry and exit, so results chain across calls.
 * @param data bytes to checksum.
 * @param length number of bytes.
 * @param crc result of the previous call, or 0 to start.
 * @return the updated CRC.
 */
u32 XPlus_UpdateCrc32(u8 *data, u32 length, u32 crc) {
    u32 table[256];
    u32 i;
    u32 j;
    u32 value;
    u32 shifted;
    u8 *end;
    for (i = 0; i < 256; i++) {
        value = i;
        for (j = 0; j < 8; j++) {
            shifted = value >> 1;
            if (value & 1) {
                shifted ^= 0xEDB88320U;
            }
            value = shifted;
        }
        table[i] = value;
    }
    end = data + length;
    crc = ~crc;
    while (data < end) {
        crc = table[(crc ^ *data++) & 0xFF] ^ ((crc >> 8) & 0xFFFFFF);
    }
    return ~crc;
}

/**
 * Assembles a path from drive, directory, file name and extension, like _makepath.
 * @behavior Writes the first drive character and ':', the directory followed by '\\' unless it ends in '/' or '\\', the name, then '.' unless the extension begins with one, and the extension. Null or empty parts are skipped and the result is terminated.
 * @param path destination large enough for all parts; no bounds check.
 * @param drive drive string, or 0; only its first character is used.
 * @param directory directory string, or 0.
 * @param name file name, or 0.
 * @param extensionArg extension, or 0.
 */
void XPlus_BuildPath(u8 *path, u8 *drive, u8 *directory, u8 *name, u8 *extensionArg) {
    u8 *extension = extensionArg;
    u8 *out;
    u8 *cursor;
    u8 driveLetter;
    u8 lastDirChar;
    u8 dirChar;
    u8 extFirst;
    u8 nameChar;
    u8 extChar;
    out = path;
    cursor = directory;
    if (drive != 0) {
        driveLetter = *drive;
        if (driveLetter != 0) {
            *out++ = driveLetter;
            *out++ = 58;
        }
    }
    if ((cursor != 0) && (*cursor != 0)) {
        do {
            dirChar = *cursor;
            cursor += 1;
            *out = dirChar;
            out += 1;
        } while (cursor[0] != 0);
        lastDirChar = cursor[-1];
        if ((lastDirChar != 47) && (lastDirChar != 92)) {
            *out = 92;
            out += 1;
        }
    }
    if (name != 0) {
        nameChar = *name;
        cursor = name;
        if (nameChar != 0) {
            do {
                cursor += 1;
                *out = nameChar;
                nameChar = *cursor;
                out += 1;
            } while (nameChar != 0);
        }
    }
    if (extension != 0) {
        cursor = extension;
        extFirst = *cursor;
        if (extFirst != 0) {
            if (extFirst != 46) {
                *out = 46;
                out += 1;
            }
            extChar = *cursor;
            if (extChar != 0) {
                do {
                    cursor += 1;
                    *out = extChar;
                    extChar = *cursor;
                    out += 1;
                } while (extChar != 0);
            }
        }
    }
    *out = 0;
}

/**
 * Sets up a message queue as a binary semaphore that starts free.
 * @behavior Creates a one-slot queue using the message word inside the structure and sends it the message 1.
 * @param messageSemaphore MessageSemaphore storage, which MUST outlive every use.
 */
void XPlus_InitializeSemaphore(void *messageSemaphore) {
    MessageSemaphore *semaphore = messageSemaphore;
    osCreateMesgQueue(messageSemaphore, &semaphore->message, 1);
    osSendMesg(messageSemaphore, 1, 1);
}

/**
 * Takes the semaphore, waiting until it is free.
 * @behavior Blocks the calling thread on the queue and stores the received message 24 bytes past its start.
 * @param queue address of an initialized MessageSemaphore.
 */
void XPlus_AcquireSemaphore(s32 queue) {
    osRecvMesg(queue, queue + 24, 1);
}

/**
 * Gives the semaphore back.
 * @behavior Sends the message 1 with blocking, which may wake a waiting thread. Releasing a semaphore that is already free blocks the caller until it is taken.
 * @param queue initialized semaphore queue.
 */
void XPlus_ReleaseSemaphore(s32 *queue) {
    osSendMesg(queue, 1, 1);
}

#if defined(VERSION_US)
/* Zero word ending X_PLUS's object; no instruction reads it. */
unsigned int g_xPlusReleaseSemaphoreZeroTail[1] = {
    0x00000000,
};
#endif
