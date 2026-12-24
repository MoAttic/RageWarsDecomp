#include "Io/libsn_disableinterrupts.h"
#include "Menu/track.h"
#include "Common/gameplay_camera.h"
#include "Engine/defs.h"
#include "Audio/sprintf.H"
#include "Scene/cache_allocateresourceat.h"
#include "Engine/engine_address_symbols.h"

/* DEFS.CPP */


struct CGameDynamicLight_t;

/**
 * Reports the memory size the game may use.
 *
 * @behavior Returns osMemSize, or 0x700000 when osMemSize is 8 MB (0x800000) or more. Changes nothing.
 * @return Usable size in bytes.
 */
u32 Defs_GetMemorySize(void) {
    if (osMemSize > 8388607U) {
        return 0x700000;
    }
    return osMemSize;
}

/**
 * Copies a byte range that may overlap its destination.
 *
 * @behavior Copies word by word when both addresses and the count are 4-byte aligned, otherwise byte by byte.
 *    It copies forward when the destination is below the source and backward otherwise. A zero count does nothing.
 * @param split Destination.
 * @param source Source.
 * @param byteCount Number of bytes; MUST NOT be negative.
 */
void Defs_MoveMemory(u8 *split, u8 *source, s32 byteCount) {
    u8 *destinationCursor;
    u8 *sourceCursor;
    s32 lastByteOffset;

    if (byteCount != 0) {
        destinationCursor = split;
        if (((u32)source | (u32)split | byteCount) & 3) {
            sourceCursor = source;
            if (split < source) {
                do {
                    *destinationCursor = *sourceCursor;
                    sourceCursor++;
                    byteCount--;
                    destinationCursor++;
                } while (byteCount != 0);
            } else {
                lastByteOffset = byteCount - 1;
                destinationCursor = split + lastByteOffset;
                sourceCursor = source + lastByteOffset;
                do {
                    *destinationCursor = *sourceCursor;
                    sourceCursor--;
                    byteCount--;
                    destinationCursor--;
                } while (byteCount != 0);
            }
        } else {
            if (split < source) {
                byteCount >>= 2;
                do {
                    *(u32 *)split = *(u32 *)source;
                    source += 4;
                    byteCount--;
                    split += 4;
                } while (byteCount != 0);
            } else {
                byteCount >>= 2;
                split += (byteCount * 4) - 4;
                source += (byteCount * 4) - 4;
                do {
                    *(u32 *)split = *(u32 *)source;
                    source -= 4;
                    byteCount--;
                    split -= 4;
                } while (byteCount != 0);
            }
        }
    }
}

/**
 * Compares two byte ranges in byte order.
 *
 * @behavior Compares word by word while both pointers are 4-byte aligned and at least 4 bytes long, then byte by
 *    byte, and stops at the first differing byte. Reads only.
 * @param leftBytes First range.
 * @param rightBytes Second range.
 * @param byteCount Number of bytes to compare.
 * @return -1 when the first differing byte of the first range is smaller, 1 when larger, 0 when equal.
 * @bug A word mismatch rewinds both pointers 4 bytes although they were not advanced. When the first word differs
 *    it compares the 4 bytes before each range, so the sign of the result can come from bytes outside the ranges.
 * @hazard Out of range reads of up to 4 bytes before each pointer.
 */
s32 Defs_CompareMemory(u8 *leftBytes, u8 *rightBytes, s32 byteCount) {
    u8 *end = leftBytes + byteCount;

    if (byteCount >= 4 && !((u32)leftBytes & 3) && !((u32)rightBytes & 3)) {
        end -= 4;
        if (end < leftBytes) {
            end += 4;
            goto byte_loop;
        }
word_loop:
        if (*(u32 *)leftBytes != *(u32 *)rightBytes) {
            goto word_mismatch;
        }
        leftBytes += 4;
        goto word_continue;
word_mismatch:
        leftBytes -= 4;
        rightBytes -= 4;
        goto word_done;
word_continue:
        rightBytes += 4;
        if (leftBytes <= end) {
            goto word_loop;
        }
word_done:
        end += 4;
    }

byte_loop:
    while (leftBytes < end) {
        u8 left = *leftBytes;
        u8 right = *rightBytes;

        if (left != right) {
            if (left < right) {
                return -1;
            }
            return 1;
        }
        leftBytes++;
        rightBytes++;
    }
    return 0;
}

