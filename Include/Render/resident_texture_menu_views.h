#ifndef RENDER_RESIDENT_TEXTURE_MENU_VIEWS_H
#define RENDER_RESIDENT_TEXTURE_MENU_VIEWS_H
#include "Common/round_session.h"
#include "Render/sequence_prompt_state_views.h"
#include "Common/residentstate.h"
#include "Engine/simppool.h"
typedef struct SelectionTextLoadApplyArtsendTextureOverride SelectionTextLoadApplyArtsendTextureOverride;
typedef struct ResidentEntry ResidentEntry;
typedef struct ResidentSlot ResidentSlot;

struct FrontendInputSelector;

/**
 * Slot of the resident texture menu.
 * @behavior The texture menu reads the override switch and the selected resource word through this layout.
 */
struct ResidentSlot {
    s32 overridesDisabled;
    s32 selectedResourceWord;
    char filler8[0x21A0 - 0x8];
    s32 reservedWord;
};
/**
 * Entry of the resident texture menu.
 * @behavior The texture menu reads the resource and the palette of an entry through this layout.
 */
struct ResidentEntry {
    s32 resource;
    char pad4[0x2010 - 0x4];
    s32 palette;
};
/**
 * Texture override of the selection text load.
 * @behavior The text load reads the value and the alternative of the override through this layout.
 */
struct SelectionTextLoadApplyArtsendTextureOverride {
    s32 value;
    char pad4[12];
    s32 alternative; /* 0x10 */
};
/**
 * Frontend action mapping selected by g_artsendActionMappingSelection.
 * @behavior The frontend maps its buttons by the mode and the two buttons of the selector.
 */
typedef struct FrontendInputSelector {
    u8 mode;
    u8 unusedAfterMode;
    u8 primaryButton;
    u8 secondaryButton;
} FrontendInputSelector;
struct CacheResourceNode;
/**
 * The us-rev1 resident texture menu state (g_artsendTextureViewer, 0x21BC bytes): TextLoad_ResetArtsendTextureState clears it, Tengine_LoadSelectedTexture loads the selected entry and Tengine_UpdateArtsendTexturePreview steps the selection.
 * @behavior The texture viewer keeps its selection, loaded entry, overrides and tables in this record.
 */
struct ArtsendTextureMenuState {
    u8 alternateTitle; /* +0x0 */
    u8 state; /* +0x1 */
    u8 reservedBytes[2];
    s32 reservedWord;
    s32 active; /* +0x8: item count, the selection modulus */
    s32 selectionIndex; /* +0xC */
    s32 selectionValue; /* +0x10 */
    s32 titleWasShown; /* +0x14: set when the selection changed */
    s32 overridesOff; /* +0x18: no texture or palette override while set */
    struct CacheResourceNode *resource; /* +0x1C: the loaded entry */
    struct FrontendInputSelector *selector; /* +0x20 */
    s32 *textureOverride; /* +0x24 */
    s32 *paletteOverride; /* +0x28 */
    s32 textureData[8192 / 4]; /* +0x2C */
    s32 paletteData[256 / 4]; /* +0x202C */
    s32 *entryTable; /* +0x212C */
    s32 *textureTable; /* +0x2130 */
    s32 *paletteTable; /* +0x2134 */
    char displayData[128]; /* +0x2138 */
    s32 frameCount; /* +0x21B8 */
};
extern struct ArtsendTextureMenuState g_artsendTextureViewer;
/**
 * Selection of the texture viewer.
 * @behavior The texture viewer reads the selected index and value and whether the selection changed.
 */
struct ArtsendTextureSelection {
    s32 index; /* +0x0: == g_artsendTextureSelectionIndex */
    s32 value; /* +0x4 */
    s32 changed; /* +0x8: == g_artsendTextureSelectionChanged */
};
#endif
