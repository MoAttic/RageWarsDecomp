#ifndef COMMON_CHEATCODE_H
#define COMMON_CHEATCODE_H
#include "types.h"
struct CheatCode;
/**
 * One cheat code with its label, flags and sound.
 * @behavior An entered code MUST apply the flags and play the sound.
 */
struct CheatCode {
    /** Code sequence. @behavior MUST be compared with the entered text. */
    u8 *code;
    /** Label of the cheat. @behavior The result list MUST show it. */
    s32 label;
    /** Unlock bits. @behavior MUST be merged into the unlocked levels. */
    s32 flags;
    /** Sound id. @behavior MUST be played when nonzero. */
    s32 sound;
};

struct MenuPointerEntry;
/**
 * A cheat record seen from its label: the records are offset by one word.
 * @behavior Label lookups MUST step by the record size.
 */
struct MenuPointerEntry {
    /** Label text of the cheat. @behavior MUST be shown for the selected cheat. */
    void *ptr;
    /** Unlock bits of the same cheat. @behavior MAY be ignored by label readers. */
    s32 flags;
    /** Sound id of the same cheat. @behavior MAY be ignored by label readers. */
    s32 sound;
    /** Code sequence of the following cheat. @behavior Label readers MUST NOT use it. */
    u8 *nextCode;
};

typedef signed int ( *MenuChoiceEventHandler)(void *, signed int, signed int, signed int, signed int);

struct NameSpinnerMenu;

extern int g_persistedOptionUnlockFlags[];

/**
 * State of the encoded text entry editor, followed by its text table.
 * @behavior The editor MUST keep the count within the buffer.
 */
struct EncodedTextEntry {
    /** Current entry value. @behavior MUST be kept in step with the edited character. */
    s32 value;
    /** Blink period timer. @behavior Digit editors MUST clear it. */
    f32 timer;
    /** Number of characters entered. @behavior MUST NOT exceed the buffer. */
    s32 count;
    /** Start of the text table. @behavior MUST begin with the cheat code buffer. */
    u8 text[0];
};

struct MenuPointerEntry;
typedef struct MenuPointerEntry MenuPointerEntry;

struct CheatCode;
typedef struct CheatCode CheatCode;

extern void Preview_DrawMenuModelItem_Setupresults(char *);

struct NameSpinnerMenu;
#endif