/**
 * Finds a value in a sorted table of words.
 *
 * @behavior Binary searches the table, ordering words as unsigned. Reads only.
 * @param entries Table of 32-bit words in ascending unsigned order.
 * @param entryCount Number of words; zero or positive.
 * @param value Word to find.
 * @return Index of the first matching word, or -1 when absent or the table is empty.
 */
s32 Defs_FindSortedValue(void *entries, s32 entryCount, s32 value) {
    u32 middleIndex;
    u32 lowerIndex;

    if (entryCount != 0) {
        entryCount--;
        lowerIndex = 0;
        if (entryCount != 0) {
            do {
                middleIndex = (u32)(lowerIndex + entryCount) >> 1;
                if ((u32)*((s32 *)entries + middleIndex) < (u32)value) {
                    lowerIndex = middleIndex + 1;
                } else {
                    entryCount = middleIndex;
                }
            } while (lowerIndex < (u32)entryCount);
        }
        if (*((s32 *)entries + lowerIndex) == value) {
            return (s32)lowerIndex;
        }
        return -1;
    }
    return -1;
}

/**
 * Finds the run of equal keys of one group in a sorted key table.
 *
 * @behavior Binary searches for the group, then scans linearly to the first and last entry that hold it. Writes
 *    the range only when the group is present.
 * @param keys Keys in ascending unsigned order.
 * @param entryCount Number of keys; zero or positive.
 * @param group Key to find.
 * @param firstOut Receives the index of the first entry of the group.
 * @param last Receives the index of the last entry of the group, inclusive.
 * @return 1 when the group was found, otherwise 0.
 */
s32 Defs_FindSortedGroupRange(u32 *keys, s32 entryCount, u32 group, s32 *firstOut, s32 *last) {
    u32 middleIndex;
    u32 lowerIndex;
    s32 upperIndex;
    s32 found;

    if (entryCount != 0) {
        upperIndex = entryCount - 1;
        lowerIndex = 0;
        if (upperIndex != 0) {
            do {
                middleIndex = (u32)(lowerIndex + upperIndex) >> 1;
                if (keys[middleIndex] < group) {
                    lowerIndex = middleIndex + 1;
                } else {
                    upperIndex = middleIndex;
                }
            } while (lowerIndex < (u32)upperIndex);
        }
        if (keys[lowerIndex] == group) {
            found = lowerIndex;
        } else {
            found = -1;
        }
    } else {
        found = -1;
    }

    if (found == -1) {
        return 0;
    }

    upperIndex = found - 1;
    while ((upperIndex != -1) && (keys[upperIndex] == group)) {
        upperIndex--;
    }
    *firstOut = upperIndex + 1;

    found++;
    while ((found < entryCount) && (keys[found] == group)) {
        found++;
    }
    *last = found - 1;
    return 1;
}

/**
 * Gives the byte size of a bit array.
 *
 * @behavior Rounds the bit count up to a whole number of bytes. Changes nothing.
 * @param bitCount Number of bits; zero or positive.
 * @return Number of bytes.
 */
int Defs_GetBitArrayByteCount(int bitCount) {
    int result = bitCount + 7;
    if (result < 0) {
        result = bitCount + 14;
    }
    return result >> 3;
}

/**
 * Tests one bit of a bit array.
 *
 * @behavior Reads the bit at the index, counted from the low bit of byte 0.
 * @param bitArray Bit array.
 * @param index Bit index; zero or positive and inside the array.
 * @return 1 when the bit is set, otherwise 0.
 */
s32 Defs_TestBit(void *bitArray, s32 index) {
    u8 *bytes = bitArray;
    s32 byteIndex = index / 8;
    s32 bitMask = 1 << (index - byteIndex * 8);

    return (bytes[byteIndex] & bitMask) != 0;
}

/**
 * Sets or clears one bit of a bit array.
 *
 * @behavior Sets the bit at the index when found is nonzero and clears it otherwise. Writes one byte of the array.
 * @param bitArray Bit array.
 * @param index Bit index, counted from the low bit of byte 0; zero or positive.
 * @param found Nonzero sets the bit.
 */
