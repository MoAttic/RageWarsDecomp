#include "Common/packedmeshmaterial.h"
#include "Render/rangenode.h"
#include "Textload/textload_readtextureanimationinfo.h"
#include "types.h"
#include "Render/rangenode.h"

/* MATTABLE.CPP */

/**
 * Expands a stored material record into a mesh material.
 *
 * @behavior Copies the flags, both colors, size and mode. The render mode is doubled, with bit 0 set when flag 0x40 is on. A texture id of -1 clears the texture, any other id is located through Textload_LocateTextureResource.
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
 * Samples a value from a packed float range.
 *
 * @behavior The low half is the high 16 bits of the base float and the high half is the high 16 bits of the spread float. A zero spread returns the base. Otherwise it advances the primary random seed and returns the base plus a random fraction of the spread.
 * @param packedRange Base and spread halves packed in one word.
 * @return The base, or the base plus a random share of the spread.
 */
f32 Rumble_SamplePackedFloatRange(PackedFloatRange packedRange) {
    s32 baseFloatBits;
    s32 rangeFloatBits;
    u32 seed;
    s32 idx;
    f64 randomFraction;

#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    /* The halves are read by address below; a little-endian host holds them swapped. */
    packedRange = (s32) (((u32) packedRange << 16) | ((u32) packedRange >> 16));
#endif
    baseFloatBits = (s32) (*(u16 *) &packedRange) << 16;
    if (((struct PackedMaterialHalfwordView *) ((u16 *) (&packedRange)))->spreadHighWord == 0) {
        return *(f32 *) &baseFloatBits;
    }
    rangeFloatBits = (s32) (((struct PackedMaterialHalfwordView *) ((u16 *) (&packedRange)))->spreadHighWord) << 16;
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
