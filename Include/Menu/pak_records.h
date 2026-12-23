#ifndef MENU_PAK_RECORDS_H
#define MENU_PAK_RECORDS_H
#include "types.h"

/**
 * One 0x24 byte menu entry that leads with its type.
 * @behavior Gives pak menu creation the type of each entry in a dialog.
 */
struct EntryPakCreateMenuFromParameters {
    s16 type;
    char pad[0x22];
};

/**
 * Partial view of a prompt target whose flag word sits at offset 0x120.
 * @behavior Tells the prompt selection which flags the target carries.
 */
struct TargetPakSelectPromptKindEight {
    char pad[0x120];
    s32 flags;
};

#endif
