#include "Menu/pak_prompt_lines.h"
#ifndef MENU_BUILD_DEFINITION_DATA_H
#define MENU_BUILD_DEFINITION_DATA_H

#include "Pr/ultratypes.h"

/**
 * ROM menu records consumed by Menu_InitializeMenu through the cartridge window.
 * Keep halfwords and color bytes at their load widths; callback words retain
 * the relocations of their paged entry points. Both records are 0x24 bytes.
 * @behavior Holds one row of a menu definition's item table as stored in ROM, with its type, flags, position, colour, resource and callback words.
 */
struct MenuBuildItemData {
    short type;
    unsigned short unusedAfterType;
    unsigned int flags;
    short x;
    short y;
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
    int resource;
    unsigned int resourceCallback;
    unsigned int callback;
    unsigned int initializeCallback;
    unsigned int parameter;
};

/**
 * A menu definition as stored in ROM, with its item table, count, callbacks, position and kind.
 * @behavior Describes a whole menu to the menu builder, which turns it into a live menu.
 */
struct MenuBuildDefinitionData {
    unsigned int items;
    short count;
    unsigned short unusedAfterCount; /* @unread */
    unsigned int initializeCallback;
    unsigned int callback1;
    unsigned int callback2;
    unsigned int callback3;
    short x;
    short y;
    short kind;
    unsigned short unusedAfterKind; /* @unread */
    int value;
};

/**
 * Twelve paged cheat records: Encoded_ApplyCheatCode reads code, flags and sound;
 * the result widget reads the label at the second word of each record.
 * @behavior Lists one cheat code with its label, flags and the sound played when it is entered.
 */
struct MenuCheatCodeData {
    unsigned int code;
    unsigned int label;
    unsigned int flags;
    unsigned int sound;
};

#endif
