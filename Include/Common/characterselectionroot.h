#ifndef COMMON_CHARACTERSELECTIONROOT_H
#define COMMON_CHARACTERSELECTIONROOT_H
#include "Common/vector.h"

#include "types.h"
/**
 * The id of one cell on the character selection screen, padded to a word.
 * @behavior Holds the widget id that the selection screen looks up for one cell.
 */
struct CharacterScreenCell {
    /** Widget resource id of the cell. @behavior The lookup MUST use it. */
    u16 id;
    u16 pad;
};
typedef struct CharacterScreenCell CharacterScreenCell;





extern void Menu_RefreshCharacterUnlocks(void);




struct CharacterVariantSelectionEntry;
/**
 * The character selection screen state viewed at one player stride of 0x4C8 bytes.
 * @behavior Lets handlers indexed by player read that player's preview model kind, state and model.
 */
struct CharacterVariantSelectionEntry {
    /** Screen root at index zero. @behavior It MUST NOT be read at other indexes. */
    void *screen;
    /** Overlay word at index zero. @behavior It MUST NOT be read at other indexes. */
    s32 slotOverlay;
    /** Highlight widget of the player. @behavior Cancelling MUST NOT change it. */
    void *highlight;
    /** Slot overlay of the player. @behavior Cancelling MUST NOT change it. */
    s32 playerOverlay;
    /** Chosen preview model kind, -1 for none. @behavior Variant cycling MUST skip -1. */
    s32 kind;
    /** Selection progress of the player. @behavior Handlers MUST branch on it. */
    s32 selectionState;
    /** Current slot choice of the player. @behavior Cancelling MUST NOT change it. */
    s32 choice;
    /** Preview model of the player and its state, 8-byte aligned. @behavior The transform update MUST receive its address. */
    char model[0x4A8] __attribute__((aligned(8)));
};









extern void Menu_RandomizeCharacterPreview(s32 player);


struct CharacterData_t;
typedef struct CharacterData_t s_CharacterData;



struct CharacterData_t;
/**
 * Preview data of one character slot, with its id, a second value word and per player scale, Y rotation, position and flags.
 * @behavior Describes how the preview of one character is placed for each player.
 */
struct CharacterData_t {
    /** Character id of the slot. @behavior Lookups MUST match it. */
    s32 id;
    /** Preview model of the slot. @behavior The preview lookup MUST return it. */
    s32 value; /* +0x4: second word of the slot, Key_GetCharacterPreviewModel */
    /** Portrait image id of the character. @behavior Result and selection rows MUST show it. */
    s32 portrait;
    /** Preview scale per player. @behavior Drawing MUST apply the player's entry. */
    f32 scale[4];
    /** Preview Y rotation per player. @behavior Drawing MUST apply the player's entry. */
    f32 m_fRotY[4];
    /** Preview position per player. @behavior Drawing MUST apply the player's entry. */
    CVector3 m_vPos[4];
    /** Preview flags per player. @behavior Drawing MUST honour the player's entry. */
    s32 flags[4];
    /** Name of the character. @behavior Readers MUST treat it as a terminated string. */
    const char *name;
};

struct CharacterVariantSelectionEntry;
typedef struct CharacterVariantSelectionEntry CharacterVariantSelectionEntry;

struct CharacterScreenCell;








extern s32 Key_GetCharacterPreviewModel(s32 key);

struct CharacterScreenCell;







extern s32 Menu_CountPendingCharacterSelections(void);

extern void Menu_RefreshPlayerCharacterVariants(s32);
#endif
