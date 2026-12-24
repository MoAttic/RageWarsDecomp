#include "LIBC.H"
#include "Common/packed_callback_symbols.h"
#include "Engine/session.h"
#include "Texture/textload_loadtextureframe.h"
#include "Engine/textload.h"
#if !(defined(VERSION_US_REV1))
#endif
#if !(defined(VERSION_US_REV1))
#endif
#include "Common/texture_request.h"
#include "Render/resident_texture_menu_views.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/tengine.h"
#include "Scene/cache_allocateresourceat.h"
#include "Engine/ppdecom.h"
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif

/* TEXTLOAD_LOADTEXTUREFRAME.CPP */


/**
 * Cache load callback that recolours a texture resource and reduces it to one image and palette.
 *
 * @behavior Unpacks the resource, then for CI formats 0 and 1 recolours every RGBA5551 palette by the colour mode. It then replaces the block with the header, image entry number % count and palette entry number % count, in a newly allocated block.
 * @param textureResource Variation number that selects the entries; negative only unpacks and recolours.
 * @param handle Resource handle to rebuild; flags bits 30-31 give the colour mode.
 * @note Mode 4 (global override) leaves only a blue level of (r+g+b)/12; modes 1 to 3 swap red and green, or copy red or green into both.
 * @hazard The image entry count is used as a divisor unchecked, and Cache_ReplaceResourceBlock runs even when the allocation returned null.
 */
void Textload_PrepareTextureVariation(s32 textureResource, TextureVariationResource *handle) {
    u32 size;
    s32 rem1;
    s32 rem2;
    s32 *obj;
    s32 *list2;
    s32 *list1;
    s32 count;
    s32 mode;
    s32 i;
    s32 j;
    s32 n;
    s32 kind;
    s32 len0;
    s32 len1;
    s32 len2;
    s32 off1;
    s32 off2;
    s32 total;
    s32 **res;
    s32 *hdr;
    s32 *entry;

    if (Ppdecom_UnpackResource(handle, textureResource >= 0) == 0) {
        return;
    }
    obj = *handle->handle;
    if (*obj == 0) {
        return;
    }
    list2 = SetN64_GetPackSection(obj, 2);
    count = *list2;
    if (count != 0) {
        rem2 = textureResource % count;
    } else {
        rem2 = 0;
    }
    list1 = SetN64_GetPackSection(obj, 1);
    rem1 = textureResource % *list1;
    if (g_texturePaletteOverrideEnabled != 0) {
        mode = 4;
    } else {
        mode = handle->flags >> 30;
    }
    if (mode != 0) {
        kind = *(u8 *)SetN64_GetPackSection(obj, 0);
        if (kind < 2) if (kind >= 0) {
            for (i = 0; i < count; i++) {
                u16 *data = SetN64_GetSizedPackSection(list2, i, &size);
                n = size >> 1;
                for (j = 0; j < n; j++) {
                    u32 r = (data[j] >> 8) & 0xF8;
                    u32 g = (data[j] >> 3) & 0xF8;
                    u32 b = (data[j] << 2) & 0xF8;
                    u32 a = data[j] & 1;
                    switch (mode) {
                    case 1:
                        data[j] = (g << 8) | (r << 3) | (b >> 2) | a;
                        break;
                    case 2:
                        data[j] = (r << 8) | (r << 3) | (b >> 2) | a;
                        break;
                    case 3:
                        data[j] = (g << 8) | (g << 3) | (b >> 2) | a;
                        break;
                    case 4:
                        data[j] = (r + b + g) / 12 | a;
                        break;
                    }
                }
            }
        }
    }
    if (textureResource < 0) {
        return;
    }
    len0 = SetN64_GetPackSectionSize(obj, 0);
    len1 = SetN64_GetPackSectionSize(list1, rem1) + 16;
    if (count != 0) {
        len2 = SetN64_GetPackSectionSize(list2, rem2) + 16;
    } else {
        len2 = 8;
    }
    total = ((len0 + 7) & ~7) + 24;
    off1 = total;
    total += (len1 + 7) & ~7;
    off2 = total;
    total += (len2 + 7) & ~7;
    res = Cache_AllocResourceBlock(0, handle, total);
    if (res != 0) {
        hdr = *res;
        hdr[0] = 3;
        hdr[1] = 24;
        hdr[2] = off1;
        hdr[3] = off2;
        Libc_CopyBytes(SetN64_GetPackSection(hdr, 0), SetN64_GetPackSection(obj, 0), SetN64_GetPackSectionSize(obj, 0));
        entry = SetN64_GetPackSection(hdr, 1);
        entry[0] = 1;
        entry[1] = 16;
        Libc_CopyBytes(SetN64_GetPackSection(entry, 0), SetN64_GetPackSection(list1, rem1), SetN64_GetPackSectionSize(list1, rem1));
        entry = SetN64_GetPackSection(hdr, 2);
        if (count != 0) {
            entry[0] = 1;
            entry[1] = 16;
            Libc_CopyBytes(SetN64_GetPackSection(entry, 0), SetN64_GetPackSection(list2, rem2), SetN64_GetPackSectionSize(list2, rem2));
        } else {
            entry[0] = 0;
        }
    }
    Cache_ReplaceResourceBlock(0, handle, res);
}

