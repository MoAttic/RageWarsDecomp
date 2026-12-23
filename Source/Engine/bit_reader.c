#include "Common/runtime_declarations.h"
#include "Engine/bit_reader.h"

/* ANIMPOOL_READSIGNEDBITS.CPP */

/**
 * Fills a two-word value with a starting word and a zero second word.
 *
 * @behavior Stores word in value[0] and clears value[1]. The live Barrel_FillWordPair uses the same word-array representation.
 * @param value Two-word destination.
 * @param word Word stored in the first slot.
 */
void AnimPool_InitializeBitReader(s32 *value, s32 word) {
    value[0] = word;
    value[1] = 0;
}

s32 CBitReader_ReadBits(BitReader *reader, s32 bitCount);

/**
 * Reads a sign-extended bit field from a bitstream.
 *
 * @behavior Reads bitCount bits through CBitReader_ReadBits. When the top bit of the field is set it fills every higher bit of the 32-bit result with ones.
 * @param reader Bitstream reader, advanced by bitCount bits.
 * @param bitCount Width of the field in bits.
 * @return The field as a signed 32-bit value.
 */
s32 AnimPool_ReadSignedBits(BitReader *reader, s32 bitCount) {
    s32 signedValue;
    s32 i;
    s32 mask;

    signedValue = CBitReader_ReadBits(reader, bitCount);
    mask = 1 << (bitCount - 1);
    if (signedValue & mask) {
        i = bitCount;
        if (bitCount < 32) {
            do {
                signedValue |= 1 << i;
                i += 1;
            } while (i < 32);
        }
    }
    return signedValue;
}

/**
 * Reads an unsigned bit field from a bitstream.
 *
 * @behavior Reads bitCount bits, least significant bit first, from the data at reader and advances the reader bit position by bitCount.
 * @param reader Bitstream reader holding the data pointer and bit position.
 * @param bitCount Number of bits to read.
 * @return The bits read, first bit in bit 0.
 */
s32 CBitReader_ReadBits(BitReader *reader, s32 bitCount) {
    s32 bitPos;
    s32 i;
    s32 result;

    i = 0;
    result = 0;
    if (bitCount > 0) {
        do {
            bitPos = reader->bitPos;
            result |= (((s32) *(reader->data + (bitPos >> 3)) >> (bitPos & 7)) & 1) << i;
            i += 1;
            reader->bitPos = (s32) (bitPos + 1);
        } while (i < bitCount);
    }
    return result;
}
