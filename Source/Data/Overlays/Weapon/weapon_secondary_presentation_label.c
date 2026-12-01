#if defined(VERSION_US_REV1)

#include "Gfxdata/audio_decodeframe_data.h"












struct {
    unsigned int textLine;
    unsigned short resourceIds[2];
} g_weaponSecondaryPresentationLabel = { (unsigned int)&g_backdropTextLines[132], { 0x04C3, 0x0BB8 } };

struct {
    s16 resource;
    s16 sentinel;
} g_weaponSecondaryPresentationLabelRecord __attribute__((aligned(2))) = {
    0,
    -1
};

struct {
    unsigned short h0[4];
    unsigned int w1;
} g_weaponAmmoEmptyLinkRecord = { { 0xFFFF, 0xFFFF, 0xFFFF, 0x0000 }, 0x00000003 };
#endif
