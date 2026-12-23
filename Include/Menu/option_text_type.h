#ifndef MENU_OPTION_TEXT_TYPE_H
#define MENU_OPTION_TEXT_TYPE_H
#include "types.h"
typedef struct ToggleRowTextView ToggleRowTextView;
/**
 * Partial view of a toggle row with its row number and its text list at offset 0x14.
 * @behavior Gives the options text code the row to toggle and the strings it shows.
 */
struct ToggleRowTextView {
    s32 toggleRow;
    char pad0[0x10];
    char **text;
};
#endif