#if !(defined(VERSION_US_REV1))


/**
 * Emits the texture and palette load for one frame of a texture resource (builds other than US rev 1).
 *
 * @behavior Marks the resource in use. It reloads the image when resource, frame or wrap flags differ from the cache, and the palette when resource or variation differ, updating the cache; otherwise it emits a pipe sync. It always ends with gSPTexture, using mipmap levels for formats 4 and 5.
 * @param output Not used.
 * @param resource Texture resource handle; marked in use and cached by address.
 * @param frame Frame index inside the resource.
 * @param secondary Palette variation index.
 * @param scaleS S scale given to gSPTexture.
 * @param scaleT T scale given to gSPTexture.
 * @param wrapS S wrap flags; G_TX_CLAMP removes the mask.
 * @param wrapT T wrap flags; G_TX_CLAMP removes the mask.
 * @param mode Tile shift used for both axes.
 * @note Header formats: 0 CI8, 1 CI4, 3 CI4 with IA16 palette and 2 RGBA32 load by G_LOADBLOCK (at most 2048 texels); 4 RGBA16 and 5 I16 finish through a prebuilt display list.
 */
void Textload_LoadTextureFrame(s32 *output, void **resource, s32 frame, s32 secondary, s32 scaleS, s32 scaleT, s32 wrapS, s32 wrapT, s32 mode) {
    s32 *texture;
    s32 *palette;
    void *header;
    void *entries;
    u8 *info;
    s32 changed;
    s32 paletteChanged;
    u8 maskS;
    u8 maskT;
    s32 level;
    s32 tile;
    Gfx *list;

    Cache_MarkResourceInUse(0, resource);
    header = *resource;
    info = SetN64_GetPackSection(header, 0);
    texture = SetN64_GetPackSection(SetN64_GetPackSection(header, 1), frame);
    entries = SetN64_GetPackSection(header, 2);
    if (*(s32 *)entries != 0) {
        palette = SetN64_GetPackSection(entries, secondary);
        paletteChanged = 0;
        if (g_textureCacheResource != (s32)resource || g_textureCacheVariation != secondary) paletteChanged = 1;
    } else {
        paletteChanged = 0;
        palette = 0;
    }
    changed = 0;
    if (g_textureCacheResource != (s32)resource || g_textureCacheFrame != frame || g_textureCacheWrapS != wrapS || g_textureCacheWrapT != wrapT) {
        changed = 1;
    }
    if (changed || paletteChanged) {
        g_textureCacheResource = (s32)resource;
        g_textureCacheFrame = frame;
        g_textureCacheVariation = secondary;
        g_textureCacheWrapS = wrapS;
        g_textureCacheWrapT = wrapT;
        maskS = 0;
        if (!(wrapS & G_TX_CLAMP)) {
            maskS = info[2];
        }
        maskT = 0;
        if (!(wrapT & G_TX_CLAMP)) {
            maskT = info[3];
        }
        switch (info[0]) {
        case 0:
            if (changed) {
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, texture);
                gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                gDPLoadSync(g_displayListCursor++);
                gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, (((((1 << info[2]) * (1 << info[3]) + (1)) >> (1)) - 1) < 2047 ? ((((1 << info[2]) * (1 << info[3]) + (1)) >> (1)) - 1) : 2047), (((1 << G_TX_DXT_FRAC) + (1 > ((1) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (1)) / 8)) ? 1 : ((1) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (1)) / 8))) - 1) / (1 > ((1) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (1)) / 8)) ? 1 : ((1) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (1)) / 8)))));
                gDPPipeSync(g_displayListCursor++);
                gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_8b, ((1 << info[2]) + 7) >> 3, 0, G_TX_RENDERTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, ((1 << info[2]) - 1) << 2, ((1 << info[3]) - 1) << 2);
                gDPSetTextureLUT(g_displayListCursor++, G_TT_RGBA16);
            }
            if (paletteChanged) {
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, palette);
                gDPTileSync(g_displayListCursor++);
                gDPSetTile(g_displayListCursor++, 0, 0, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
                gDPLoadSync(g_displayListCursor++);
                gDPLoadTLUTCmd(g_displayListCursor++, G_TX_LOADTILE, 255);
                gDPPipeSync(g_displayListCursor++);
            }
            break;
        case 1:
            if (changed) {
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, texture);
                gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                gDPLoadSync(g_displayListCursor++);
                gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, (((((1 << info[2]) * (1 << info[3]) + (3)) >> (2)) - 1) < 2047 ? ((((1 << info[2]) * (1 << info[3]) + (3)) >> (2)) - 1) : 2047), (((1 << G_TX_DXT_FRAC) + (1 > ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)) ? 1 : ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8))) - 1) / (1 > ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)) ? 1 : ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)))));
                gDPPipeSync(g_displayListCursor++);
                gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_4b, (((1 << info[2]) >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, ((1 << info[2]) - 1) << 2, ((1 << info[3]) - 1) << 2);
                gDPSetTextureLUT(g_displayListCursor++, G_TT_RGBA16);
            }
            if (paletteChanged) {
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, palette);
                gDPTileSync(g_displayListCursor++);
                gDPSetTile(g_displayListCursor++, 0, 0, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
                gDPLoadSync(g_displayListCursor++);
                gDPLoadTLUTCmd(g_displayListCursor++, G_TX_LOADTILE, 15);
                gDPPipeSync(g_displayListCursor++);
            }
            break;
        case 3:
            if (changed) {
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, texture);
                gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                gDPLoadSync(g_displayListCursor++);
                gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, (((((1 << info[2]) * (1 << info[3]) + (3)) >> (2)) - 1) < 2047 ? ((((1 << info[2]) * (1 << info[3]) + (3)) >> (2)) - 1) : 2047), (((1 << G_TX_DXT_FRAC) + (1 > ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)) ? 1 : ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8))) - 1) / (1 > ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)) ? 1 : ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)))));
                gDPPipeSync(g_displayListCursor++);
                gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_4b, (((1 << info[2]) >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, ((1 << info[2]) - 1) << 2, ((1 << info[3]) - 1) << 2);
                gDPSetTextureLUT(g_displayListCursor++, G_TT_IA16);
            }
            if (paletteChanged) {
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, palette);
                gDPTileSync(g_displayListCursor++);
                gDPSetTile(g_displayListCursor++, 0, 0, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
                gDPLoadSync(g_displayListCursor++);
                gDPLoadTLUTCmd(g_displayListCursor++, G_TX_LOADTILE, 15);
                gDPPipeSync(g_displayListCursor++);
            }
            break;
        case 2:
            if (changed) {
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1, texture);
                gDPSetTile(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0, G_TX_LOADTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                gDPLoadSync(g_displayListCursor++);
                gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, (((((1 << info[2]) * (1 << info[3]) + (0)) >> (0)) - 1) < 2047 ? ((((1 << info[2]) * (1 << info[3]) + (0)) >> (0)) - 1) : 2047), (((1 << G_TX_DXT_FRAC) + (1 > ((4) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (4)) / 8)) ? 1 : ((4) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (4)) / 8))) - 1) / (1 > ((4) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (4)) / 8)) ? 1 : ((4) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (4)) / 8)))));
                gDPPipeSync(g_displayListCursor++);
                gDPSetTile(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_32b, ((2 << info[2]) + 7) >> 3, 0, G_TX_RENDERTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, ((1 << info[2]) - 1) << 2, ((1 << info[3]) - 1) << 2);
                gDPSetTextureLUT(g_displayListCursor++, G_TT_NONE);
            }
            break;
        case 4:
            if (changed) {
                gDPPipeSync(g_displayListCursor++);
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texture);
                switch (info[5]) {
                case 2:
                default:
                    list = g_textureTileAlternateDisplayList;
                    break;
                case 3:
                    list = g_textureTilePaletteDisplayList;
                    break;
                case 1:
                    gDPSetTextureDetail(g_displayListCursor++, G_TD_SHARPEN);
                    list = g_textureTileDefaultDisplayList;
                    if (wrapS & 1) list = g_textureTileWrappedDisplayList;
                    break;
                case 0:
                    gDPSetTextureDetail(g_displayListCursor++, G_TD_CLAMP);
                    list = g_textureTileDefaultDisplayList;
                    if (wrapS & 1) list = g_textureTileWrappedDisplayList;
                    break;
                }
                gSPDisplayList(g_displayListCursor++, list);
            }
            break;
        case 5:
            if (changed) {
                gDPPipeSync(g_displayListCursor++);
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, texture);
                gSPDisplayList(g_displayListCursor++, g_textureTileFinishDisplayList);
            }
            break;
        }
    } else {
        gDPPipeSync(g_displayListCursor++);
    }
    switch (info[0]) {
    case 4: level = 5; tile = 0; break;
    case 5: level = 6; tile = 0; break;
    default: level = 0; tile = 0; break;
    }
    gSPTexture(g_displayListCursor++, scaleS, scaleT, level, tile, G_ON);
}
#endif

