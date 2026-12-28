#ifndef MENU_PAK_PROFILE_PROMPT_VIEWS_H
#define MENU_PAK_PROFILE_PROMPT_VIEWS_H
struct ControllerProfile;
struct Player;
struct Player;
struct Player;
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Menu/built_menu.h"
/**
 * A menu entry whose text is a table of per language strings.
 * @behavior Maps an entry to the strings the pak note screens show for it.
 */
struct PakNoteTextEntry {
    /** Position of the entry in the menu. @behavior MUST match its table row. */
    s32 id;
    /** Kind of the entry. @behavior MUST be copied from the item. */
    s16 type;
    /** Layout, style and behaviour bits. @behavior Drawing and input MUST honour them. */
    s32 flags;
    /** Position of the entry. @behavior Drawing MUST add the menu offset. */
    s16 x, y;
    /** Colour of the entry. @behavior Drawing MUST apply it. */
    u8 red, green, blue, alpha;
    /** String table of the entry. @behavior Handlers MUST write within the string. */
    u8 **text;
};
typedef struct PakNoteTextEntry PakNoteTextEntry;
/**
 * Four decimal digit characters.
 * @behavior Holds the digits that the pak screens print for a count.
 */
struct Digits {
    /** Digit characters, most significant first. @behavior MUST be copied as one block. */
    char c[4];
};
typedef struct Digits Digits;
#endif
