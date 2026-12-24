#include "Common/runtime_declarations.h"
#include "Engine/bit_reader.h"

/* ANIMPOOL_READSIGNEDBITS.CPP */

/**
 * Points a bit reader at the start of a data stream.
 *
 * @behavior Stores the data address in the first word of the reader and clears the second, the bit position.
 * @param value BitReader viewed as two words.
 * @param word Address of the stream data.
 */
void AnimPool_InitializeBitReader(s32 *value, s32 word) {
    value[0] = word;
    value[1] = 0;
}

s32 CBitReader_ReadBits(BitReader *reader, s32 bitCount);

/**
 * Reads a two's complement bit field from a bitstream.
 *
 * @behavior Reads bitCount bits through CBitReader_ReadBits, advancing the reader, and fills every bit above the
 *    field with its top bit.
 * @param reader Bitstream reader.
 * @param bitCount Width of the field in bits, 1 to 32.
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
 * Reads an unsigned bit field from a bitstream, least significant bit first.
 *
 * @behavior Gathers bitCount bits, taking each byte from its low bit up, and advances the reader bit position by
 *    bitCount. A count of zero or less reads nothing.
 * @param reader Bitstream reader holding the data pointer and bit position.
 * @param bitCount Number of bits to read, at most 32.
 * @return The bits read, first bit in bit 0.
 * @hazard No end-of-stream check.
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
