#ifndef COMMON_TEXTURE_REQUEST_H
#define COMMON_TEXTURE_REQUEST_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Scene/cache_allocateresourceat.h"
#include "Textload/textload_readtextureanimationinfo.h"
#if defined(VERSION_US_REV1)
extern s32 g_textureVariationBypassEnabled;
extern char addrLow_Textload_PrepareTextureVariation_us_rev1;

#else
extern char addrLow_Textload_PrepareTextureVariation;
extern char s_textureText_TextureRequest[];
#endif
/**
 * Requests the texture resource of a bank and variation from the cache, optionally waiting for it. The us-rev1 build skips the palette offset when the variation bypass is on.
 * @param resource Bank resource pair of id and size.
 * @param variation Texture variation index.
 * @param wait Nonzero to wait for the load.
 * @return The requested resource pointer.
 */
static __inline__ void *rw_request_texture(s32 *resource, s32 variation, s32 wait)
{
#if defined(VERSION_US_REV1)
    if (g_textureVariationBypassEnabled == 0) {
        return Cache_RequestResource(0, resource[0] + variation + g_texturePaletteOverrideEnabled * 128,
                              resource[0], resource[1], 0, variation,
                              &addrLow_Textload_PrepareTextureVariation_us_rev1, s_textureText, wait);
    }
    return Cache_RequestResource(0, resource[0] - 1, resource[0], resource[1],
                          0, -1, &addrLow_Textload_PrepareTextureVariation_us_rev1, s_textureText, wait);
#else
    return Cache_RequestResource(0, resource[0] + variation + g_texturePaletteOverrideEnabled * 128,
                          resource[0], resource[1], 0, variation,
                          &addrLow_Textload_PrepareTextureVariation, s_textureText_TextureRequest, wait);
#endif
}

/**
 * Requests a texture resource of a bank and variation and waits for the load.
 * @param resource Bank resource pair of id and size.
 * @param variation Texture variation index.
 * @return The loaded resource pointer.
 */
static __inline__ void **rw_request_texture_sync(s32 *resource, s32 variation)
{
#if defined(VERSION_US_REV1)
    if (g_textureVariationBypassEnabled == 0) {
        return Cache_RequestResource(0, resource[0] + variation + g_texturePaletteOverrideEnabled * 128,
                              resource[0], resource[1], 0, variation,
                              &addrLow_Textload_PrepareTextureVariation_us_rev1, s_textureText, 1);
    }
    return Cache_RequestResource(0, resource[0] - 1, resource[0], resource[1],
                          0, -1, &addrLow_Textload_PrepareTextureVariation_us_rev1, s_textureText, 1);
#else
    return Cache_RequestResource(0, resource[0] + variation + g_texturePaletteOverrideEnabled * 128,
                          resource[0], resource[1], 0, variation,
                          &addrLow_Textload_PrepareTextureVariation, s_textureText_TextureRequest, 1);
#endif
}
#endif