/* TEXTLOAD_LOCATETEXTURERESOURCE.CPP */

/**
 * Stores a resource id and size into a pair.
 *
 * @behavior Writes two words.
 * @param value Two word destination.
 * @param first First word.
 * @param second Second word.
 */
void Textload_SetResourceLocation(int *value, int first, int second) {
    value[0] = first;
    value[1] = second;
}

/**
 * Looks up the location of a texture section in the world.
 *
 * @behavior Writes the section's resource address and size, found in the g_world texture directory, into the pair.
 * @param resourcePair Two word output: address then size.
 * @param sectionIndex Texture section index.
 */
void Textload_LocateTextureResource(s32 *resourcePair, s32 sectionIndex) {
    Scene_LocateTextureResource(&g_world, sectionIndex, resourcePair, resourcePair + 1);
}

/* TEXTLOAD_REQUESTTEXTUREVARIATIONSYNC.CPP */

/**
 * Requests a texture variation from the cache and waits for the load.
 *
 * @behavior Requests the resource through the cache with Textload_PrepareTextureVariation as load callback, offsetting the id by the variation and the palette override.
 * @param resource Resource pair of id and size.
 * @param variation Texture variation index.
 * @return The resource handle.
 */
void **Textload_RequestTextureVariationSync(s32 *resource, s32 variation)
{
    return rw_request_texture_sync(resource, variation);
}

/**
 * Requests a texture variation from the cache without waiting.
 *
 * @behavior Same request as the synchronous form, but does not block for the load.
 * @param resource Resource pair of id and size.
 * @param variation Texture variation index.
 * @return The resource handle.
 */
