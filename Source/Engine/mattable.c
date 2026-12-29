#include "Common/packedmeshmaterial.h"
#include "Render/rangenode.h"
#include "Textload/textload_readtextureanimationinfo.h"
#include "types.h"
#include "Render/rangenode.h"
#include "Engine/mattable.h"

/* MATTABLE.CPP */

/**
 * Builds a runtime mesh material from its stored ROM record.
 *
 * @behavior Copies the flags, both RGBA colors, width, height and mode. The render mode is doubled, with bit 0
 *    set when flag 0x40 is on. A texture id of -1 clears the texture pointer; any other id is resolved through
 *    Textload_LocateTextureResource, which writes it.
 * @param dstData Mesh material to fill.
 * @param section Stored material record.
 */
void Rumble_ExpandMeshMaterial(MeshMaterial *dstData, CROMSection *section) {
    s16 value;
    s32 reference;

    dstData->flags = section->flags;
    dstData->primaryColor[0] = section->primaryColor[0];
    dstData->primaryColor[1] = section->primaryColor[1];
    dstData->primaryColor[2] = section->primaryColor[2];
    dstData->primaryColor[3] = section->primaryColor[3];
    dstData->secondaryColor[0] = section->secondaryColor[0];
    dstData->secondaryColor[1] = section->secondaryColor[1];
    dstData->secondaryColor[2] = section->secondaryColor[2];
    dstData->secondaryColor[3] = section->secondaryColor[3];
    dstData->width = section->width;
    dstData->height = section->height;
    dstData->mode = section->mode;
    if (section->flags & 0x40) {
        value = (section->renderMode * 2) | 1;
    } else {
        value = section->renderMode * 2;
    }
    dstData->renderMode = value;
    reference = section->textureId;
    if (reference == -1) {
        dstData->texture = 0;
        return;
    }
    Textload_LocateTextureResource(&dstData->texture, reference);
}

/**
 * Draws a random value from a range packed as two truncated floats.
 *
 * @behavior Base and spread are the high 16 bits of two floats. A zero spread returns the base without touching
 *    the seed. Otherwise it advances the primary random seed and returns the base plus the spread times a random
 *    fraction of 0 to 1 (a 15-bit draw times the scale constant).
 * @param packedRange Base and spread halves packed in one word.
 * @return The base, or the base plus a random share of the spread.
 */
f32 Rumble_SamplePackedFloatRange(PackedFloatRange packedRange) {
    s32 baseFloatBits;
    s32 rangeFloatBits;
    u32 seed;
    s32 idx;
    f64 randomFraction;

    baseFloatBits = (s32) packedRange.base << 16;
    if (packedRange.range == 0) {
        return *(f32 *) &baseFloatBits;
    }
    rangeFloatBits = (s32) packedRange.range << 16;
    seed = (g_primaryRandomSeed * (s32) 0xA84A5B53) + (s32) 0x58348C2D;
    idx = (s32) ((seed >> 16) & 0x7FFF);
    randomFraction = (f64) idx;
    g_primaryRandomSeed = seed;
    if (idx < 0) {
        randomFraction += g_packedFloatRandomBias;
    }
    return *(f32 *) &baseFloatBits + (((f32) randomFraction * *(f32 *) &rangeFloatBits) * g_packedFloatRandomScale);
}

#if defined(VERSION_US_REV1)
struct {
    u8 retainedRecordWords[4];
} g_weaponSwitchStateTableUs __attribute__((aligned(4))) = {
    { 0x00, 0x2A, 0x51, 0xC8 }
};
#endif

typedef struct MattableRandomRangeConstants {
    double unsignedCorrection;
    float scale;
} __attribute__((packed, aligned(4))) MattableRandomRangeConstants;

/* Align the double without adding tail padding to the 12-byte record. */
const MattableRandomRangeConstants g_mattable __attribute__((aligned(8))) = {
    4294967296.0, 3.051851e-05f,
};
