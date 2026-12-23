#ifndef COMMON_CHARACTERSELECTIONROOT_H
#define COMMON_CHARACTERSELECTIONROOT_H
#include "Common/vector.h"

#include "types.h"
/**
 * @behavior Holds the id of one cell on the character selection screen, padded to a word.
 */
struct CharacterScreenCell {
    u16 id;
    u16 pad;
};
typedef struct CharacterScreenCell CharacterScreenCell;




struct CharacterSelectionRoot;
/**
 * @behavior Holds the root state of the character selection menu, with its screen pointer, the active panel, the current choice and the phase.
 */
struct CharacterSelectionRoot {
    void *screen;
    s32 panel;
    char pad8[8];
    s32 choice;
    s32 phase;
};

extern void Menu_RefreshCharacterUnlocks(void);

struct PanelRecord;
/**
 * @behavior Views one 0x4C8-byte menu panel record, exposing its mode and its target flag.
 */
struct PanelRecord {
    char pad[0x14];
    s32 mode;
    char pad18[8];
    char target;
    char pad21[0x4A7];
};


struct RosterSlot;
typedef struct RosterSlot RosterSlot;

struct CharacterVariantSelectionEntry;
/**
 * @behavior Views one 0x4C8-byte character variant selection entry, exposing its target and active fields.
 */
struct CharacterVariantSelectionEntry {
    char pad[0x10];
    int target;
    int active;
    char pad18[0x4C8 - 0x18];
};







struct MatchMenuApplySlotValueGfx;
typedef struct MatchMenuApplySlotValueGfx MatchMenuApplySlotValueGfx;

struct StateFlags;

extern void Menu_RandomizeCharacterPreview(s32 player);

struct StateFlags;

struct CharacterData_t;
typedef struct CharacterData_t s_CharacterData;



struct CharacterData_t;
/**
 * @behavior Holds the preview data of one character slot, with its id, a second value word and per player scale, Y rotation, position and flags.
 */
struct CharacterData_t {
    s32 id;
    s32 value; /* +0x4: second word of the slot, Key_GetCharacterPreviewModel */
    char pad8[4];
    f32 scale[4];
    f32 m_fRotY[4];
    CVector3 m_vPos[4];
    s32 flags[4];
    char pad6C[4];
};

struct CharacterVariantSelectionEntry;
typedef struct CharacterVariantSelectionEntry CharacterVariantSelectionEntry;

struct CharacterScreenCell;


struct CharacterSelectionRoot;
typedef struct CharacterSelectionRoot CharacterSelectionRoot;


struct StateMenuCancelCharacterConfirmation;
typedef struct StateMenuCancelCharacterConfirmation StateMenuCancelCharacterConfirmation;

struct PanelRecord;
typedef struct PanelRecord PanelRecord;



extern s32 Key_GetCharacterPreviewModel(s32 key);

struct CharacterScreenCell;


struct RosterSlot;
/**
 * @behavior Views one match roster slot, exposing whether it is active, its player, kind and variant, and whether a bot fills it.
 */
struct RosterSlot {
    char pad00[0x78];
    unsigned char active;
    char pad79[6];
    unsigned char player;
    unsigned char kind;
    unsigned char variant;
    char pad82[0xF];
    unsigned char m_IsBot;
    char pad92[4];
};



struct MatchMenuApplySlotValueGfx;

struct StateMenuCancelCharacterConfirmation;
/**
 * @behavior Views the menu state used while the cancel character confirmation prompt is open, exposing its confirmation state word.
 */
struct StateMenuCancelCharacterConfirmation {
    s32 a;
    s32 reservedWordSecond;
    char p0[8];
    s32 reservedWordFifth;
    s32 confirmationState;
    char p1[4896];
    s32 reservedWord;
    s32 reservedWord1;
    char p2[20];
    s32 reservedWord2;
};


extern s32 Menu_CountPendingCharacterSelections(void);

extern void Menu_RefreshPlayerCharacterVariants(s32);
#endif