s32 **Textload_RequestTextureVariation(s32 *resource, s32 variation)
{
    return rw_request_texture(resource, variation, 0);
}

/* TEXTLOAD_READTEXTUREANIMATIONINFO.CPP */





/**
 * Reads the frame and palette counts of a texture resource.
 *
 * @behavior For a non-empty pack stores the section 0 header, the entry count of section 1 and that of section 2; otherwise stores zeros.
 * @param textureResource Loaded texture resource handle.
 * @param animInfo Receives the header pointer, frame count and variation count.
 * @hazard animInfo->frame points into the cached block and is valid only while the block stays in place.
 */
void Textload_ReadTextureAnimationInfo(s32 **textureResource, Shared_AnimInfo *animInfo) {
    s32 *texturePack;
    s32 *packWord;

    texturePack = *textureResource;
    if (*texturePack != 0) {
        animInfo->frame = SetN64_GetPackSection(texturePack, 0);
        packWord = SetN64_GetPackSection(texturePack, 1);
        animInfo->count = *packWord;
        packWord = SetN64_GetPackSection(texturePack, 2);
        animInfo->variationCount = *packWord;
        return;
    }
    animInfo->frame = 0;
    animInfo->count = 0;
    animInfo->variationCount = 0;
}

/* TEXTLOAD_RESETTEXTURECACHE.CPP */

/**
 * Forgets the cached texture so the next frame load emits its commands.
 *
 * @behavior Clears g_textureCacheResource.
 */
void TextLoad_ResetTextureCache(void) {
    g_textureCacheResource = 0;
}


/**
 * Turns the global texture recolour override on or off.
 *
 * @behavior Stores the value in g_texturePaletteOverrideEnabled, which forces colour mode 4 and offsets texture cache ids.
 * @param value Nonzero enables the override.
 * @note Request ids add value * 128, so callers SHOULD pass 0 or 1.
 */
void Textload_SetTextureEffect(unsigned int value) {
    g_texturePaletteOverrideEnabled = value;
}

/* TEXTLOAD.CPP */

#if defined(VERSION_US_REV1)

/**
 * Resets the texture viewer state of the debug tool.
 *
 * @behavior Clears the viewer selection, resource, table and frame count fields, zero fills the 0x2000 byte texture buffer, fills the 0x100 byte palette buffer with 0xFF and sets the item count from the texture resource section root.
 */
void TextLoad_ResetArtsendTextureState(void) {
    s32 *base = &g_artsendTextureSelection;

    g_artsendTextureViewer.alternateTitle = 0;
    g_artsendTextureViewerState = 0;
    g_artsendTextureSelectionIndex = 0;
    g_artsendTextureFrameSelection = 0;
    *base = 1;
    g_artsendTextureViewerReservedWord = 0;
    g_artsendTextureSelectionChanged = 0;
    g_artsendSelectedTextureResource.resource = 0;
    g_artsendTextureResetWordA = 0;
    g_artsendTextureResetWordB = 0;
    g_artsendActionMappingSelection = 0;
    g_artsendTextureViewerEntryTable = 0;
    g_artsendTextureViewerTextureTable = 0;
    g_artsendTextureViewerPaletteTable = 0;
    g_artsendTextureViewerFrameCount = 0;

    XPlus_FillMemory((s32)(base + 9), 0, 0x2000);
    XPlus_FillMemory((s32)(base + 0x809), 0xFF, 0x100);

    *base = *g_textureResourceSectionRoot;
}
#endif

#if defined(VERSION_US_REV1)
/**
 * Closes the texture preview of the debug tool.
 *
 * @behavior Releases the preview resource and clears the overrides.
 */
void TextLoad_CloseArtsendTexturePreview(void) { TextLoad_ReleaseArtsendTextureResource(); }
#endif

#if defined(VERSION_US_REV1)
/**
 * Tests whether the texture preview is active.
 *
 * @behavior Reads the viewer flag and the variation bypass switch.
 * @return 1 when the viewer's alternateTitle flag and g_textureVariationBypassEnabled are both nonzero, otherwise 0.
 */
int TextLoad_IsArtsendTexturePreviewEnabled(void) {
    int result = 0;
    if (g_artsendTextureViewer.alternateTitle != 0) {
        result = g_textureVariationBypassEnabled != 0;
    }
    return result;
}
#endif

#if defined(VERSION_US_REV1)

/**
 * Substitutes the viewer's image for the selected resource.
 *
 * @behavior With the bypass on and overrides not disabled, redirects *texture for the selected resource to the selected entry's buffer. While the preview is active it does so 3 counts in 10 of the reserved counter and uses the override pointer otherwise.
 * @param resource Resource handle address being drawn.
 * @param texture Image pointer to replace; ignored when it holds null.
 */
