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
 * Resident texture menu state from its override switch on.
 *
 * @behavior Lets code reach the override switch, the loaded resource and the frame count of the texture viewer.
 */
struct ResidentSlot {
    /** Nonzero disables texture and palette overrides. @behavior Overrides MUST be skipped while set. */
    s32 overridesDisabled;
    /** Loaded resource of the viewer. @behavior Teardown MUST clear it. */
    s32 selectedResourceWord;
    /** Button mapping in use. @behavior MAY be null. */
    struct FrontendInputSelector *selector;
    /** Texture used instead of the original. @behavior MAY be null. */
    s32 *textureOverride;
    /** Palette used instead of the original. @behavior MAY be null. */
    s32 *paletteOverride;
    /** Override texture storage. @behavior MUST hold 8192 bytes. */
    s32 textureData[8192 / 4];
    /** Override palette storage. @behavior MUST hold 256 bytes. */
    s32 paletteData[256 / 4];
    /** Loaded entry table. @behavior MAY be null. */
    s32 *entryTable;
    /** Loaded texture table. @behavior MAY be null. */
    s32 *textureTable;
    /** Loaded palette table. @behavior MAY be null. */
    s32 *paletteTable;
    /** Display text storage. @behavior MUST hold 128 bytes. */
    char displayData[128];
    /** Frames counted by the viewer. @behavior The override choice MUST cycle on it. */
    s32 frameCount;
};
/**
 * Resident texture menu state from its loaded resource on.
 *
 * @behavior Lets code reach the loaded resource and the first palette word.
 */
struct ResidentEntry {
    /** Loaded entry resource. @behavior MUST be unlocked before it is cleared. */
    s32 resource;
    /** Button mapping in use. @behavior MAY be null. */
    struct FrontendInputSelector *selector;
    /** Texture used instead of the original. @behavior MAY be null. */
    s32 *textureOverride;
    /** Palette used instead of the original. @behavior MAY be null. */
    s32 *paletteOverride;
    /** Override texture storage. @behavior MUST hold 8192 bytes. */
    s32 textureData[8192 / 4];
    /** First word of the override palette. @behavior The palette override MUST point at it. */
    s32 palette;
};
/**
 * Resident texture menu state from its resource word to its texture storage.
 *
 * @behavior The text load compares the value and returns the storage as the alternative texture.
 */
struct SelectionTextLoadApplyArtsendTextureOverride {
    /** Resource the override replaces. @behavior The text load MUST compare it. */
    s32 value;
    /** Button mapping in use. @behavior MAY be null. */
    struct FrontendInputSelector *selector;
    /** Texture used instead of the original. @behavior MAY be null. */
    s32 *textureOverride;
    /** Palette used instead of the original. @behavior MAY be null. */
    s32 *paletteOverride;
    /** First word of the override texture storage. @behavior The override MUST return its address. */
    s32 alternative; /* 0x10 */
};
/**
 * Frontend action mapping selected by g_artsendActionMappingSelection.
 *
 * @behavior The frontend maps its buttons by the mode and the two buttons of the selector.
 */
typedef struct FrontendInputSelector {
    /** Mapping mode. @behavior MUST choose the button roles. */
    u8 mode;
    /** Byte after the mapping mode. @readers none. @behavior Meaning unproven. */
    u8 pad;
    /** Primary button. @behavior MUST be a controller button code. */
    u8 primaryButton;
    /** Secondary button. @behavior MUST be a controller button code. */
    u8 secondaryButton;
} FrontendInputSelector;
struct CacheResourceNode;
/**
 * The us-rev1 resident texture menu state, 0x21BC bytes.
 *
 * @behavior The texture viewer keeps its selection, loaded entry, overrides and tables in this record.
 */
struct ArtsendTextureMenuState {
    /** Selects the alternate title. @behavior Initialisation MUST clear it. */
    u8 alternateTitle; /* +0x0 */
    /** Viewer state. @behavior Initialisation MUST clear it. */
    u8 state; /* +0x1 */
    /** Word at 0x4. @readers none found; the texture viewer reset and initialisation only clear it. @behavior Meaning unproven. */
    s32 reservedWord;
    /** Item count, the selection modulus. @behavior MUST NOT be zero. */
    s32 active; /* +0x8: item count, the selection modulus */
    /** Selected row. @behavior MUST stay below the item count. */
    s32 selectionIndex; /* +0xC */
    /** Selected value. @behavior Stepping MUST change it by one. */
    s32 selectionValue; /* +0x10 */
    /** Set when the selection changed. @behavior Stepping MUST set it. */
    s32 titleWasShown; /* +0x14: set when the selection changed */
    /** Nonzero disables the overrides. @behavior No override MUST apply while set. */
    s32 overridesOff; /* +0x18: no texture or palette override while set */
    /** Loaded entry. @behavior MUST be unlocked before it is cleared. */
    struct CacheResourceNode *resource; /* +0x1C: the loaded entry */
    /** Button mapping in use. @behavior MAY be null. */
    struct FrontendInputSelector *selector; /* +0x20 */
    /** Texture override. @behavior MAY be null. */
    s32 *textureOverride; /* +0x24 */
    /** Palette override. @behavior MAY be null. */
    s32 *paletteOverride; /* +0x28 */
    /** Override texture storage. @behavior MUST hold 8192 bytes. */
    s32 textureData[8192 / 4]; /* +0x2C */
    /** Override palette storage. @behavior MUST hold 256 bytes. */
    s32 paletteData[256 / 4]; /* +0x202C */
    /** Entry table. @behavior MAY be null. */
    s32 *entryTable; /* +0x212C */
    /** Texture table. @behavior MAY be null. */
    s32 *textureTable; /* +0x2130 */
    /** Palette table. @behavior MAY be null. */
    s32 *paletteTable; /* +0x2134 */
    /** Display text storage. @behavior MUST hold 128 bytes. */
    char displayData[128]; /* +0x2138 */
    /** Frames counted. @behavior Initialisation MUST clear it. */
    s32 frameCount; /* +0x21B8 */
};
extern struct ArtsendTextureMenuState g_artsendTextureViewer;
/**
 * Selection of the texture viewer.
 *
 * @behavior Gives the selected index and value and whether the selection changed.
 */
struct ArtsendTextureSelection {
    /** Selected row. @behavior MUST match the viewer selection index. */
    s32 index; /* +0x0: == g_artsendTextureSelectionIndex */
    /** Selected value. @behavior MUST match the viewer selection value. */
    s32 value; /* +0x4 */
    /** Set when the selection changed. @behavior MUST match the viewer flag. */
    s32 changed; /* +0x8: == g_artsendTextureSelectionChanged */
};
#endif
