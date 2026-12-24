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

extern unsigned char g_controllerPakPreviewNameLastCharacter;
#endif