void TextLoad_ApplyArtsendTextureOverride(s32 resource, s32 **texture) {
    s32 enabled;
    s32 choose;

    if ((g_textureVariationBypassEnabled != 0) && (*texture != 0) && (*(s32 *)&g_artsendTextureViewerOverridesOff == 0)) {
        enabled = 0;
        if (g_artsendTextureViewer.alternateTitle != 0) {
            enabled = (u32)g_textureVariationBypassEnabled > 0U;
        }
        if (enabled != 0) {
            choose = (g_artsendTextureViewerOverridesOff.reservedWord % 10) < 3;
        } else {
            choose = 1;
        }
        if (resource == *(s32 *)&g_artsendSelectedTextureResource) {
            if (choose != 0) {
                *texture = &((SelectionTextLoadApplyArtsendTextureOverride *)&g_artsendSelectedTextureResource)->alternative;
                return;
            }
            *texture = g_artsendTextureViewer.textureOverride;
        }
    }
}
#endif

#if defined(VERSION_US_REV1)

/**
 * Substitutes the viewer's palette for the selected resource.
 *
 * @behavior With the bypass on and overrides not disabled, redirects *palette for the selected resource to the selected entry's palette buffer. While the preview is active it does so 3 counts in 10 of the reserved counter and uses the override pointer otherwise.
 * @param resource Resource handle address being drawn.
 * @param palette Palette pointer to replace; ignored when it holds null.
 */
void TextLoad_ApplyArtsendPaletteOverride(s32 resource, s32 **palette) {
    s32 paletteOverrideEnabled;
    s32 paletteOverrideSelected;

    if ((g_textureVariationBypassEnabled != 0) && (*palette != 0)) {
        if (*(s32 *)&g_artsendTextureViewerOverridesOff != 0) {
            return;
        }
        paletteOverrideEnabled = 0;
        if (g_artsendTextureViewer.alternateTitle != 0) {
            paletteOverrideEnabled = (u32)g_textureVariationBypassEnabled > 0U;
        }
        if (paletteOverrideEnabled != 0) {
            paletteOverrideSelected = (g_artsendTextureViewerOverridesOff.reservedWord % 10) < 3;
        } else {
            paletteOverrideSelected = 1;
        }
        if (resource == *(s32 *)&g_artsendSelectedTextureResource) {
            if (paletteOverrideSelected != 0) {
                *palette = &g_artsendSelectedTextureResource.palette;
                return;
            }
            *palette = g_artsendTextureViewer.paletteOverride;
        }
    }
}

/**
 * Steps the viewer to the next texture while the button is held.
 *
 * @behavior Every fourth call advances the selection index by one, wrapping at the count, marks it changed and clears the hold counter.
 */
void TextLoad_SelectNextArtsendTexture(void) {
    s32 requestedTexture;

    if (g_artsendNextTextureHoldCount++ >= 3) {
        requestedTexture = g_artsendTextureSelection.index + 1;
        g_artsendNextTextureHoldCount = 0;
        g_artsendTextureSelection.changed = 1;
        g_artsendTextureSelection.index = requestedTexture;
        g_artsendTextureSelection.index = requestedTexture % g_artsendTextureSelection.count;
    }
}
#endif

#if defined(VERSION_US_REV1)

/**
 * Steps the viewer to the previous texture while the button is held.
 *
 * @behavior Every fourth call moves the selection index back by one, wrapping at the count, marks it changed and clears the hold counter.
 */
void TextLoad_SelectPreviousArtsendTexture(void) {
    s32 requestedTexture;
    s32 positiveTexture;
    s32 wrappedTexture;
    s32 *p;
    s32 old;

    old = g_artsendPreviousTextureHoldCount++;
    if (old >= 3) {
        p = &g_artsendTextureViewer.selectionIndex;
        requestedTexture = p[0] - 1;
        positiveTexture = requestedTexture + p[-1];
        wrappedTexture = positiveTexture % p[-1];
        p[2] = 1;
        *(volatile s32 *)&p[0] = requestedTexture;
        p[0] = wrappedTexture;
        if ((f32) wrappedTexture < 0.0f) {
            wrappedTexture = -wrappedTexture;
        }
        p[0] = wrappedTexture;
        g_artsendPreviousTextureHoldCount = 0;
    }
}

/**
 * Releases the viewer's texture resource.
 *
 * @behavior Unlocks the held resource if any and clears the resource, texture override, palette override and selector.
 */
void TextLoad_ReleaseArtsendTextureResource(void) {
    if (g_artsendTextureViewer.resource != 0) {
        Cache_UnlockResource(0, g_artsendTextureViewer.resource);
    }
    g_artsendTextureViewer.resource = 0;
    g_artsendTextureViewer.textureOverride = 0;
    g_artsendTextureViewer.paletteOverride = 0;
    g_artsendTextureViewer.selector = 0;
}

/**
 * Initialises the texture viewer record.
 *
 * @behavior Zeroes the viewer flags, selection, resource, override, selector, table and frame count fields and sets the item count (active) to 1.
 */
void TextLoad_InitializeArtsendPreviewState(void) {
    struct ArtsendTextureMenuState *object = &g_artsendTextureViewer;

    object->alternateTitle = 0;
    object->state = 0;
    object->selectionIndex = 0;
    object->selectionValue = 0;
    object->active = 1;
    object->reservedWord = 0;
    object->titleWasShown = 0;
    object->resource = 0;
    object->textureOverride = 0;
    object->paletteOverride = 0;
    object->selector = 0;
    object->entryTable = 0;
    object->textureTable = 0;
    object->paletteTable = 0;
    object->frameCount = 0;
}

