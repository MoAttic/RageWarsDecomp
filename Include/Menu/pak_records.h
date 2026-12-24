#ifndef MENU_PAK_RECORDS_H
#define MENU_PAK_RECORDS_H
#include "types.h"

/**
 * One 0x24 byte menu item of a pak dialog, in menu item layout.
 * @behavior Menu creation MUST build one entry from each item.
 */
struct EntryPakCreateMenuFromParameters {
    /** Item type. @behavior MUST select the entry behaviour. */
    s16 type;
    /** Halfword no code reads. @behavior Readers MUST NOT depend on it. */
    u16 unusedAfterType;
    /** Item flags. @behavior MUST be copied into the entry. */
    u32 flags;
    /** Horizontal position. @behavior MUST be copied into the entry. */
    s16 x;
    /** Vertical position. @behavior MUST be copied into the entry. */
    s16 y;
    /** Red of the text colour. @behavior MUST be copied into the entry. */
    u8 red;
    /** Green of the text colour. @behavior MUST be copied into the entry. */
    u8 green;
    /** Blue of the text colour. @behavior MUST be copied into the entry. */
    u8 blue;
    /** Alpha of the text colour. @behavior MUST be copied into the entry. */
    u8 alpha;
    /** Resource shown by the item. @behavior MUST be copied into the entry. */
    s32 resource;
    /** Encoded resource callback. @behavior MAY be zero. */
    u32 resourceCallback;
    /** Update callback address. @behavior MAY be zero. */
    u32 update;
    /** Activate callback address. @behavior MAY be zero. */
    u32 activate;
    /** Item parameter. @behavior MAY be read by the callbacks. */
    s32 parameter;
};

extern unsigned char g_controllerPakPreviewNameLastCharacter;
#endif