void Defs_SetBitValue(u8 *bitArray, s32 index, s32 found) {
    s32 byteIdx;
    s32 mask;

    byteIdx = index / 8;
    mask = 1 << (index % 8);
    if (found != 0) {
        bitArray[byteIdx] |= mask;
        return;
    }
    bitArray[byteIdx] &= ~mask;
}

/**
 * Flips one bit of a bit array.
 *
 * @behavior Inverts the bit at the index, counted from the low bit of byte 0. Writes one byte of the array.
 * @param bytes Bit array.
 * @param index Bit index; zero or positive.
 */
void Defs_ToggleBit(u8 *bytes, s32 index) {
    s32 byteIndex = index / 8;
    s32 bitMask = 1 << (index - byteIndex * 8);

    bytes[byteIndex] ^= bitMask;
}

/**
 * Eases a fraction along a half cosine, slow at both ends.
 *
 * @behavior Clamps the fraction between 0 and g_cosineEaseUpperBound and returns
 *    (g_cosineEaseOutputConstants - cos(fraction * g_cosineEaseAngleScale)) times the word after it, which with
 *    the retail constants 1, pi, 1 and 0.5 is (1 - cos(pi * fraction)) / 2.
 * @param fraction Position along the ease, nominally 0 to 1.
 * @return The eased value, 0 to 1.
 */
f32 Defs_CosineEase(f32 fraction)
{
  f32 clampBound;
  f32 clampedFraction;
  clampedFraction = fraction;
  if (clampedFraction < 0.0f)
  {
    clampBound = 0.0f;
    clampedFraction = clampBound;
  }
  else
  {
    clampBound = g_cosineEaseUpperBound;
    if (clampBound < clampedFraction)
    {
      clampedFraction = clampBound;
    }
  }
  return (g_cosineEaseOutputConstants - Math_Cosf(clampedFraction * g_cosineEaseAngleScale)) * (&g_cosineEaseOutputConstants)[1];
}

/**
 * Tells whether an address lies in the static data, jump table or cinema state region.
 *
 * @behavior Tests the three half-open regions, each given by its start symbol and byte count. Changes nothing.
 * @param callback Address to test.
 * @return 1 when the address is in any of the three regions, otherwise 0.
 */
int Defs_IsAddressInStaticRanges(u32 callback) {
    if (callback >= (uintptr_t)&g_staticDataRegionStart &&
        callback < (uintptr_t)&g_staticDataRegionStart + (uintptr_t)&g_staticDataRegionByteCount) {
        return 1;
    }
    if (callback >= (uintptr_t)&g_staticJumpTableRegionStart &&
        callback < (uintptr_t)&g_staticJumpTableRegionStart + (uintptr_t)&g_staticJumpTableRegionByteCount) {
        return 1;
    }
    if (callback >= (uintptr_t)&g_cinemaSequenceState &&
        callback < (uintptr_t)&g_cinemaSequenceState + (uintptr_t)&g_cinemaStateRegionByteCount) {
        return 1;
    }
    return 0;
}

/**
 * Tells whether an address lies in the graphics buffer region or the resident menu region.
 *
 * @behavior Tests the half-open range from g_graphicsTaskYieldBuffer to g_runtimeHeapStart, then the resident
 *    menu region. Changes nothing.
 * @param address Address to test.
 * @return 1 when the address is in either range, otherwise 0.
 */
int Defs_IsAddressInBufferRanges(u32 address) {
    if (address >= (uintptr_t)&g_graphicsTaskYieldBuffer && address < (uintptr_t)&g_runtimeHeapStart) return 1;
    if (address >= (uintptr_t)&g_menuResidentRegionStart && address < (uintptr_t)&g_menuResidentRegionEnd) return 1;
    return 0;
}

/**
 * Tells whether an address lies in the main or the overlay code range.
 *
 * @behavior Compares the address with two half-open ranges. They start at the addresses of
 *    Libsn_DisableInterrupts and Track_SolveSplineSecondDerivatives, each less 0x80000000, and span the main and
 *    overlay code byte counts.
 * @param callback Address to test, in the form without the 0x80000000 base.
 * @return 1 when the address is in a code range, otherwise 0.
 */