/**
 * Lowers the viewer's frame value while the button is held.
 *
 * @behavior Every fourth call lowers selectionValue by one with no bound, marks the selection changed and clears the hold counter.
 */
void TextLoad_DecreaseArtsendSelectionValue(void) {
    s32 *ptr;
    s32 old;
    s32 count;

    ptr = &g_artsendPreviousFrameHoldCount;
    old = (*ptr)++;
    if (old >= 3) {
        count = g_artsendTextureViewer.selectionValue;
        g_artsendTextureViewer.titleWasShown = 1;
        g_artsendPreviousFrameHoldCount = 0;
        g_artsendTextureViewer.selectionValue = count - 1;
    }
}

/**
 * Raises the viewer's frame value while the button is held.
 *
 * @behavior Every fourth call raises selectionValue by one with no bound, marks the selection changed and clears the hold counter.
 */
void TextLoad_IncreaseArtsendSelectionValue(void) {
    s32 *ptr;
    s32 old;
    s32 count;

    ptr = &g_artsendNextFrameHoldCount;
    old = (*ptr)++;
    if (old >= 3) {
        count = g_artsendTextureViewer.selectionValue;
        g_artsendTextureViewer.titleWasShown = 1;
        g_artsendNextFrameHoldCount = 0;
        g_artsendTextureViewer.selectionValue = count + 1;
    }
}

/**
 * Moves the viewer back five textures while the button is held.
 *
 * @behavior Every fourth call moves the selection index back by five, wraps it at the count, marks it changed and clears the hold counter.
 * @note It adds the count once and takes the absolute value of the remainder, so with fewer than five items the wrap is not circular.
 */
void TextLoad_SelectPreviousArtsendPage(void) {
    s32 requestedPage;
    s32 positivePage;
    s32 wrappedPage;
    s32 *p;
    s32 old;

    old = g_artsendPreviousPageHoldCount++;
    if (old >= 3) {
        p = &g_artsendTextureViewer.selectionIndex;
        requestedPage = p[0] - 5;
        positivePage = requestedPage + p[-1];
        wrappedPage = positivePage % p[-1];
        *(volatile s32 *)&p[0] = requestedPage;
        p[0] = wrappedPage;
        if ((f32) wrappedPage < 0.0f) {
            wrappedPage = -wrappedPage;
        }
        p[0] = wrappedPage;
        p[2] = 1;
        g_artsendPreviousPageHoldCount = 0;
    }
}
#endif

#if defined(VERSION_US_REV1)
/**
 * Moves the viewer forward five textures while the button is held.
 *
 * @behavior Every fourth call moves the selection index forward by five modulo the count, marks it changed and clears the hold counter.
 */
void TextLoad_SelectNextArtsendPage(void) {
    s32 requestedPage;
    s32 pageCount;
    s32 wrappedPage;
    s32 *p;
    s32 old;

    old = g_artsendNextPageHoldCount++;
    if (old >= 3) {
        p = &g_artsendTextureViewer.selectionIndex;
        requestedPage = p[0] + 5;
        pageCount = p[-1];
        wrappedPage = requestedPage % pageCount;
        g_artsendNextPageHoldCount = 0;
        p[2] = 1;
        *(volatile s32 *)&p[0] = requestedPage;
        p[0] = wrappedPage;
    }
}

/**
 * Returns the viewer's image override.
 *
 * @behavior Reads g_artsendTextureViewer.textureOverride.
 * @return The override pointer as an integer, or 0.
 */
int TextLoad_GetArtsendTextureOverride(void) {
    return (int)g_artsendTextureViewer.textureOverride;
}

/**
 * Returns the viewer's palette override.
 *
 * @behavior Reads g_artsendTextureViewer.paletteOverride.
 * @return The override pointer as an integer, or 0.
 */
int TextLoad_GetArtsendPaletteOverride(void) {
    return (int)g_artsendTextureViewer.paletteOverride;
}

/**
 * Returns the mask of the viewer selector's primary button.
 *
 * @behavior Reads the selector of the viewer, which MUST be set.
 * @return 1 shifted left by primaryButton.
 */
int TextLoad_GetArtsendPrimaryButtonMask(void) {
    return 1 << g_artsendTextureViewer.selector->primaryButton;
}

/**
 * Returns the mask of the viewer selector's secondary button.
 *
 * @behavior Reads the selector of the viewer, which MUST be set.
 * @return 1 shifted left by secondaryButton.
 */
int TextLoad_GetArtsendSecondaryButtonMask(void) {
    unsigned char shift = g_artsendTextureViewer.selector->secondaryButton;
    return 1 << shift;
}

/**
 * Maps the viewer selector's mode to a button mask.
 *
 * @behavior Reads the selector of the viewer, which MUST be set.
 * @return 8 for mode 0, 4 for modes 1, 3 and 5, 32 for mode 2, 16 for mode 4, otherwise 0.
 */
int TextLoad_GetArtsendModeMask(void) {
    {
        int swModeValue = g_artsendTextureViewer.selector->mode;
        if ((unsigned int)swModeValue > 5) {
            goto sw_mode_default;
        }
        switch (swModeValue) {
        case 0: goto sw_mode_0;
        case 1: goto sw_mode_1;
        case 2: goto sw_mode_2;
        case 3: goto sw_mode_1;
        case 4: goto sw_mode_4;
        case 5: goto sw_mode_1;
        }
    }
    do {
    sw_mode_0:
        return 8;
    sw_mode_1:
    sw_mode_3:
    sw_mode_5:
        return 4;
    sw_mode_2:
        return 32;
    sw_mode_4:
        return 16;
    sw_mode_default:
        return 0;

    } while (0);
}
#endif

