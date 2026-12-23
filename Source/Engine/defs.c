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
 * Reports the usable memory size.
 *
 * @behavior Returns the detected memory size, or 0x700000 when it exceeds 8388607 bytes.
 * @return Memory size in bytes.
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
 * @behavior Copies word by word when the addresses and count are all 4-byte aligned, otherwise byte by byte. It copies forward when the destination is below the source and backward otherwise.
 * @param split Destination.
 * @param source Source.
 * @param byteCount Number of bytes.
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
 * Compares two byte ranges.
 *
 * @behavior Compares word by word while both ranges are 4-byte aligned, then byte by byte, and stops at the first difference.
 * @param leftBytes First range.
 * @param rightBytes Second range.
 * @param byteCount Number of bytes to compare.
 * @return -1 when the first differing byte of the first range is smaller, 1 when larger, 0 when equal.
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
 * @behavior Binary searches the table as unsigned words.
 * @param entries Sorted table.
 * @param entryCount Number of words.
 * @param value Word to find.
 * @return Index of the word, or -1 when absent.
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
 * @behavior Binary searches for the group, then widens to the first and last entry that hold it. Writes the range only when the group is present.
 * @param keys Sorted keys.
 * @param entryCount Number of keys.
 * @param group Key to find.
 * @param firstOut Receives the index of the first entry of the group.
 * @param last Receives the index of the last entry of the group.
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
 * @behavior Rounds the bit count up to a whole number of bytes.
 * @param bitCount Number of bits.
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
 * @param index Bit index.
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
 * @behavior Sets the bit at the index when found is nonzero and clears it otherwise.
 * @param bitArray Bit array.
 * @param index Bit index, counted from the low bit of byte 0.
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
 * @behavior Inverts the bit at the index, counted from the low bit of byte 0.
 * @param bytes Bit array.
 * @param index Bit index.
 */
void Defs_ToggleBit(u8 *bytes, s32 index) {
    s32 byteIndex = index / 8;
    s32 bitMask = 1 << (index - byteIndex * 8);

    bytes[byteIndex] ^= bitMask;
}

/**
 * Eases a fraction along a cosine curve.
 *
 * @behavior Clamps the fraction to the range from 0 up to the upper bound, then returns the output scale times the output offset minus the cosine of the fraction scaled by the angle scale.
 * @param fraction Position along the ease.
 * @return The eased value.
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
 * @behavior Tests the three regions in turn, each given by its start symbol and byte count.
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
 * @behavior Tests the range from the graphics task yield buffer up to the runtime heap start, then the resident menu region.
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
 * @behavior Compares the address against the main code region and the overlay code region, each offset by its code base address.
 * @param callback Address to test.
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
 * Placeholder hook with no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Defs_NoOperation(void) {
}

/**
 * Formats one integer into a buffer.
 *
 * @behavior Passes the format and the value to Libc_FormatString.
 * @param buffer Destination text.
 * @param format Format string.
 * @param value Value to format.
 */
void Defs_FormatIntegerValue(char *buffer, const char *format, s32 value) {
    Libc_FormatString(buffer, format, value);
}

/**
 * Formats one integer into a buffer.
 *
 * @behavior Passes the format and the value to Libc_FormatString.
 * @param buffer Destination text.
 * @param format Format string.
 * @param value Value to format.
 */
void Defs_FormatSingleInteger(char *buffer, const char *format, s32 value) {
    Libc_FormatString(buffer, format, value);
}

/**
 * Formats three integers into a buffer.
 *
 * @behavior Passes the format and the three values to Libc_FormatString.
 * @param buffer Destination text.
 * @param format Format string.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 */
void Defs_FormatThreeIntegers(char *buffer, const char *format, s32 first, s32 second, s32 third) {
    Libc_FormatString(buffer, format, first, second, third);
}

/**
 * Formats four integers into a buffer.
 *
 * @behavior Passes the format and the four values to Libc_FormatString.
 * @param buffer Destination text.
 * @param format Format string.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 * @param fourth Fourth value.
 */
void Defs_FormatFourIntegers(char *buffer, const char *format, s32 first, s32 second, s32 third, s32 fourth) {
    Libc_FormatString(buffer, format, first, second, third, fourth);
}

/**
 * Reads one word from the ROM lookup table resource.
 *
 * @behavior Requests the resource at the cartridge's own lookup table address, because the data before it differs in size between versions. It reads the s32 at the byte offset and unlocks the resource.
 * @param byteOffset Byte offset into the resource.
 * @return The word read.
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
 * Loads the scene's point lights into the display list.
 *
 * @behavior With no light in the dynamic light pool it clears geometry mode bit 0x80. Otherwise it sets that bit and fills eight light slots from the light list. Each enabled light is moved into view space, stores its negated view direction, its color scaled by its fade, its falloff, near value and a fixed range, and a leftover slot is marked off with a falloff of -0x8000. A light-move command is emitted for each slot and the light buffer offset advances by eight.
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
 * @behavior Makes the saved offset the current point light buffer offset, then sets the saved offset to 32 when it was 0 and to 0 otherwise.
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