int Defs_IsAddressInCodeRanges(u32 callback) {
    if (callback >= ((uintptr_t)Libsn_DisableInterrupts - 0x80000000U) &&
        callback < ((uintptr_t)Libsn_DisableInterrupts - 0x80000000U) + (uintptr_t)&g_mainCodeRegionByteCount) {
        return 1;
    }
    if (callback >= ((uintptr_t)Track_SolveSplineSecondDerivatives - 0x80000000U) &&
        callback < ((uintptr_t)Track_SolveSplineSecondDerivatives - 0x80000000U) + (uintptr_t)&g_overlayCodeRegionByteCount) {
        return 1;
    }
    return 0;
}

/**
 * Serves as an empty hook.
 *
 * @behavior Returns at once and touches no state.
 */
void Defs_NoOperation(void) {
}

/**
 * Formats one integer into a buffer.
 *
 * @behavior Passes the format and the value to Libc_FormatString, which writes the buffer.
 * @param buffer Destination text.
 * @param format Format string that consumes one integer.
 * @param value Value to format.
 * @hazard The buffer size is not checked.
 */
void Defs_FormatIntegerValue(char *buffer, const char *format, s32 value) {
    Libc_FormatString(buffer, format, value);
}

/**
 * Formats one integer into a buffer; identical to Defs_FormatIntegerValue.
 *
 * @behavior Passes the format and the value to Libc_FormatString, which writes the buffer.
 * @param buffer Destination text.
 * @param format Format string that consumes one integer.
 * @param value Value to format.
 * @hazard The buffer size is not checked.
 */
void Defs_FormatSingleInteger(char *buffer, const char *format, s32 value) {
    Libc_FormatString(buffer, format, value);
}

/**
 * Formats three integers into a buffer.
 *
 * @behavior Passes the format and the three values to Libc_FormatString, which writes the buffer.
 * @param buffer Destination text.
 * @param format Format string that consumes three integers.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 * @hazard The buffer size is not checked.
 */
void Defs_FormatThreeIntegers(char *buffer, const char *format, s32 first, s32 second, s32 third) {
    Libc_FormatString(buffer, format, first, second, third);
}

/**
 * Formats four integers into a buffer.
 *
 * @behavior Passes the format and the four values to Libc_FormatString, which writes the buffer.
 * @param buffer Destination text.
 * @param format Format string that consumes four integers.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 * @param fourth Fourth value.
 * @hazard The buffer size is not checked.
 */
void Defs_FormatFourIntegers(char *buffer, const char *format, s32 first, s32 second, s32 third, s32 fourth) {
    Libc_FormatString(buffer, format, first, second, third, fourth);
}

/**
 * Reads one word from the ROM lookup table resource.
 *
 * @behavior Requests a 32-byte resource at this version's fixed ROM address of the table, reads the word at the
 *    byte offset and unlocks the resource.
 * @param byteOffset Offset of the word; MUST be 4-byte aligned and below 32.
 * @return The word read.
 * @hazard The resource request is not checked for failure.
 */
s32 Defs_ReadResourceWord(s32 byteOffset) {
    void **resource;
    s32 result;

#if defined(VERSION_DE)
    resource = Cache_RequestResource(0, 0x28BB00, 0x28BB00, 32, 16, 0, 0, &g_resourceWordRequestLabel, 1);
#elif defined(VERSION_EU_X)
    resource = Cache_RequestResource(0, 0x290384, 0x290384, 32, 16, 0, 0, &g_resourceWordRequestLabel, 1);
#else
    resource = Cache_RequestResource(0, 0x28B244, 0x28B244, 32, 16, 0, 0, &g_resourceWordRequestLabel, 1);
#endif
    result = *(s32 *)((u8 *)*resource + byteOffset);
    Cache_UnlockResource(0, resource);
    return result;
}

/**
 * Loads the dynamic lights as eight point lights into the display list.
 *
 * @behavior With no dynamic light it clears geometry mode bit 0x80. Otherwise it sets the bit and fills eight
 *    g_pointLightBuffer slots from g_pointLightBufferOffset: enabled lights get their view-space position (x and z
 *    negated), ROM color with red and blue swapped and alpha, scaled by fade, falloff, near and range 32640; the
 *    rest get falloff -0x8000. Emits one light move per slot. Both paths advance the offset by eight.
 * @param camera Gameplay camera that gives the world to view transform.
 */