/* TEXTLOAD_LOADTEXTUREFRAMETILES.CPP */

#if defined(VERSION_US_REV1)
/**
 * Emits the texture and palette load for one frame of a texture resource (US rev 1).
 *
 * @behavior Behaves as Textload_LoadTextureFrame with its own cache globals, and when reloading first lets the debug viewer replace the image and palette pointers.
 * @param output Not used.
 * @param resource Texture resource handle; marked in use and cached by address.
 * @param frame Frame index inside the resource.
 * @param secondary Palette variation index.
 * @param scaleS S scale given to gSPTexture.
 * @param scaleT T scale given to gSPTexture.
 * @param wrapS S wrap flags; G_TX_CLAMP removes the mask.
 * @param wrapT T wrap flags; G_TX_CLAMP removes the mask.
 * @param mode Tile shift used for both axes.
 * @note Despite the name, formats 0 to 3 load by G_LOADBLOCK, never G_LOADTILE.
 */
void Textload_LoadTextureFrameTiles(s32 *output, void **resource, s32 frame, s32 secondary, s32 scaleS, s32 scaleT, s32 wrapS, s32 wrapT, s32 mode) {
    s32 *texture;
    s32 *palette;
    void *header;
    void *entries;
    u8 *info;
    s32 changed;
    s32 paletteChanged;
    u8 maskS;
    u8 maskT;
    s32 level;
    s32 tile;
    Gfx *list;

    Cache_MarkResourceInUse(0, resource);
    header = *resource;
    info = SetN64_GetPackSection(header, 0);
    texture = SetN64_GetPackSection(SetN64_GetPackSection(header, 1), frame);
    entries = SetN64_GetPackSection(header, 2);
    if (*(s32 *)entries != 0) {
        palette = SetN64_GetPackSection(entries, secondary);
        paletteChanged = 0;
        if (g_textureCacheResource != (s32)resource || g_textureFrameCacheVariation != secondary) paletteChanged = 1;
    } else {
        paletteChanged = 0;
        palette = 0;
    }
    changed = 0;
    if (g_textureCacheResource != (s32)resource || g_textureFrameCacheFrame != frame || g_textureFrameCacheWrapS != wrapS || g_textureFrameCacheWrapT != wrapT) {
        changed = 1;
    }
    if (changed || paletteChanged) {
        g_textureCacheResource = (s32)resource;
        g_textureFrameCacheFrame = frame;
        g_textureFrameCacheVariation = secondary;
        g_textureFrameCacheWrapS = wrapS;
        g_textureFrameCacheWrapT = wrapT;
        maskS = 0;
        if (!(wrapS & G_TX_CLAMP)) {
            maskS = info[2];
        }
        maskT = 0;
        if (!(wrapT & G_TX_CLAMP)) {
            maskT = info[3];
        }
        TextLoad_ApplyArtsendTextureOverride((s32)resource, &texture);
        TextLoad_ApplyArtsendPaletteOverride((s32)resource, &palette);
        switch (info[0]) {
        case 0:
            if (changed) {
                {
                    gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, texture);
                    gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                    gDPLoadSync(g_displayListCursor++);
                    gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, (((((1 << info[2]) * (1 << info[3]) + (1)) >> (1)) - 1) < 2047 ? ((((1 << info[2]) * (1 << info[3]) + (1)) >> (1)) - 1) : 2047), (((1 << G_TX_DXT_FRAC) + (1 > ((1) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (1)) / 8)) ? 1 : ((1) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (1)) / 8))) - 1) / (1 > ((1) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (1)) / 8)) ? 1 : ((1) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (1)) / 8)))));
                    gDPPipeSync(g_displayListCursor++);
                    gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_8b, ((1 << info[2]) + 7) >> 3, 0, G_TX_RENDERTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                    gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, ((1 << info[2]) - 1) << 2, ((1 << info[3]) - 1) << 2); };
                gDPSetTextureLUT(g_displayListCursor++, G_TT_RGBA16);
            }
            if (paletteChanged) {
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, palette);
                gDPTileSync(g_displayListCursor++);
                gDPSetTile(g_displayListCursor++, 0, 0, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
                gDPLoadSync(g_displayListCursor++);
                gDPLoadTLUTCmd(g_displayListCursor++, G_TX_LOADTILE, 255);
                gDPPipeSync(g_displayListCursor++);
            }
            break;
        case 1:
            if (changed) {
                {
                    gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, texture);
                    gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                    gDPLoadSync(g_displayListCursor++);
                    gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, (((((1 << info[2]) * (1 << info[3]) + (3)) >> (2)) - 1) < 2047 ? ((((1 << info[2]) * (1 << info[3]) + (3)) >> (2)) - 1) : 2047), (((1 << G_TX_DXT_FRAC) + (1 > ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)) ? 1 : ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8))) - 1) / (1 > ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)) ? 1 : ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)))));
                    gDPPipeSync(g_displayListCursor++);
                    gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_4b, (((1 << info[2]) >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                    gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, ((1 << info[2]) - 1) << 2, ((1 << info[3]) - 1) << 2); };
                gDPSetTextureLUT(g_displayListCursor++, G_TT_RGBA16);
            }
            if (paletteChanged) {
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, palette);
                gDPTileSync(g_displayListCursor++);
                gDPSetTile(g_displayListCursor++, 0, 0, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
                gDPLoadSync(g_displayListCursor++);
                gDPLoadTLUTCmd(g_displayListCursor++, G_TX_LOADTILE, 15);
                gDPPipeSync(g_displayListCursor++);
            }
            break;
        case 3:
            if (changed) {
                {
                    gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, texture);
                    gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                    gDPLoadSync(g_displayListCursor++);
                    gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, (((((1 << info[2]) * (1 << info[3]) + (3)) >> (2)) - 1) < 2047 ? ((((1 << info[2]) * (1 << info[3]) + (3)) >> (2)) - 1) : 2047), (((1 << G_TX_DXT_FRAC) + (1 > ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)) ? 1 : ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8))) - 1) / (1 > ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)) ? 1 : ((0) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (0)) / 8)))));
                    gDPPipeSync(g_displayListCursor++);
                    gDPSetTile(g_displayListCursor++, G_IM_FMT_CI, G_IM_SIZ_4b, (((1 << info[2]) >> 1) + 7) >> 3, 0, G_TX_RENDERTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                    gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, ((1 << info[2]) - 1) << 2, ((1 << info[3]) - 1) << 2); };
                gDPSetTextureLUT(g_displayListCursor++, G_TT_IA16);
            }
            if (paletteChanged) {
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, palette);
                gDPTileSync(g_displayListCursor++);
                gDPSetTile(g_displayListCursor++, 0, 0, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
                gDPLoadSync(g_displayListCursor++);
                gDPLoadTLUTCmd(g_displayListCursor++, G_TX_LOADTILE, 15);
                gDPPipeSync(g_displayListCursor++);
            }
            break;
        case 2:
            if (changed) {
                {
                    gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 1, texture);
                    gDPSetTile(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_32b, 0, 0, G_TX_LOADTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                    gDPLoadSync(g_displayListCursor++);
                    gDPLoadBlock(g_displayListCursor++, G_TX_LOADTILE, 0, 0, (((((1 << info[2]) * (1 << info[3]) + (0)) >> (0)) - 1) < 2047 ? ((((1 << info[2]) * (1 << info[3]) + (0)) >> (0)) - 1) : 2047), (((1 << G_TX_DXT_FRAC) + (1 > ((4) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (4)) / 8)) ? 1 : ((4) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (4)) / 8))) - 1) / (1 > ((4) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (4)) / 8)) ? 1 : ((4) == 0 ? ((1 << info[2]) / 16) : (((1 << info[2]) * (4)) / 8)))));
                    gDPPipeSync(g_displayListCursor++);
                    gDPSetTile(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_32b, ((2 << info[2]) + 7) >> 3, 0, G_TX_RENDERTILE, 0, wrapT, maskT, mode, wrapS, maskS, mode);
                    gDPSetTileSize(g_displayListCursor++, G_TX_RENDERTILE, 0, 0, ((1 << info[2]) - 1) << 2, ((1 << info[3]) - 1) << 2); };
                gDPSetTextureLUT(g_displayListCursor++, G_TT_NONE);
            }
            break;
        case 4:
            if (changed) {
                gDPPipeSync(g_displayListCursor++);
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texture);
                switch (info[5]) {
                case 2:
                default:
                    list = g_textureFrameAlternateDisplayList;
                    break;
                case 3:
                    list = g_textureFramePaletteDisplayList;
                    break;
                case 1:
                    gDPSetTextureDetail(g_displayListCursor++, G_TD_SHARPEN);
                    list = g_textureFrameDefaultDisplayList;
                    if (wrapS & 1) list = g_textureFrameWrappedDisplayList;
                    break;
                case 0:
                    gDPSetTextureDetail(g_displayListCursor++, G_TD_CLAMP);
                    list = g_textureFrameDefaultDisplayList;
                    if (wrapS & 1) list = g_textureFrameWrappedDisplayList;
                    break;
                }
                gSPDisplayList(g_displayListCursor++, list);
            }
            break;
        case 5:
            if (changed) {
                gDPPipeSync(g_displayListCursor++);
                gDPSetTextureImage(g_displayListCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, texture);
                gSPDisplayList(g_displayListCursor++, g_textureFrameIntensityMipmapDisplayList);
            }
            break;
        }
    } else {
        gDPPipeSync(g_displayListCursor++);
    }
    switch (info[0]) {
    case 4: level = 5; tile = 0; break;
    case 5: level = 6; tile = 0; break;
    default: level = 0; tile = 0; break;
    }
    gSPTexture(g_displayListCursor++, scaleS, scaleT, level, tile, G_ON);
}
#endif

/* TEXTLOAD_REQUESTTEXTUREVARIATIONSYNC_DATA.CPP */

#if !(defined(VERSION_US_REV1))
const char g_textloadTextureText[8] =
    "texture\000";
#endif

/* S_TEXTURETEXT.CPP */

#if defined(VERSION_US_REV1)
const char s_textureText[8] =
    "texture";
#endif