void Defs_SetupPointLights(struct GameplayCamera *camera) {
    char *view = (char *)camera;
    CDLight *node;
    LightData *data;
    f32 position[4];
    f32 out[4];
    s32 i;
    s32 x;

    node = Gdynlight_GetFirstLight(&g_dynamicLightPool);
    if (node == 0) {
        Gfx *displayCommand = g_displayListCursor++;
        gSPGeometryMode(displayCommand, 0x80, 0);
        g_pointLightBufferOffset += 8;
        return;
    }
    gSPGeometryMode(g_displayListCursor++, 0, 0x80);
    for (i = 0; i < 8; i++) {
        if (node != 0 && node->m_bEnabled != 0) {
            data = node->m_pROMLight;
            position[0] = node->x;
            position[1] = node->y;
            position[2] = node->z;
            Graphu64_TransformPoint((char *)&((GameplayCamera *)view)->worldToView, position, out);
            x = out[0];
            g_pointLightBuffer[i + g_pointLightBufferOffset].dir[0] = -x;
            g_pointLightBuffer[i + g_pointLightBufferOffset].dir[1] = out[1];
            g_pointLightBuffer[i + g_pointLightBufferOffset].dir[2] = -(s32)out[2];
            g_pointLightBuffer[i + g_pointLightBufferOffset].color[3] = data->color[3] * node->m_ColorFade;
            g_pointLightBuffer[i + g_pointLightBufferOffset].color[2] = data->color[0] * node->m_ColorFade;
            g_pointLightBuffer[i + g_pointLightBufferOffset].color[1] = data->color[1] * node->m_ColorFade;
            g_pointLightBuffer[i + g_pointLightBufferOffset].color[0] = data->color[2] * node->m_ColorFade;
            g_pointLightBuffer[i + g_pointLightBufferOffset].falloff = data->falloff;
            g_pointLightBuffer[i + g_pointLightBufferOffset].near = data->near;
            g_pointLightBuffer[i + g_pointLightBufferOffset].range = 32640;
        } else {
            g_pointLightBuffer[i + g_pointLightBufferOffset].falloff = -0x8000;
        }
        if (node != 0) {
            node = Gdynlight_GetNextLight(&g_dynamicLightPool, node);
        }
        {
            Gfx *displayCommand = g_displayListCursor++;
            gDma2p(displayCommand, G_MOVEMEM, &g_pointLightBuffer[i + g_pointLightBufferOffset], 16, 10, ((i + 1) * 2 + 10) * 8);
        }
    }
    g_pointLightBufferOffset += 8;
}

#if defined(VERSION_US)
char s_DefsBFlagText[12] =
    "\000\000\000\000\010m_bFlag";
#endif

#if defined(VERSION_DE)
float g_defsScaleTriple[3] = {
    2.0e+01f, 1.0f, 1.0e+01f,
};
#endif

#if defined(VERSION_US_REV1)
float g_defsRange[2] = {
    7.5f, 34.0f,
};
#endif

/* DEFS_TOGGLESAVEDFLAG.CPP */

/**
 * Flips the point light buffer between its two halves.
 *
 * @behavior Copies g_pointLightSavedBufferOffset into g_pointLightBufferOffset, then sets the saved offset to 32
 *    when it was 0 and to 0 otherwise.
 */
void Defs_ToggleSavedFlag(void) {
    g_pointLightBufferOffset = g_pointLightSavedBufferOffset;
    if (g_pointLightSavedBufferOffset == 0) {
        g_pointLightSavedBufferOffset = 32;
        return;
    }
    g_pointLightSavedBufferOffset = 0;
}

/* DEFS_READRESOURCEWORD_DATA.CPP */

#if !(defined(VERSION_US_REV1))

#endif

#if defined(VERSION_US_REV1)

#endif

/* DEFS_COSINEEASE_DATA.CPP */




#if defined(VERSION_EU_X)
float g_cosineEaseRange[2] = {
    7.5f, 34.0f,
};
#endif

/* Retained data for this translation unit. */
#if !(defined(VERSION_US_REV1))
const char s_romLookupTableText[15] =
    "ROMLookupTable\000";
#endif
#if defined(VERSION_US_REV1)
const char g_defsReadresourcewordBytes[15] =
    "ROMLookupTable";
#endif

const float g_cosineEaseConstants[4] = {
    1.0f, 3.141593f, 1.0f, 0.5f,
};
